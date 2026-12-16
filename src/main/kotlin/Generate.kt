import java.io.File

const val MAIN_LAYER_TEMPLATE_4_COLUMNS =
    "\t[%s] = LAYOUT_split_3x5_2(\n" +
        "            %s, %s, %s, %s, KC_NO, KC_NO, %s, %s, %s, %s,\n" +
        "            %s, %s, %s, %s, KC_NO, KC_NO, %s, %s, %s, %s,\n" +
        "            %s, %s, %s, %s, KC_NO, KC_NO, %s, %s, %s, %s,\n" +
        "                            %s, %s, %s, %s),"

const val MAIN_LAYER_TEMPLATE_5_COLUMNS =
    "\t[%s] = LAYOUT_split_3x5_2(\n" +
        "            %s, %s, %s, %s, %s, %s, %s, %s, %s, %s,\n" +
        "            %s, %s, %s, %s, %s, %s, %s, %s, %s, %s,\n" +
        "            %s, %s, %s, %s, %s, %s, %s, %s, %s, %s,\n" +
        "                            %s, %s, %s, %s),"

fun template(layers: List<Layer>): String =
    layers[0].rows[0].size.let { columns ->
        when (columns) {
            10 -> MAIN_LAYER_TEMPLATE_5_COLUMNS
            8 -> MAIN_LAYER_TEMPLATE_4_COLUMNS
            else -> throw IllegalStateException("unsupported number of columns $columns")
        }
    }

private const val THUMB_COLUMNS = 4
private const val NO_CYCLE_OFFSET = "MAGIC_CYCLE_NONE"
private const val MAGIC_REPLACE_PREFIX = "⌫"
private const val TRACE_LOGIC_ENABLED = false
private const val CUSTOM_COMBO_POC_ENABLED = false

private data class CycleEntry(
    val current: String,
    val next: String,
    val currentOffset: Int,
    val nextOffset: Int,
    val commonPrefixLength: Int,
)

private data class CycleData(
    val entries: List<CycleEntry>,
    val outputs: Set<String>,
    val rows: List<List<String>>,
)

fun generateBase(layers: List<Layer>): String {
    val template = template(layers)
    return layers
        .sortedBy { it.number }
        .joinToString("\n") { layer ->
            template.format(
                *listOf(layer.name.const())
                    .plus(
                        layer.rows
                            .mapIndexed { index, row ->
                                if (index == layer.rows.size - 1) {
                                    row.drop(2).take(THUMB_COLUMNS - 2) +
                                        row
                                            .drop(row.size - 2 - (THUMB_COLUMNS / 2))
                                            .take(THUMB_COLUMNS - 2)
                                } else {
                                    row
                                }.map {
                                    val key = it.keyWithModifier
                                    if (key.substitution != null) {
                                        throw IllegalStateException(
                                            "substitutionCombo not supported in base layer: $key",
                                        )
                                    } else {
                                        key.key.padStart(
                                            20,
                                        )
                                    }
                                }
                            }.flatten(),
                    ).toTypedArray(),
            )
        }
}

fun triLayer(
    layer: Layer,
    translator: QmkTranslator,
): String {
    val reachable = layer.option.reachable
    if (reachable.size != 2) {
        throw IllegalStateException("triLayer must have exactly 2 reachable layers: $reachable")
    }
    if (reachable.values.any { it != LayerActivation.Hold }) {
        throw IllegalStateException("triLayer must have hold activation: $reachable")
    }
    return listOf(
        "#define TRI_LAYER_LOWER_LAYER ${translator.layerNumbers.getValue(reachable.keys.first().layerName)}",
        "#define TRI_LAYER_UPPER_LAYER ${translator.layerNumbers.getValue(reachable.keys.last().layerName)}",
        "#define TRI_LAYER_ADJUST_LAYER ${translator.layerNumbers.getValue(layer.name)}",
    ).joinToString("\n")
}

fun run(args: GeneratorArgs) {
    val tables = readTables(args.configFile.file)
    val translator = qmkTranslator(tables)
    validateMagicWords(tables, translator)

    val layers =
        addSendString(
            translator.layerOptions.entries.map { (layerName, _) ->
                val table =
                    translator.keys[layerName]
                        ?: listOf(List(translator.options.rows) { List(translator.options.nonThumbColumns) { "" } })
                readLayer(table, translator, layerName, translator.layerNumbers.getOrDefault(layerName, -1))
            },
            translator,
        )

    val combos = translator.combos + generateAllCombos(layers, translator)

    val cycleData = readCycleData(tables)
    val subsStrings =
        combos
            .filter { it.type == ComboType.Substitution }
            .map { unquoteSubsString(it.result.substitution!!) }
    val magicOutputs = collectMagicOutputs(tables, translator)
    validateCycleEntriesUsed(cycleData, magicOutputs)
    val encodedMagicStrings =
        encodeStrings(magicOutputs + cycleData.outputs + subsStrings)
    val encodedCycles = encodeCycleEntries(cycleData, encodedMagicStrings.stringOffsets)

    val magicTable = tables.getOptional("Magic").orEmpty()
    magicRows(magicTable).let {
        it.forEachIndexed { index, row ->
            val pos = KeyPosition(0, index, 0, "magic", 0)
            addMagic(
                translator,
                row,
                pos,
                encodedMagicStrings.stringOffsetConstants,
                encodedCycles,
            )
        }
    }

    tables.getOptional("Adaptives")?.let {
        it.forEachIndexed { index, row ->
            val pos = KeyPosition(0, index, 0, "adaptives", 0)
            val after = translator.toQmk(row[0], pos)
            val key = translator.toQmk(row[1], pos)
            val output =
                runCatching { translator.toQmk(row[2], pos) }
                    .getOrElse { error ->
                        val raw = row[2]
                        if (raw.length > 1 && raw.all { char -> char.isLetter() }) {
                            QmkKey.substitution("\"$raw\"", "\"$raw\"")
                        } else {
                            throw error
                        }
                    }
            val seen = translator.adaptives.map { it.key to it.after }.toSet()
            check(key to after !in seen) {
                "Duplicate adaptive at row ${index + 1}: key=$key after=$after"
            }
            translator.adaptives.add(AdaptiveRule(key, after, output))
        }
    }

    val srcDir = args.generatorDir.file
    val dstDir = args.dstDir
    val generationNote =
        "file is generated from ${GIT_TEMPLATE.format(args.configFile.file.name)}"

    val userKeycodes =
        translator.symbols.customKeycodes.keys
            .toList()
    val visible =
        layers.filter {
            val reachable = translator.layerOptions.getValue(it.name).reachable
            reachable.isEmpty() || reachable.any { it.value != LayerActivation.Hidden }
        }
    replaceTemplate(
        File(srcDir, "config.h"),
        File(dstDir, "config.h"),
        mapOf(
            "triLayer" to (
                layers
                    .singleOrNull { LayerFlag.TriLayer in it.option.flags }
                    ?.let { triLayer(it, translator) } ?: ""
            ),
            "comboCount" to combos.size.toString(),
            "baseLayerNumber" to translator.layerNumbers.getValue(BASE_LAYER_NAME).toString(),
        ),
    )
    replaceTemplate(
        File(srcDir, "layout.h"),
        File(dstDir, "layout.h"),
        mapOf(
            "generationNote" to generationNote,
            "versionString" to args.versionString,
            "layers" to generateBase(visible),
            "layerNumbers" to
                translator.layerNumbers.entries
                    .joinToString("\n") {
                        "#define ${it.key.const()} ${it.value}"
                    },
            "custom0" to userKeycodes[0],
            "customRest" to userKeycodes.drop(1).joinToString(",\n    "),
            "customHandlers" to
                translator.symbols.customKeycodes.entries
                    .joinToString("\n") {
                        "#define _HANDLER_${it.key} ${it.value.key}"
                    },
        ),
    )

    replaceTemplate(
        File(srcDir, "generated.c"),
        File(dstDir, "generated.c"),
        mapOf(
            "generationNote" to generationNote,
            "customKeycodesOnTapPress" to customKeycodes(translator, CustomCommandType.OnTap),
            "customKeycodesOnPress" to customKeycodes(translator, CustomCommandType.OnPress),
            "holdOnOtherKeyPress" to holdOnOtherKeyPress(translator.layerTapHold.toSet()),
            "magicStringDecoder" to (encodedMagicStrings.decoder ?: ""),
            "magicCycleData" to magicCycleData(encodedCycles, encodedMagicStrings.stringOffsetConstants),
            "magic" to translator.magic.map { magicCase(it) }.indented(8),
            "magicSuffixes" to magicSuffixCases(translator, magicTable).prependIndent("    "),
            "magicExclusions" to translator.magic.map { "case ${it.trigger.key}:" }.indented(8),
            "magicRepeats" to magicRepeatCases(translator),
            "adaptivesEnabled" to
                layers
                    .filter { LayerFlag.NoAdaptives in it.option.flags }
                    .joinToString(" && ") { "layer != ${it.name.const()}" }
                    .ifEmpty { "true" },
            "adaptives" to adaptiveBlocks(translator.adaptives, translator).indented(16),
        ),
    )

    writeKeymapDrawerYaml(File(dstDir, "keymap.yaml"), visible, combos, translator)

    if (args.printStats) {
        analyze(translator, layers)
    }

    val baseLayer = layers.first { it.name == BASE_LAYER_NAME }
    File(dstDir, "combos.c").writeText(
        renderTraceLogic(
            emitCombosC(
                combos,
                generationNote,
                encodedMagicStrings.stringOffsets,
                baseLayer,
                translator.symbols.customKeycodes.keys
                    .toSet(),
                emptyList(),
            ),
        ),
    )
    File(dstDir, "combos.def").delete()
}

private fun unquoteSubsString(quoted: String): String {
    require(quoted.length >= 2 && quoted.startsWith("\"") && quoted.endsWith("\"")) {
        "SUBS string must be quoted: $quoted"
    }
    return quoted
        .substring(1, quoted.length - 1)
        .replace("\\\"", "\"")
        .replace("\\\\", "\\")
}

private fun renderTraceLogic(text: String): String {
    val regex = Regex("""(?ms)^[ \t]*#ifdef TRACE_LOGIC\n(.*?\n)?^[ \t]*#endif\n?""")
    return if (TRACE_LOGIC_ENABLED) {
        regex.replace(text) { match ->
            match.value
                .replace(Regex("""^[ \t]*#ifdef TRACE_LOGIC\n"""), "")
                .replace(Regex("""^[ \t]*#endif\n?""", RegexOption.MULTILINE), "")
        }
    } else {
        regex.replace(text, "")
    }
}

private data class MagicWordLocation(
    val precedingChar: String,
    val trigger: String,
)

private data class MagicSpec(
    val forceReplace: Boolean,
    val resolvedDef: String,
)

private fun magicRows(table: Table): Table = table.filterNot(::isMagicSuffixRow)

private fun isMagicSuffixRow(row: List<String>): Boolean =
    row.firstOrNull()?.equals("suffix", ignoreCase = true) == true

private fun magicSuffixCases(
    translator: QmkTranslator,
    magicTable: Table,
): String {
    val suffixRow = magicTable.singleOrNull(::isMagicSuffixRow) ?: return ""
    return suffixRow
        .drop(1)
        .mapIndexedNotNull { index, suffix ->
            if (suffix.isBlank()) {
                null
            } else {
                val magic =
                    translator.magic.getOrNull(index)
                        ?: throw IllegalArgumentException(
                            "suffix cell has no matching magic key at column ${index + 2}",
                        )
                val statements = magicSuffixStatements(suffix.trim())
                val handled = if (isBracketToken(suffix.trim())) "" else "\n    return true;"
                "case ${magic.trigger.key}:\n" +
                    statements.prependIndent("    ") +
                    handled
            }
        }.joinToString("\n")
}

private fun magicSuffixStatements(suffix: String): String {
    if (isBracketToken(suffix)) {
        return suffixBracketCommand(suffix.removeSurrounding("[", "]"))
    }
    if (isWord(suffix)) {
        val literal = extractString(suffix)
        val taps = literal.map(::suffixTapStatement).joinToString(" ")
        return """
            $taps; tap_code16(KC_SPC);
            clear_suffix_state();
            """.trimIndent()
    }
    return when (suffix) {
        "." -> {
            """
            tap_code16(KC_BSPC); tap_dot_space();
            add_oneshot_mods(MOD_BIT(KC_LSFT));
            clear_suffix_state();
            """.trimIndent()
        }

        "ed" -> {
            """
            tap_code16(KC_BSPC);
            if (last_magic_char == 'y' && suffix_special_ending) {
                tap_code16(KC_BSPC); tap_code16(KC_I); tap_code16(KC_E);
            } else if (last_magic_char != 'e') { tap_code16(KC_E); }
            tap_code16(KC_D); tap_code16(KC_SPC);
            set_magic_ending('d'); clear_suffix_cycle_state();
            """.trimIndent()
        }

        "s" -> {
            """
            tap_code16(KC_BSPC);
            if (last_magic_char == 'y' && suffix_special_ending) {
                tap_code16(KC_BSPC); tap_code16(KC_I); tap_code16(KC_E);
            } else if (last_magic_char == 's' || last_magic_char == 'x' || (last_magic_char == 'h' && suffix_special_ending)) {
                tap_code16(KC_E);
            }
            tap_code16(KC_S); tap_code16(KC_SPC);
            set_magic_ending('s'); clear_suffix_cycle_state();
            """.trimIndent()
        }

        "ly" -> {
            """
            tap_code16(KC_BSPC);
            if (last_magic_char == 'e' && suffix_special_ending) { tap_code16(KC_BSPC); }
            else { tap_code16(KC_L); }
            tap_code16(KC_Y); tap_code16(KC_SPC);
            set_magic_ending('y' | SUFFIX_SPECIAL_ENDING); clear_suffix_cycle_state();
            """.trimIndent()
        }

        else -> {
            val taps = suffix.map(::suffixTapStatement).joinToString(" ")
            """
            tap_code16(KC_BSPC); $taps tap_code16(KC_SPC);
            set_magic_ending(${cSuffixEnding(suffix)});
            clear_suffix_cycle_state();
            """.trimIndent()
        }
    }
}

private fun suffixBracketCommand(name: String): String =
    when (name) {
        "next" -> "return process_magic_cycle_next();"
        "bspc" -> "tap_code16(KC_BSPC); return true;"
        else -> throw IllegalArgumentException("unknown suffix bracket token '[$name]'")
    }

private fun suffixTapStatement(char: Char): String =
    when (char) {
        ' ' -> "tap_code16(KC_SPC);"
        '\'' -> "tap_code16(KC_QUOTE);"
        '"' -> "tap_code16(KC_DQUO);"
        '!' -> "tap_code16(KC_EXLM);"
        '?' -> "tap_code16(KC_QUES);"
        ',' -> "tap_code16(KC_COMMA);"
        '.' -> "tap_code16(KC_DOT);"
        in 'a'..'z' -> "tap_code16(KC_${char.uppercaseChar()});"
        in 'A'..'Z' -> "tap_code16(S(KC_$char));"
        else -> throw IllegalArgumentException("unsupported suffix character '$char'")
    }

private fun magicCase(magic: MagicInfo): String {
    val defaultBody =
        if (magic.trigger.key == "MAGIC_A") {
            """
            if (context_keycode != KC_NO && !is_magic_keycode(context_keycode)) {
                tap_code16(context_keycode);
                magic_remembered_keycode = context_keycode;
                magic_repeat_keycode = context_keycode;
                break;
            }
#ifdef TRACE_LOGIC
            SEND_STRING("[M0:");
            trace_keycode_label(magic_context_prepared);
            SEND_STRING("]");
#endif
            break;
            """.trimIndent()
        } else {
            """
#ifdef TRACE_LOGIC
            SEND_STRING("[M0:");
            trace_keycode_label(magic_context_prepared);
            SEND_STRING("]");
#endif
            break;
            """.trimIndent()
        }
    return """
    case ${magic.trigger.key}: {
        if (allow_repeat && repeat_last_magic_key(${magic.trigger.key})) {
            return false;
        }
        magic_remembered_keycode = ${magic.trigger.key};
        magic_repeat_keycode = KC_NO;
        uint16_t magic_context_prepared = magic_prepare_last_keycode(context_keycode);
        switch (magic_context_prepared) {
${magicSwitch(magic.press)}
        default:
${defaultBody.prependIndent("            ")}
        }
        break;
    }
        """.trimIndent()
}

private fun magicRepeatCases(translator: QmkTranslator): String =
    translator.magic
        .joinToString("\n") { magic ->
            "case ${magic.trigger.key}: return repeat_last_magic_key(${magic.trigger.key});"
        }

private fun adaptiveBlocks(
    rules: List<AdaptiveRule>,
    translator: QmkTranslator,
): List<String> =
    rules
        .groupBy { it.key }
        .map { (key, entries) ->
            val cases =
                entries
                    .sortedBy { it.after.key }
                    .joinToString("\n") { rule ->
                        "        case ${rule.after}: ${adaptiveAction(rule, translator)}"
                    }
            "case $key:\n    switch (adaptive_prev_keycode) {\n$cases\n    }\n    break;"
        }.sorted()

private fun adaptiveAction(
    rule: AdaptiveRule,
    translator: QmkTranslator,
): String {
    val substitution = rule.output.substitution ?: return "return tap_adaptive(${rule.key}, ${rule.output});"
    val keycodes =
        unquoteSubsString(substitution)
            .map { char -> translator.toQmkIgnoringPosition(char.toString()) }
    require(keycodes.isNotEmpty()) { "Adaptive substitution cannot be empty: $rule" }
    return buildString {
        keycodes.dropLast(1).forEach { keycode ->
            append("tap_code16($keycode); ")
        }
        append("return tap_adaptive(${rule.key}, ${keycodes.last()});")
    }
}

private fun magicSwitch(map: MutableMap<QmkKey, MagicCommand>): String =
    map.entries
        .sortedBy { it.key.key }
        .map {
            val remember = it.value.rememberedKeycode?.let { keycode -> " magic_remembered_keycode = $keycode;" } ?: ""
            val repeat = it.value.repeatKeycode?.let { keycode -> " magic_repeat_keycode = $keycode;" } ?: ""
            if (it.value.rememberedKeycode != null && it.value.rememberedKeycode == it.value.repeatKeycode) {
                "case ${it.key}: ${it.value.statements} break;"
            } else {
                "case ${it.key}: ${it.value.statements}$remember$repeat break;"
            }
        }.indented(12)

fun addSendString(
    layers: List<Layer>,
    translator: QmkTranslator,
): List<Layer> =
    layers.map {
        it.copy(
            rows =
                it.rows.map { row ->
                    row.map { key ->
                        val substitution = key.key.substitution
                        if (substitution != null) {
                            val name = "ST_${key.pos.layerName}_${key.pos.row}_${key.pos.column}".uppercase()
                            val command =
                                customCommand(
                                    translator,
                                    QmkKey.of(name),
                                    CustomCommandType.OnPress,
                                    listOf(sendString(substitution)),
                                    key.key,
                                )
                            translator.ignoreMissing.add(key.key)

                            key.copy(key = command, keyWithModifier = command)
                        } else {
                            key
                        }
                    }
                },
        )
    }

private fun traceHelpersC(
    hasNT: Boolean,
    hasING: Boolean,
): String {
    if (!TRACE_LOGIC_ENABLED) return ""
    val ntCase = if (hasNT) "    case _HANDLER_N_T: SEND_STRING(\"NT\"); break;\n" else ""
    val ingCase = if (hasING) "    case _HANDLER_ING: SEND_STRING(\"ING\"); break;\n" else ""
    return """
static void trace_keycode_label(uint16_t keycode) {
    uint16_t unshifted = keycode;
    bool shifted = false;
    if (keycode >= S(KC_A) && keycode <= S(KC_Z)) {
        shifted = true;
        unshifted = keycode - S(KC_A) + KC_A;
    }
    if (unshifted >= KC_A && unshifted <= KC_Z) {
        if (shifted) {
            tap_code16(KC_CIRC);
        }
        tap_code16(S(KC_A + (unshifted - KC_A)));
        return;
    }
    if (keycode >= MAGIC_A && keycode <= MAGIC_K) {
        tap_code16(S(KC_M));
        tap_code16(S(KC_A + (keycode - MAGIC_A)));
        return;
    }
    switch (keycode) {
    case KC_NO: tap_code16(KC_0); break;
    case KC_SPC: tap_code16(KC_UNDS); break;
    case KC_TAB: SEND_STRING("TAB"); break;
    case KC_ENT: SEND_STRING("ENT"); break;
    case KC_ESC: SEND_STRING("ESC"); break;
    case KC_BSPC: SEND_STRING("BSP"); break;
    case KC_DEL: SEND_STRING("DEL"); break;
    case KC_DOT: tap_code16(KC_DOT); break;
    case KC_COMMA: tap_code16(KC_COMMA); break;
    case KC_QUOTE: tap_code16(KC_QUOTE); break;
    case KC_DQUO: tap_code16(KC_DQUO); break;
${ntCase}$ingCase\
    default: tap_code16(S(KC_SLASH)); break;
    }
}

static void trace_char_label(char c) {
    if (c >= 'a' && c <= 'z') {
        tap_code16(KC_A + (c - 'a'));
        return;
    }
    if (c >= 'A' && c <= 'Z') {
        tap_code16(S(KC_A + (c - 'A')));
        return;
    }
    switch (c) {
    case '\0': tap_code16(KC_0); break;
    case ' ': tap_code16(KC_UNDS); break;
    case '.': tap_code16(KC_DOT); break;
    case ',': tap_code16(KC_COMMA); break;
    case '?': tap_code16(KC_QUES); break;
    case '!': tap_code16(KC_EXLM); break;
    case '\'': tap_code16(KC_QUOTE); break;
    default: tap_code16(S(KC_SLASH)); break;
    }
}

static void trace_bool_label(bool value) {
    tap_code16(value ? KC_1 : KC_0);
}

static void trace_layer_label(int active_layer) {
    switch (active_layer) {
    case _BASE: SEND_STRING("BASE"); break;
    case _LEFT: SEND_STRING("LEFT"); break;
    case _RIGHT: SEND_STRING("RIGHT"); break;
    case _NAV: SEND_STRING("NAV"); break;
    case _FNSYM: SEND_STRING("FNSYM"); break;
    case _NUM: SEND_STRING("NUM"); break;
    case _NUM2: SEND_STRING("NUM2"); break;
    case _CASE: SEND_STRING("CASE"); break;
    default: tap_code16(S(KC_SLASH)); break;
    }
}
        """.trimIndent()
}

private fun emitCombosC(
    combos: List<Combo>,
    generationNote: String,
    stringOffsets: Map<String, Int>,
    baseLayer: Layer,
    customKeycodes: Set<String>,
    baseComboLayers: List<String>,
): String {
    // Sort by timeout first so vertical/fast combos are contiguous in the enum,
    // keeping get_combo_term() compact.
    val sorted = combos.sortedWith(compareBy<Combo> { it.timeout ?: Int.MAX_VALUE }.thenBy { it.name })

    // With COMBO_ONLY_FROM_LAYER _BASE, the matcher reads keycodes from
    // the base layer for any position. So rewrite each combo trigger to
    // the keycode that lives at the same row/col on _BASE.
    fun triggerKeycode(key: Key): String = baseLayer.rows[key.pos.row][key.pos.column].keyWithModifier.key

    val triggerArrays =
        sorted.joinToString("\n") { combo ->
            val triggers = combo.triggers.joinToString(", ") { triggerKeycode(it) }
            "const uint16_t PROGMEM ${combo.name}_combo[] = {$triggers, COMBO_END};"
        }
    val enum =
        "enum combos {\n" +
            sorted.joinToString(",\n") { "    ${it.name}" } +
            "\n};"

    // Letter combos (output is a single basic letter on _BASE) need
    // layer-aware emission so that shifted layers produce shifted output.
    fun isLetterCombo(combo: Combo): Boolean =
        combo.type == ComboType.Combo &&
            combo.name.startsWith("C_BASE_") &&
            isLetter(combo.result)

    fun isLayerAwareMagicCombo(combo: Combo): Boolean = combo.name == "C_BASE_MAGIC_E"

    fun isActionCombo(combo: Combo): Boolean =
        combo.type == ComboType.Substitution || isLetterCombo(combo) || isLayerAwareMagicCombo(combo)

    fun comboLayerCheck(combo: Combo): String? {
        val home = combo.homeLayer.uppercase()

        val isLetterBase =
            combo.homeLayer == BASE_LAYER_NAME &&
                combo.type == ComboType.Combo &&
                isLetter(combo.result)
        if (isLetterBase) {
            return (listOf("_BASE", "_LEFT", "_LMODS", "_LLIT") + baseComboLayers.map { "_${it.uppercase()}" })
                .distinct()
                .joinToString(" || ") { "active_layer == $it" }
        }
        if (combo.name == "C_BASE_MAGIC_E") {
            return "active_layer == _BASE || active_layer == _RIGHT || combo_shift_active()"
        }

        val allowedLayers = mutableListOf("_$home")
        if (combo.homeLayer == BASE_LAYER_NAME) {
            allowedLayers += baseComboLayers.map { "_${it.uppercase()}" }
            combo.triggers
                .map(::triggerKeycode)
                .mapNotNull { Regex("MO\\(_([A-Z0-9]+)\\)").find(it)?.groupValues?.get(1) }
                .forEach { allowedLayers += "_$it" }
        }

        return allowedLayers
            .distinct()
            .joinToString(" || ") { "active_layer == $it" }
    }

    val table =
        "combo_t key_combos[] = {\n" +
            sorted.joinToString(",\n") { combo ->
                when {
                    isActionCombo(combo) -> {
                        "    [${combo.name}] = COMBO_ACTION(${combo.name}_combo)"
                    }

                    else -> {
                        "    [${combo.name}] = COMBO(${combo.name}_combo, ${combo.result.key})"
                    }
                }
            } + "\n};"

    val subsCases =
        sorted.filter { it.type == ComboType.Substitution }.map { combo ->
            val raw = unquoteSubsString(combo.result.substitution!!)
            val offset = stringOffsets.getValue(raw)
            "    case ${combo.name}:\n" +
                "#ifdef TRACE_LOGIC\n" +
                "        SEND_STRING(\"[CS]\");\n" +
                "#endif\n" +
                // A substitution emits multiple logical keys. Do not leave the
                // preceding physical key available to trigger an adaptive on
                // the next keypress (for example, m + eh + r must not become mpl).
                "        magic_decode_send($offset); clear_last_keycode(); break; // ${combo.result.substitution}"
        }
    val letterCases =
        sorted.filter { isLetterCombo(it) }.map { combo ->
            val base = combo.result.key
            "    case ${combo.name}: combo_tap_logical(combo_active_layer() == _LEFT ? S($base) : $base); break;"
        }
    val layerAwareMagicCases =
        sorted.filter { isLayerAwareMagicCombo(it) }.map { combo ->
            "    case ${combo.name}:\n" +
                "        if (combo_active_layer() == _RIGHT || combo_shift_active()) {\n" +
                "            remember_real_keycode(KC_QUES);\n" +
                "            tap_code16(KC_QUES);\n" +
                "        } else {\n" +
                "            combo_process_keycode(MAGIC_E);\n" +
                "        }\n" +
                "        break;"
        }
    val processEvent =
        if (subsCases.isEmpty() && letterCases.isEmpty() && layerAwareMagicCases.isEmpty()) {
            "void process_combo_event(uint16_t combo_index, bool pressed) {}"
        } else {
            "void process_combo_event(uint16_t combo_index, bool pressed) {\n" +
                "    if (!pressed) return;\n" +
                "    switch (combo_index) {\n" +
                (subsCases + letterCases + layerAwareMagicCases).joinToString("\n") +
                "\n    default: break;\n" +
                "    }\n}"
        }

    // combo_should_trigger gates each combo to its declared home layer.
    // Without this, e.g. a C_NAV_* combo's base-layer trigger keycodes
    // would also match on _BASE, _LEFT, etc., misfiring those layers.
    // Letter combos (C_BASE_*) intentionally fire on both _BASE and
    // _LEFT — the layer-aware process_combo_event picks shifted output.
    val indexedShouldTriggerChecks =
        sorted.mapIndexedNotNull { index, combo ->
            if (combo.name == "C_BASE_KC_P") {
                null
            } else {
                comboLayerCheck(combo)?.let { index to it }
            }
        }
    val shouldTriggerRanges =
        buildList<Triple<Int, Int, String>> {
            for ((index, check) in indexedShouldTriggerChecks) {
                val last = lastOrNull()
                if (last != null && last.third == check && last.second + 1 == index) {
                    this[this.lastIndex] = Triple(last.first, index, check)
                } else {
                    add(Triple(index, index, check))
                }
            }
        }
    val comboTimeoutRanges =
        buildList<Triple<Int, Int, Int>> {
            for ((index, combo) in sorted.withIndex()) {
                val timeout = combo.timeout ?: error("combo timeout missing")
                val last = lastOrNull()
                if (last != null && last.third == timeout && last.second + 1 == index) {
                    this[this.lastIndex] = Triple(last.first, index, timeout)
                } else {
                    add(Triple(index, index, timeout))
                }
            }
        }
    val getComboTerm =
        when {
            comboTimeoutRanges.isEmpty() -> {
                "uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) { (void)combo; return COMBO_TERM; }"
            }

            comboTimeoutRanges.size == 1 -> {
                "uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) { (void)combo; (void)combo_index; return ${comboTimeoutRanges.single().third}; }"
            }

            else -> {
                val conditions =
                    comboTimeoutRanges.map { (start, end, timeout) ->
                        val condition =
                            if (start == end) {
                                "combo_index == $start"
                            } else {
                                "combo_index >= $start && combo_index <= $end"
                            }
                        "    if ($condition) return $timeout;"
                    }
                "uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) {\n" +
                    "    (void)combo;\n" +
                    conditions.joinToString("\n") +
                    "\n    return COMBO_TERM;\n" +
                    "}"
            }
        }
    val mustPressInOrderCombos = sorted.filter { it.mustPressInOrder }
    val getComboMustPressInOrder =
        if (mustPressInOrderCombos.isEmpty()) {
            "bool get_combo_must_press_in_order(uint16_t combo_index, combo_t *combo) { (void)combo_index; (void)combo; return false; }"
        } else {
            "bool get_combo_must_press_in_order(uint16_t combo_index, combo_t *combo) {\n" +
                "    (void)combo;\n" +
                "    switch (combo_index) {\n" +
                mustPressInOrderCombos.joinToString("\n") { combo ->
                    "    case ${combo.name}:"
                } +
                "\n        return true;\n" +
                "    default:\n" +
                "        return false;\n" +
                "    }\n" +
                "}"
        }
    val shouldTriggerSignature =
        "bool combo_should_trigger(uint16_t combo_index, combo_t *combo, " +
            "uint16_t keycode, keyrecord_t *record)"
    val shouldTrigger =
        if (shouldTriggerRanges.isEmpty()) {
            "$shouldTriggerSignature { return true; }"
        } else {
            val shouldTriggerConditions =
                shouldTriggerRanges.map { (start, end, check) ->
                    val condition =
                        if (start == end) {
                            "combo_index == $start"
                        } else {
                            "combo_index >= $start && combo_index <= $end"
                        }
                    "    if ($condition) return $check;"
                }
            val pocGuard =
                if (CUSTOM_COMBO_POC_ENABLED) {
                    "    if (combo_index == C_BASE_KC_P) return false;\n"
                } else {
                    ""
                }
            "$shouldTriggerSignature {\n" +
                "    uint8_t active_layer = combo_active_layer();\n" +
                pocGuard +
                shouldTriggerConditions.joinToString("\n") +
                "\n    return true;\n}"
        }

    return listOf(
        "// $generationNote",
        "#include QMK_KEYBOARD_H",
        "#include \"layout.h\"",
        "#include \"unicode_names.h\"",
        "",
        "// Defined in generated.c.",
        "void magic_decode_send(uint16_t offset);",
        "static void remember_real_keycode(uint16_t keycode);",
        "static void clear_last_keycode(void);",
        "static inline void clear_suffix_state(void);",
        "bool process_record_generated(uint16_t keycode, keyrecord_t *record);",
        "bool process_record_user(uint16_t keycode, keyrecord_t *record);",
        "",
        "static uint8_t combo_active_layer(void) {\n" +
            "    return get_highest_layer(layer_state | default_layer_state);\n" +
            "}",
        "",
        "static bool combo_shift_active(void) {\n" +
            "    return (get_mods() | get_oneshot_mods()) & MOD_MASK_SHIFT;\n" +
            "}",
        "",
        traceHelpersC(
            hasNT = "_HANDLER_N_T" in customKeycodes,
            hasING = "_HANDLER_ING" in customKeycodes,
        ),
        "",
        "static void combo_process_keycode(uint16_t keycode) {\n" +
            "    keyrecord_t record = {\n" +
            "        .event = {\n" +
            "            .key = (keypos_t){0, 0},\n" +
            "            .pressed = true,\n" +
            "            .time = timer_read(),\n" +
            "        },\n" +
            "        .tap = {\n" +
            "            .count = 0,\n" +
            "            .interrupted = false,\n" +
            "        },\n" +
            "    };\n" +
            "    process_record_user(keycode, &record);\n" +
            "}",
        "",
        "static void combo_tap_logical(uint16_t keycode) {\n" +
            "#ifdef TRACE_LOGIC\n" +
            "    SEND_STRING(\"[C:\");\n" +
            "    trace_keycode_label(keycode);\n" +
            "    SEND_STRING(\"|L=\");\n" +
            "    trace_layer_label(combo_active_layer());\n" +
            "    SEND_STRING(\"]\");\n" +
            "#endif\n" +
            "    clear_suffix_state();\n" +
            "    remember_real_keycode(keycode);\n" +
            "    keyrecord_t record = {\n" +
            "        .event = {\n" +
            "            .key = (keypos_t){0, 0},\n" +
            "            .pressed = true,\n" +
            "            .time = timer_read(),\n" +
            "        },\n" +
            "        .tap = {\n" +
            "            .count = 0,\n" +
            "            .interrupted = false,\n" +
            "        },\n" +
            "    };\n" +
            "    if (!process_record_generated(keycode, &record)) {\n" +
            "#ifdef TRACE_LOGIC\n" +
            "        SEND_STRING(\"[CH]\");\n" +
            "#endif\n" +
            "        return;\n" +
            "    }\n" +
            "#ifdef TRACE_LOGIC\n" +
            "    SEND_STRING(\"[CR:\");\n" +
            "    trace_keycode_label(keycode);\n" +
            "    SEND_STRING(\"]\");\n" +
            "#endif\n" +
            "    tap_code16(keycode);\n" +
            "}",
        "",
        triggerArrays,
        "",
        enum,
        "",
        table,
        "",
        "uint16_t COMBO_LEN = ARRAY_SIZE(key_combos);",
        "",
        getComboTerm,
        "",
        getComboMustPressInOrder,
        "",
        shouldTrigger,
        "",
        processEvent,
        "",
    ).joinToString("\n")
}

private fun addMagic(
    translator: QmkTranslator,
    row: List<String>,
    pos: KeyPosition,
    stringOffsetConstants: Map<String, String>,
    cycleData: List<CycleEntry>,
) {
    val precedingChar = row[0]
    val base = translator.toQmk(precedingChar, pos)
    row.drop(1).forEachIndexed { index, def ->
        if (def.isNotBlank()) {
            addMagicEntry(
                translator,
                pos,
                translator.magic[index].press,
                base,
                precedingChar,
                def,
                stringOffsetConstants,
                cycleData,
            )
        }
    }
}

private fun addMagicEntry(
    translator: QmkTranslator,
    pos: KeyPosition,
    map: MutableMap<QmkKey, MagicCommand>,
    base: QmkKey,
    precedingChar: String,
    def: String,
    stringOffsetConstants: Map<String, String>,
    cycleData: List<CycleEntry>,
) {
    map[base] = magicCommand(translator, pos, base, precedingChar, def, stringOffsetConstants, cycleData)
}

private fun magicCommand(
    translator: QmkTranslator,
    pos: KeyPosition,
    base: QmkKey,
    precedingChar: String,
    def: String,
    stringOffsetConstants: Map<String, String>,
    cycleData: List<CycleEntry>,
): MagicCommand {
    val spec = parseMagicSpec(def, translator, pos)
    val resolvedDef = spec.resolvedDef
    return when {
        resolvedDef == "[bspc]" -> {
            // An explicit backspace deletes once, including after a space.
            // Remember it like other single-key magic outputs so it can repeat.
            magicTapCommand(QmkKey.of("KC_BSPC"), precedingChar, replaceable = false, forceReplace = spec.forceReplace)
        }

        isBracketToken(resolvedDef) -> {
            val bracketName = resolvedDef.removeSurrounding("[", "]")
            MagicCommand(
                bracketCommand(bracketName, pos, stringOffsetConstants),
                rememberedKeycode = if (bracketName == "dotSpc") "KC_SPC" else null,
                reverseSafe = bracketName == "dotSpc",
            )
        }

        translator.symbols.customKeycodes.contains(resolvedDef) || qmkPrefixes.any { resolvedDef.startsWith(it) } -> {
            magicTapCommand(QmkKey.of(resolvedDef), precedingChar, replaceable = true, forceReplace = spec.forceReplace)
        }

        resolvedDef.length == 1 -> {
            val qmk = translator.toQmk(resolvedDef, pos)
            val isLetterOutput = resolvedDef[0].isLetter()
            magicTapCommand(qmk, precedingChar, replaceable = !isLetterOutput, forceReplace = spec.forceReplace)
        }

        isWord(resolvedDef) || isBareWord(resolvedDef) -> {
            val quoted = isWord(resolvedDef)
            val str = if (quoted) extractString(resolvedDef) else resolvedDef
            val output = if (quoted) str else "$str "
            val prevIsLetter = precedingChar.length == 1 && precedingChar[0].isLetter()
            val outputStartsWithPreceding = prevIsLetter && output.startsWith(precedingChar)
            val shouldReplace = !outputStartsWithPreceding && (spec.forceReplace || prevIsLetter)
            val emitted =
                if (outputStartsWithPreceding) {
                    output.drop(precedingChar.length)
                } else {
                    output
                }
            val suffix = if (quoted) "'\\0'" else cSuffixEnding(str)
            val offset = stringOffsetConstants.getValue(emitted)
            val cycleOffset =
                if (quoted) {
                    NO_CYCLE_OFFSET
                } else {
                    cycleLiteral(output, cycleData, stringOffsetConstants)
                }
            val send =
                if (outputStartsWithPreceding) {
                    if (quoted) {
                        annotateMagicSend("magic_decode_send($offset);", emitted, output)
                    } else {
                        annotateMagicSend(
                            "magic_decode_send_suffix_cycle($offset, $suffix, $cycleOffset);",
                            emitted,
                            output,
                        )
                    }
                } else if (shouldReplace) {
                    annotateMagicSend(
                        "magic_replace_decode_send_cap_cycle($offset, $suffix, $cycleOffset);",
                        emitted,
                        output,
                    )
                } else {
                    annotateMagicSend("magic_decode_send_cap_cycle($offset, $suffix, $cycleOffset);", emitted, output)
                }
            // Word-output helpers remember their trailing space themselves.
            // Prefix-stripped literals use the plain decoder, so retain their
            // actual final character here (e.g. "ment" -> KC_T).
            val rememberedKeycode =
                if (output.last() == ' ' && !(quoted && outputStartsWithPreceding)) {
                    null
                } else {
                    translator.toQmk(output.last().toString(), pos).key
                }
            MagicCommand(send, rememberedKeycode = rememberedKeycode, reverseSafe = shouldReplace)
        }

        else -> {
            throw IllegalArgumentException("unknown command '$resolvedDef' in $pos")
        }
    }
}

private fun magicTapCommand(
    qmk: QmkKey,
    precedingChar: String,
    replaceable: Boolean,
    forceReplace: Boolean = false,
): MagicCommand {
    val shouldReplace = isMagicReplaceablePreceding(precedingChar) && (forceReplace || replaceable)
    return if (shouldReplace) {
        MagicCommand("magic_replace_tap_repeatable(${qmk.key});", qmk.key, qmk.key, reverseSafe = true)
    } else {
        MagicCommand(repeatableTap(qmk), qmk.key, qmk.key)
    }
}

private fun isBareWord(def: String): Boolean =
    def.length > 1 &&
        !isQuotedString(def) &&
        !def.startsWith("[")

private fun isBracketToken(def: String): Boolean = def.startsWith("[") && def.endsWith("]")

private fun isMagicReplaceablePreceding(precedingChar: String): Boolean =
    precedingChar == "spc" ||
        (precedingChar.length == 1 && precedingChar[0].isLetter())

private fun bracketCommand(
    name: String,
    pos: KeyPosition,
    stringOffsetConstants: Map<String, String>,
): String =
    when (name) {
        "dotSpc" -> {
            val offset = stringOffsetConstants.getValue(". ")
            "${annotateMagicSend("magic_replace_decode_send_cap($offset, '\\0');", ". ")} " +
                "add_oneshot_mods(MOD_BIT(KC_LSFT)); clear_suffix_state();"
        }

        else -> {
            throw IllegalArgumentException("unknown bracket token '[$name]' in $pos")
        }
    }

private fun isWord(alt: String) = isQuotedString(alt)

private fun extractString(alt: String): String =
    when {
        alt.length >= 2 && alt.startsWith("\"") && alt.endsWith("\"") -> alt.removeSurrounding("\"")
        alt.length >= 2 && alt.startsWith("'") && alt.endsWith("'") -> alt.removeSurrounding("'")
        else -> alt
    }

private fun isQuotedString(value: String): Boolean =
    value.length >= 2 &&
        (
            (value.startsWith("\"") && value.endsWith("\"")) ||
                (value.startsWith("'") && value.endsWith("'"))
        )

private fun sendString(alt: String) = "SEND_STRING($alt)"

private fun repeatableTap(qmk: QmkKey) = "magic_tap_repeatable(${qmk.key});"

private fun cycleLiteral(
    output: String,
    cycleData: List<CycleEntry>,
    stringOffsetConstants: Map<String, String>,
): String =
    cycleData
        .firstOrNull { it.current == output }
        ?.current
        ?.let(stringOffsetConstants::getValue) ?: NO_CYCLE_OFFSET

private fun annotateMagicSend(
    statement: String,
    emitted: String,
    fullOutput: String = emitted,
): String {
    val detail =
        if (emitted == fullOutput) {
            "emits ${cStringLiteral(emitted)}"
        } else {
            "emits ${cStringLiteral(emitted)} -> ${cStringLiteral(fullOutput)}"
        }
    return "$statement /* $detail */"
}

private fun cStringLiteral(value: String): String =
    buildString {
        append('"')
        value.forEach { char ->
            when (char) {
                '\\' -> append("\\\\")
                '"' -> append("\\\"")
                '\n' -> append("\\n")
                '\r' -> append("\\r")
                '\t' -> append("\\t")
                else -> append(char)
            }
        }
        append('"')
    }

private fun resolveMagicDefinition(
    def: String,
    translator: QmkTranslator,
    pos: KeyPosition,
): String =
    if (translator.symbols.mapping.containsKey(def)) {
        translator.symbols.replace(def, pos, translator)
    } else if (def.startsWith("#") && def.length > 1) {
        throw IllegalArgumentException("symbol '$def' not found in Symbols table at $pos")
    } else {
        def
    }

private fun parseMagicSpec(
    def: String,
    translator: QmkTranslator,
    pos: KeyPosition,
): MagicSpec {
    val forceReplace = def.startsWith(MAGIC_REPLACE_PREFIX)
    val rawDef = if (forceReplace) def.removePrefix(MAGIC_REPLACE_PREFIX).trimStart() else def
    return MagicSpec(forceReplace, resolveMagicDefinition(rawDef, translator, pos))
}

private fun collectMagicOutputs(
    tables: Tables,
    translator: QmkTranslator,
): Set<String> {
    val outputs = mutableSetOf<String>()
    magicRows(tables.getOptional("Magic").orEmpty()).forEach { row ->
        val precedingChar = row[0]
        row.drop(1).forEach { def ->
            val spec = parseMagicSpec(def, translator, invalidPos)
            magicEmittedString(precedingChar, spec, translator)?.let(outputs::add)
            magicFullOutputString(precedingChar, spec, translator)?.let(outputs::add)
            bracketOutputString(spec.resolvedDef)?.let(outputs::add)
        }
    }
    return outputs
}

private fun validateMagicWords(
    tables: Tables,
    translator: QmkTranslator,
) {
    val seen = mutableMapOf<String, MagicWordLocation>()
    magicRows(tables.getOptional("Magic").orEmpty()).forEach { row ->
        val precedingChar = row[0]
        if (!(precedingChar.length == 1 && precedingChar[0].isLetter())) {
            return@forEach
        }
        row.drop(1).forEachIndexed { index, def ->
            val resolvedDef = parseMagicSpec(def, translator, invalidPos).resolvedDef
            if (!isBareWord(resolvedDef)) {
                return@forEachIndexed
            }
            val current =
                MagicWordLocation(
                    precedingChar = precedingChar,
                    trigger =
                        translator.magic
                            .getOrNull(index)
                            ?.trigger
                            ?.key ?: "column ${index + 2}",
                )
            val previous = seen.putIfAbsent(resolvedDef, current)
            require(previous == null) {
                val duplicate = checkNotNull(previous)
                "duplicate magic word '$resolvedDef' at ${current.precedingChar}+${current.trigger} " +
                    "(already defined at ${duplicate.precedingChar}+${duplicate.trigger})"
            }
        }
    }
}

private fun magicEmittedString(
    precedingChar: String,
    spec: MagicSpec,
    translator: QmkTranslator,
): String? {
    val def = spec.resolvedDef
    if (translator.symbols.customKeycodes.contains(def) || qmkPrefixes.any { def.startsWith(it) }) {
        return null
    }
    if (!(isWord(def) || isBareWord(def))) {
        return null
    }
    val quoted = isWord(def)
    val str = if (quoted) extractString(def) else def
    val output = if (quoted) str else "$str "
    val prevIsLetter = precedingChar.length == 1 && precedingChar[0].isLetter()
    return if (prevIsLetter && output.startsWith(precedingChar)) {
        output.drop(precedingChar.length)
    } else {
        output
    }
}

private fun magicFullOutputString(
    precedingChar: String,
    spec: MagicSpec,
    translator: QmkTranslator,
): String? {
    val def = spec.resolvedDef
    if (translator.symbols.customKeycodes.contains(def) || qmkPrefixes.any { def.startsWith(it) }) {
        return null
    }
    if (!(isWord(def) || isBareWord(def))) {
        return null
    }
    val quoted = isWord(def)
    val str = if (quoted) extractString(def) else def
    return if (quoted) str else "$str "
}

private fun bracketOutputString(def: String): String? =
    when (def) {
        "[dotSpc]" -> ". "
        else -> null
    }

private fun readCycleData(tables: Tables): CycleData {
    val cycleTable = tables.getOptional("Cycle").orEmpty()
    if (cycleTable.isEmpty()) {
        return CycleData(emptyList(), emptySet(), emptyList())
    }

    val entries = mutableListOf<Pair<String, String>>()
    val outputs = mutableSetOf<String>()
    val seen = mutableMapOf<String, String>()

    cycleTable.forEachIndexed { rowIndex, row ->
        val items =
            row
                .map(::cycleItem)
                .filter { it.isNotBlank() }
        require(items.size >= 2) {
            "Cycle row ${rowIndex + 1} must contain at least two items: $row"
        }
        items.forEach { item ->
            val canonical = canonicalCycleItem(item)
            val previous = seen.putIfAbsent(canonical, item)
            require(previous == null) {
                "duplicate Cycle item '$item' (already defined as '$previous')"
            }
            outputs += cycleOutput(item)
        }
        items.zip(items.drop(1) + items.first()).forEach { (current, next) ->
            entries += cycleOutput(current) to cycleOutput(next)
        }
    }

    return CycleData(
        entries =
            entries.map { (current, next) ->
                CycleEntry(current, next, -1, -1, -1)
            },
        outputs = outputs,
        rows = cycleTable.map { row -> row.map(::cycleItem).filter { it.isNotBlank() } },
    )
}

private fun validateCycleEntriesUsed(
    cycleData: CycleData,
    magicOutputs: Set<String>,
) {
    cycleData.rows.forEachIndexed { rowIndex, row ->
        val rowOutputs = row.map(::cycleOutput)
        require(rowOutputs.any(magicOutputs::contains)) {
            val items = row.joinToString(", ") { cStringLiteral(it) }
            "unused Cycle row ${rowIndex + 1}: $items"
        }
    }
}

private fun encodeCycleEntries(
    cycleData: CycleData,
    stringOffsets: Map<String, Int>,
): List<CycleEntry> =
    cycleData.entries
        .map { entry ->
            entry.copy(
                currentOffset = stringOffsets.getValue(entry.current),
                nextOffset = stringOffsets.getValue(entry.next),
                commonPrefixLength = commonPrefixLength(entry.current, entry.next),
            )
        }.sortedBy { it.currentOffset }

private fun magicCycleData(
    entries: List<CycleEntry>,
    stringOffsetConstants: Map<String, String>,
): String {
    val declarations =
        if (entries.isEmpty()) {
            ""
        } else {
            val rows =
                entries.joinToString(",\n") {
                    val lastChar = cSuffixEnding(it.next.removeSuffix(" "))
                    val currentOffset = stringOffsetConstants.getValue(it.current)
                    val nextOffset = stringOffsetConstants.getValue(it.next)
                    "    { $currentOffset, $nextOffset, ${it.commonPrefixLength}, $lastChar }"
                }
            """
typedef struct {
    uint16_t current_offset;
    uint16_t next_offset;
    uint8_t common_prefix_length;
    uint8_t next_last_char;
} magic_cycle_entry_t;

static const magic_cycle_entry_t magic_cycle_entries[] = {
$rows
};
            """.trimIndent()
        }

    val lookup =
        if (entries.isEmpty()) {
            """
static bool magic_cycle_lookup(uint16_t current_offset, uint16_t* next_offset, uint8_t* next_last_char) {
    (void)current_offset;
    (void)next_offset;
    (void)next_last_char;
    return false;
}
            """.trimIndent()
        } else {
            """

static bool magic_cycle_lookup(uint16_t current_offset, uint16_t* next_offset, uint8_t* next_last_char) {
    int low = 0;
    int high = (int)(sizeof(magic_cycle_entries) / sizeof(magic_cycle_entries[0])) - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        uint16_t mid_offset = magic_cycle_entries[mid].current_offset;
        if (mid_offset == current_offset) {
            *next_offset = magic_cycle_entries[mid].next_offset;
            suffix_cycle_common_prefix_length = magic_cycle_entries[mid].common_prefix_length;
            *next_last_char = magic_cycle_entries[mid].next_last_char;
            return true;
        }
        if (mid_offset < current_offset) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return false;
}
            """.trimIndent()
        }

    return """
$declarations
$lookup

#define MAGIC_CYCLE_NONE UINT16_MAX

static inline void set_suffix_word_state(uint8_t ending, uint16_t cycle_offset, bool capitalize) {
    suffix_active = true;
    set_magic_ending(ending);
    suffix_cycle_offset = cycle_offset;
    suffix_cycle_capitalize = capitalize;
}

static void magic_decode_send_cap_cycle(uint16_t offset, uint8_t suffix, uint16_t cycle_offset) {
    bool capitalize = magic_capitalize_next;
    if (capitalize) {
        add_oneshot_mods(MOD_BIT(KC_LSFT));
    }
    magic_decode_send(offset);
    magic_remembered_keycode = KC_SPC;
    if (suffix != '\0') {
        set_suffix_word_state(suffix, cycle_offset, capitalize);
    }
    magic_capitalize_next = false;
}

static void magic_decode_send_suffix_cycle(uint16_t offset, uint8_t suffix, uint16_t cycle_offset) {
    bool capitalize = magic_capitalize_next;
    magic_decode_send(offset);
    magic_remembered_keycode = KC_SPC;
    set_suffix_word_state(suffix, cycle_offset, capitalize);
    magic_capitalize_next = false;
}

static void magic_replace_decode_send_cap_cycle(uint16_t offset, uint8_t suffix, uint16_t cycle_offset) {
    if (magic_context_key_emitted) {
        tap_code16(KC_BSPC);
    }
    magic_decode_send_cap_cycle(offset, suffix, cycle_offset);
}

static bool process_magic_cycle_next(void) {
    uint16_t next_offset = 0;
    uint8_t next_last_char = 0;
    if (suffix_cycle_offset == MAGIC_CYCLE_NONE || !magic_cycle_lookup(suffix_cycle_offset, &next_offset, &next_last_char)) {
        clear_suffix_state();
        return false;
    }
    tap_code16(KC_BSPC);
    uint8_t current_length = magic_string_data[suffix_cycle_offset];
    uint8_t delete_count = current_length - 1 - suffix_cycle_common_prefix_length;
    for (uint8_t i = 0; i < delete_count; i++) {
        tap_code16(KC_BSPC);
    }
    if (suffix_cycle_capitalize && suffix_cycle_common_prefix_length == 0) {
        add_oneshot_mods(MOD_BIT(KC_LSFT));
    }
    magic_decode_send_skip(next_offset, suffix_cycle_common_prefix_length);
    set_suffix_word_state(next_last_char, next_offset, suffix_cycle_capitalize);
    return true;
}
        """.trimIndent()
}

private fun cycleItem(value: String): String =
    if (isQuotedString(value)) {
        extractString(value)
    } else {
        value.trim()
    }

private fun cycleOutput(value: String): String = "${cycleItem(value)} "

private fun canonicalCycleItem(value: String): String = cycleItem(value).lowercase()

private fun cCharLiteral(value: Char): String =
    when (value) {
        '\\' -> "'\\\\'"
        '\'' -> "'\\''"
        '\n' -> "'\\n'"
        '\r' -> "'\\r'"
        '\t' -> "'\\t'"
        else -> "'$value'"
    }

private fun cSuffixEnding(word: String): String {
    val normalized = word.lowercase()
    val consonants = "bcdfghjklmnpqrstvwxyz"
    val special =
        when {
            normalized.endsWith(
                'y',
            ) && normalized.getOrNull(normalized.lastIndex - 1)?.let { it in consonants } == true -> true

            normalized.endsWith(
                "le",
            ) && normalized.getOrNull(normalized.lastIndex - 2)?.let { it in consonants } == true -> true

            normalized.endsWith("sh") || normalized.endsWith("ch") -> true

            else -> false
        }
    val last = cCharLiteral(normalized.last())
    return if (special) "($last | SUFFIX_SPECIAL_ENDING)" else last
}

private fun commonPrefixLength(
    left: String,
    right: String,
): Int {
    val max = minOf(left.length, right.length)
    for (index in 0 until max) {
        if (left[index] != right[index]) {
            return index
        }
    }
    return max
}

fun customKeycodes(
    translator: QmkTranslator,
    type: CustomCommandType,
): String =
    translator.symbols.customKeycodes.entries
        .filter { it.value.command?.type == type }
        .map {
            translator.ignoreUnexpected.add(it.key)
            "case _HANDLER_${it.key}: ${it.value.command!!.cStatements.joinToString("; ")}; return false;"
        }.indented(12)

fun holdOnOtherKeyPress(layerTapToggle: Set<QmkKey>): String =
    layerTapToggle
        .map {
            "case $it: return true;"
        }.indented(4)

private fun List<String>.indented(indent: Int): String = this.joinToString("\n").prependIndent(" ".repeat(indent))

fun LayerName.const() = "_${this.uppercase()}"

private fun replaceTemplate(
    src: File,
    dst: File,
    vars: Map<String, String>,
) {
    dst.writeText(
        renderTraceLogic(
            vars.entries.fold(src.readText()) { acc, entry ->
                acc.replace("\${${entry.key}}", entry.value)
            },
        ),
    )
}
