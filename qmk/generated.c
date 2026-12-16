/* THIS FILE WAS GENERATED!
 *
 * file is generated from https://github.com/zeitlinger/keyboard/blob/main/README.md
 */

int layer = _BASE;

static bool magic_capitalize_next = false;
static bool magic_context_key_emitted = true;
static uint16_t magic_remembered_keycode = KC_NO;

// Magic string decoder lookup tables
#define MAGIC_STRING_APOSTROPHE_D 9
#define MAGIC_STRING_APOSTROPHE_L_L 12
#define MAGIC_STRING_APOSTROPHE_R_E 16
#define MAGIC_STRING_APOSTROPHE_S 20
#define MAGIC_STRING_APOSTROPHE_V_E 23
#define MAGIC_STRING_A_D_D_R_E_S_S 57
#define MAGIC_STRING_A_E 62
#define MAGIC_STRING_A_L_I_D_A_T_E 64
#define MAGIC_STRING_A_L_R_E_A_D_Y 69
#define MAGIC_STRING_A_L_W_A_Y_S 75
#define MAGIC_STRING_A_N_D 0
#define MAGIC_STRING_A_N_D_2 81
#define MAGIC_STRING_A_N_G_U_A_G_E 84
#define MAGIC_STRING_A_N_Y_T_H_I_N_G 89
#define MAGIC_STRING_A_P_P_L_Y 95
#define MAGIC_STRING_A_P_P_R_O_V_A_L 102
#define MAGIC_STRING_A_P_P_R_O_V_E 110
#define MAGIC_STRING_A_S_N_APOSTROPHE_T 117
#define MAGIC_STRING_B_E_C_A_M_E 122
#define MAGIC_STRING_B_E_C_A_U_S_E 129
#define MAGIC_STRING_B_E_C_O_M_E 136
#define MAGIC_STRING_B_E_F_O_R_E 143
#define MAGIC_STRING_B_U_T 4
#define MAGIC_STRING_C_H_A_N_G_E 149
#define MAGIC_STRING_C_O_N_F_U_S_I_N_G 154
#define MAGIC_STRING_C_O_U_L_D 161
#define MAGIC_STRING_C_R_E_E_N_S_H_O_T 166
#define MAGIC_STRING_DOT 27
#define MAGIC_STRING_D_I_D_N_APOSTROPHE_T 173
#define MAGIC_STRING_D_I_F_F_I_C_U_L_T_Y 178
#define MAGIC_STRING_D_I_S_A_B_L_E 188
#define MAGIC_STRING_D_O_E_S 194
#define MAGIC_STRING_D_O_E_S_N_APOSTROPHE_T 198
#define MAGIC_STRING_D_O_N_APOSTROPHE_T 204
#define MAGIC_STRING_E_C_A_U_S_E 209
#define MAGIC_STRING_E_C_O_M_E 215
#define MAGIC_STRING_E_H 221
#define MAGIC_STRING_E_N_A_B_L_E 223
#define MAGIC_STRING_E_N_E_R_A_T_E 229
#define MAGIC_STRING_E_N_T 234
#define MAGIC_STRING_E_O_P_L_E 237
#define MAGIC_STRING_E_P_L_Y 242
#define MAGIC_STRING_E_Q_U_I_R_E 248
#define MAGIC_STRING_E_R_S_I_O_N 254
#define MAGIC_STRING_E_U 259
#define MAGIC_STRING_E_V_E_R_Y_T_H_I_N_G 261
#define MAGIC_STRING_E_X_A_M_P_L_E 269
#define MAGIC_STRING_E_X_C_E_P_T 277
#define MAGIC_STRING_E_X_C_E_P_T_I_O_N 284
#define MAGIC_STRING_E_X_C_L_U_D_E 293
#define MAGIC_STRING_E_X_I_T 300
#define MAGIC_STRING_E_X_P_L_A_I_N 305
#define MAGIC_STRING_E_X_P_L_A_N_A_T_I_O_N 312
#define MAGIC_STRING_E_X_P_L_I_C_I_T 321
#define MAGIC_STRING_F_O_C_U_S_E_D 329
#define MAGIC_STRING_F_O_L_L_O_W_I_N_G 336
#define MAGIC_STRING_G_E_N_E_R_A_T_E 343
#define MAGIC_STRING_G_E_N_E_R_A_T_I_O_N 349
#define MAGIC_STRING_G_O_E_S 356
#define MAGIC_STRING_G_R_E_G_O_R 360
#define MAGIC_STRING_G_R_E_G_O_R_DOT_Z_E_I_T_L_I_N_G_E_R_U0040_G_R_A_F_A_N_A_DOT_C_O_M 364
#define MAGIC_STRING_G_R_E_G_O_R_U0040_Z_E_I_T_L_I_N_G_E_R_DOT_D_E 385
#define MAGIC_STRING_H_O_U_G_H 398
#define MAGIC_STRING_H_O_U_G_H_T 402
#define MAGIC_STRING_H_O_U_L_D 407
#define MAGIC_STRING_H_R_E_A_D 411
#define MAGIC_STRING_H_R_O_U_G_H 415
#define MAGIC_STRING_H_Y 420
#define MAGIC_STRING_H_Y_2 423
#define MAGIC_STRING_I_APOSTROPHE_D 30
#define MAGIC_STRING_I_APOSTROPHE_L_L 34
#define MAGIC_STRING_I_APOSTROPHE_M 39
#define MAGIC_STRING_I_APOSTROPHE_V_E 44
#define MAGIC_STRING_I_D_N_APOSTROPHE_T 427
#define MAGIC_STRING_I_F_F_I_C_U_L_T_Y 432
#define MAGIC_STRING_I_G_R_A_T_E 442
#define MAGIC_STRING_I_M_I_L_A_R 447
#define MAGIC_STRING_I_M_P_L_E_M_E_N_T 453
#define MAGIC_STRING_I_M_P_L_E_M_E_N_T_A_T_I_O_N 461
#define MAGIC_STRING_I_M_P_O_R_T_A_N_T 472
#define MAGIC_STRING_I_M_P_O_S_S_I_B_L_E 480
#define MAGIC_STRING_I_M_P_R_O_V_E 489
#define MAGIC_STRING_I_M_P_R_O_V_E_M_E_N_T 496
#define MAGIC_STRING_I_N_S_T_R_U_C_T_I_O_N 506
#define MAGIC_STRING_I_N_S_T_R_U_M_E_N_T 514
#define MAGIC_STRING_I_N_S_T_R_U_M_E_N_T_A_T_I_O_N 521
#define MAGIC_STRING_I_O_N 531
#define MAGIC_STRING_J_U_S_T 534
#define MAGIC_STRING_K_N_E_W 538
#define MAGIC_STRING_K_N_O_W 543
#define MAGIC_STRING_K_N_O_W_L_E_D_G_E 548
#define MAGIC_STRING_K_N_O_W_N 555
#define MAGIC_STRING_L_A_N_G_U_A_G_E 560
#define MAGIC_STRING_L_G_T_M 49
#define MAGIC_STRING_M_A_N_A_G_E_M_E_N_T 566
#define MAGIC_STRING_M_E_N_T 574
#define MAGIC_STRING_M_E_R_G_E 578
#define MAGIC_STRING_M_I_G_R_A_T_E 583
#define MAGIC_STRING_M_I_G_R_A_T_I_O_N 589
#define MAGIC_STRING_N_APOSTROPHE_T 596
#define MAGIC_STRING_N_O_W 600
#define MAGIC_STRING_O_B_S_E_R_V_A_B_I_L_I_T_Y 604
#define MAGIC_STRING_O_C_U_S_E_D 616
#define MAGIC_STRING_O_E 622
#define MAGIC_STRING_O_E_S 624
#define MAGIC_STRING_O_E_S_N_APOSTROPHE_T 627
#define MAGIC_STRING_O_H 632
#define MAGIC_STRING_O_M_E_T_H_I_N_G 634
#define MAGIC_STRING_O_N_APOSTROPHE_T 641
#define MAGIC_STRING_O_N_L_Y 645
#define MAGIC_STRING_O_R_K 650
#define MAGIC_STRING_O_U_L_D 654
#define MAGIC_STRING_P_E_O_P_L_E 658
#define MAGIC_STRING_P_E_R_F_O_R_M_A_N_C_E 664
#define MAGIC_STRING_P_L 673
#define MAGIC_STRING_P_O_S_S_I_B_L_E 676
#define MAGIC_STRING_P_P_L 683
#define MAGIC_STRING_Q_U 54
#define MAGIC_STRING_Q_U_2 687
#define MAGIC_STRING_Q_U_E_S_T_I_O_N 690
#define MAGIC_STRING_R_E_P_L_Y 696
#define MAGIC_STRING_R_E_Q_U_I_R_E 702
#define MAGIC_STRING_R_E_Q_U_I_R_E_M_E_N_T 708
#define MAGIC_STRING_R_E_S_O_L_U_T_I_O_N 716
#define MAGIC_STRING_R_E_S_O_L_V_E 723
#define MAGIC_STRING_S_C_R_E_E_N_S_H_O_T 729
#define MAGIC_STRING_S_H_O_U_L_D 737
#define MAGIC_STRING_S_I_M_I_L_A_R 742
#define MAGIC_STRING_S_I_O_N 748
#define MAGIC_STRING_S_O_M_E_T_H_I_N_G 751
#define MAGIC_STRING_S_U_G_G_E_S_T 758
#define MAGIC_STRING_T_H_A_N_K_S 771
#define MAGIC_STRING_T_H_A_N_K_Y_O_U 763
#define MAGIC_STRING_T_H_E 776
#define MAGIC_STRING_T_H_I_N_K 779
#define MAGIC_STRING_T_H_O_U_G_H 784
#define MAGIC_STRING_T_H_O_U_G_H_T 789
#define MAGIC_STRING_T_H_R_E_A_D 794
#define MAGIC_STRING_T_H_R_O_U_G_H 799
#define MAGIC_STRING_T_I_O_N 804
#define MAGIC_STRING_U_H 807
#define MAGIC_STRING_U_N_D_E_R_S_T_A_N_D 809
#define MAGIC_STRING_U_P_D_A_T_E 816
#define MAGIC_STRING_U_P_G_R_A_D_E 822
#define MAGIC_STRING_V_A_L_I_D_A_T_E 828
#define MAGIC_STRING_V_A_L_I_D_A_T_I_O_N 834
#define MAGIC_STRING_V_E_R_S_I_O_N 841
#define MAGIC_STRING_W_A_S_N_APOSTROPHE_T 847
#define MAGIC_STRING_W_E_APOSTROPHE_R_E 853
#define MAGIC_STRING_W_H_Y 859
#define MAGIC_STRING_W_L 864
#define MAGIC_STRING_W_O_N_APOSTROPHE_T 867
#define MAGIC_STRING_W_O_R_K 872
#define MAGIC_STRING_W_O_U_L_D 877
#define MAGIC_STRING_Y_R 882
#define MAGIC_STRING_Z_E_I_T_L_I_N_G_E_R 885
#define MAGIC_STRING_Z_E_I_T_L_I_N_G_E_R_U0040_G_M_A_I_L_DOT_C_O_M 892

static const char magic_char_4bit[] = {
    ' ', 'e', 'n', 'o', 't', 'i', 'a', 'r', 'l', 's', 'g', 'u', 'd', 'h'
};

static const char magic_char_extended[] = {
    'm', 'p', 'c', '\'', 'y', 'w', 'v', 'b', 'f', 'k', 'x', '.', 'q', 'I', 'z', '@', 'G', 'L', 'M', 'Q', 'T', 'j'
};

static const uint8_t magic_string_data[] = {
    0x05, 0x06, 0x2c, 0x00, 0x05, 0x0f, 0xe7, 0xb4, 0x00, 0x03, 0xe3, 0xc0, 0x04, 0xe3, 0x88, 0x00,
    0x04, 0xe3, 0x71, 0x00, 0x03, 0xe3, 0x90, 0x04, 0xe3, 0xe6, 0x10, 0x02, 0xeb, 0x00, 0x04, 0xed,
    0xe3, 0xc0, 0x05, 0xed, 0xe3, 0x88, 0x00, 0x04, 0xed, 0xe3, 0xe0, 0x00, 0x05, 0xed, 0xe3, 0xe6,
    0x10, 0x04, 0xf1, 0xf0, 0xf4, 0xf2, 0x02, 0xf3, 0xb0, 0x08, 0x6c, 0xc7, 0x19, 0x90, 0x02, 0x61,
    0x08, 0x68, 0x5c, 0x64, 0x10, 0x08, 0x68, 0x71, 0x6c, 0xe4, 0x00, 0x07, 0x68, 0xe5, 0x6f, 0xe4,
    0x90, 0x04, 0x62, 0xc0, 0x08, 0x62, 0xab, 0x6a, 0x10, 0x09, 0x62, 0xe4, 0x4d, 0x52, 0xa0, 0x06,
    0x6f, 0xe1, 0xe1, 0x8f, 0xe4, 0x00, 0x09, 0x6f, 0xe1, 0xe1, 0x73, 0xe6, 0x68, 0x00, 0x08, 0x6f,
    0xe1, 0xe1, 0x73, 0xe6, 0x10, 0x06, 0x69, 0x2f, 0xe3, 0x40, 0x07, 0xe7, 0x1f, 0xe2, 0x6f, 0xe0,
    0x10, 0x08, 0xe7, 0x1f, 0xe2, 0x6b, 0x91, 0x00, 0x07, 0xe7, 0x1f, 0xe2, 0x3f, 0xe0, 0x10, 0x07,
    0xe7, 0x1f, 0xe8, 0x37, 0x10, 0x07, 0xe2, 0xd6, 0x2a, 0x10, 0x0a, 0xe2, 0x32, 0xe8, 0xb9, 0x52,
    0xa0, 0x06, 0xe2, 0x3b, 0x8c, 0x00, 0x0a, 0xe2, 0x71, 0x12, 0x9d, 0x34, 0x00, 0x07, 0xc5, 0xc2,
    0xe3, 0x40, 0x0b, 0xc5, 0xe8, 0xe8, 0x5f, 0xe2, 0xb8, 0x4f, 0xe4, 0x00, 0x08, 0xc5, 0x96, 0xe7,
    0x81, 0x00, 0x05, 0xc3, 0x19, 0x00, 0x08, 0xc3, 0x19, 0x2f, 0xe3, 0x40, 0x06, 0xc3, 0x2f, 0xe3,
    0x40, 0x07, 0x1f, 0xe2, 0x6b, 0x91, 0x00, 0x06, 0x1f, 0xe2, 0x3f, 0xe0, 0x10, 0x02, 0x1d, 0x07,
    0x12, 0x6f, 0xe7, 0x81, 0x00, 0x08, 0x12, 0x17, 0x64, 0x10, 0x03, 0x12, 0x40, 0x06, 0x13, 0xe1,
    0x81, 0x00, 0x05, 0x1f, 0xe1, 0x8f, 0xe4, 0x00, 0x07, 0x1f, 0xec, 0xb5, 0x71, 0x00, 0x07, 0x17,
    0x95, 0x32, 0x00, 0x02, 0x1b, 0x0b, 0x1f, 0xe6, 0x17, 0xe4, 0x4d, 0x52, 0xa0, 0x08, 0x1f, 0xea,
    0x6f, 0xe0, 0xe1, 0x81, 0x00, 0x07, 0x1f, 0xea, 0xe2, 0x1f, 0xe1, 0x40, 0x0a, 0x1f, 0xea, 0xe2,
    0x1f, 0xe1, 0x45, 0x32, 0x00, 0x08, 0x1f, 0xea, 0xe2, 0x8b, 0xc1, 0x00, 0x05, 0x1f, 0xea, 0x54,
    0x00, 0x08, 0x1f, 0xea, 0xe1, 0x86, 0x52, 0x00, 0x0c, 0x1f, 0xea, 0xe1, 0x86, 0x26, 0x45, 0x32,
    0x00, 0x09, 0x1f, 0xea, 0xe1, 0x85, 0xe2, 0x54, 0x00, 0x08, 0xe8, 0x3f, 0xe2, 0xb9, 0x1c, 0x00,
    0x0a, 0xe8, 0x38, 0x83, 0xe5, 0x52, 0xa0, 0x09, 0xa1, 0x21, 0x76, 0x41, 0x00, 0x0b, 0xa1, 0x21,
    0x76, 0x45, 0x32, 0x00, 0x05, 0xa3, 0x19, 0x00, 0x06, 0xa7, 0x1a, 0x37, 0x1d, 0xa7, 0x1a, 0x37,
    0xeb, 0xee, 0x15, 0x48, 0x52, 0xa1, 0x7f, 0xef, 0xa7, 0x6f, 0xe8, 0x62, 0x6f, 0xeb, 0xe2, 0x3f,
    0xe0, 0x14, 0xa7, 0x1a, 0x37, 0xef, 0xee, 0x15, 0x48, 0x52, 0xa1, 0x7f, 0xeb, 0xc1, 0x06, 0xd3,
    0xba, 0xd0, 0x07, 0xd3, 0xba, 0xd4, 0x00, 0x06, 0xd3, 0xb8, 0xc0, 0x06, 0xd7, 0x16, 0xc0, 0x07,
    0xd7, 0x3b, 0xad, 0x00, 0x02, 0xdf, 0xe4, 0x03, 0xdf, 0xe4, 0x00, 0x06, 0x5c, 0x2f, 0xe3, 0x40,
    0x0a, 0x5f, 0xe8, 0xe8, 0x5f, 0xe2, 0xb8, 0x4f, 0xe4, 0x00, 0x07, 0x5a, 0x76, 0x41, 0x00, 0x07,
    0x5f, 0xe0, 0x58, 0x67, 0x00, 0x0a, 0x5f, 0xe0, 0xe1, 0x81, 0xe0, 0x12, 0x40, 0x0f, 0x5f, 0xe0,
    0xe1, 0x81, 0xe0, 0x12, 0x46, 0x45, 0x32, 0x00, 0x0a, 0x5f, 0xe0, 0xe1, 0x37, 0x46, 0x24, 0x00,
    0x0b, 0x5f, 0xe0, 0xe1, 0x39, 0x95, 0xe7, 0x81, 0x00, 0x08, 0x5f, 0xe0, 0xe1, 0x73, 0xe6, 0x10,
    0x0c, 0x5f, 0xe0, 0xe1, 0x73, 0xe6, 0x1f, 0xe0, 0x12, 0x40, 0x0c, 0x52, 0x94, 0x7b, 0xe2, 0x45,
    0x32, 0x00, 0x0b, 0x52, 0x94, 0x7b, 0xe0, 0x12, 0x40, 0x10, 0x52, 0x94, 0x7b, 0xe0, 0x12, 0x46,
    0x45, 0x32, 0x00, 0x03, 0x53, 0x20, 0x05, 0xf5, 0xb9, 0x40, 0x05, 0xe9, 0x21, 0xe5, 0x00, 0x05,
    0xe9, 0x23, 0xe5, 0x00, 0x0a, 0xe9, 0x23, 0xe5, 0x81, 0xca, 0x10, 0x06, 0xe9, 0x23, 0xe5, 0x20,
    0x09, 0x86, 0x2a, 0xb6, 0xa1, 0x00, 0x0b, 0xe0, 0x62, 0x6a, 0x1f, 0xe0, 0x12, 0x40, 0x04, 0xe0,
    0x12, 0x40, 0x06, 0xe0, 0x17, 0xa1, 0x00, 0x08, 0xe0, 0x5a, 0x76, 0x41, 0x00, 0x0a, 0xe0, 0x5a,
    0x76, 0x45, 0x32, 0x00, 0x04, 0x2f, 0xe3, 0x40, 0x04, 0x23, 0xe5, 0x00, 0x0e, 0x3f, 0xe7, 0x91,
    0x7f, 0xe6, 0x6f, 0xe7, 0x58, 0x54, 0xe4, 0x00, 0x07, 0x3f, 0xe2, 0xb9, 0x1c, 0x00, 0x02, 0x31,
    0x04, 0x31, 0x90, 0x07, 0x31, 0x92, 0xe3, 0x40, 0x02, 0x3d, 0x09, 0x3f, 0xe0, 0x14, 0xd5, 0x2a,
    0x00, 0x05, 0x32, 0xe3, 0x40, 0x05, 0x32, 0x8f, 0xe4, 0x00, 0x04, 0x37, 0xe9, 0x00, 0x05, 0x3b,
    0x8c, 0x00, 0x07, 0xe1, 0x13, 0xe1, 0x81, 0x00, 0x0c, 0xe1, 0x17, 0xe8, 0x37, 0xe0, 0x62, 0xe2,
    0x10, 0x02, 0xe1, 0x80, 0x09, 0xe1, 0x39, 0x95, 0xe7, 0x81, 0x00, 0x03, 0xe1, 0xe1, 0x80, 0x02,
    0xec, 0xb0, 0x09, 0xec, 0xb1, 0x94, 0x53, 0x20, 0x06, 0x71, 0xe1, 0x8f, 0xe4, 0x00, 0x08, 0x71,
    0xec, 0xb5, 0x71, 0x00, 0x0c, 0x71, 0xec, 0xb5, 0x71, 0xe0, 0x12, 0x40, 0x0b, 0x71, 0x93, 0x8b,
    0x45, 0x32, 0x00, 0x08, 0x71, 0x93, 0x8f, 0xe6, 0x10, 0x0b, 0x9f, 0xe2, 0x71, 0x12, 0x9d, 0x34,
    0x00, 0x07, 0x9d, 0x3b, 0x8c, 0x00, 0x08, 0x95, 0xe0, 0x58, 0x67, 0x00, 0x04, 0x95, 0x32, 0x0a,
    0x93, 0xe0, 0x14, 0xd5, 0x2a, 0x00, 0x08, 0x9b, 0xaa, 0x19, 0x40, 0x0a, 0x4d, 0x62, 0xe9, 0x0f,
    0xe4, 0x3b, 0x00, 0x07, 0x4d, 0x62, 0xe9, 0x90, 0x04, 0x4d, 0x10, 0x06, 0x4d, 0x52, 0xe9, 0x00,
    0x07, 0x4d, 0x3b, 0xad, 0x00, 0x08, 0x4d, 0x3b, 0xad, 0x40, 0x07, 0x4d, 0x71, 0x6c, 0x00, 0x08,
    0x4d, 0x73, 0xba, 0xd0, 0x04, 0x45, 0x32, 0x02, 0xbd, 0x0b, 0xb2, 0xc1, 0x79, 0x46, 0x2c, 0x00,
    0x07, 0xbf, 0xe1, 0xc6, 0x41, 0x00, 0x08, 0xbf, 0xe1, 0xa7, 0x6c, 0x10, 0x09, 0xe6, 0x68, 0x5c,
    0x64, 0x10, 0x0b, 0xe6, 0x68, 0x5c, 0x64, 0x53, 0x20, 0x08, 0xe6, 0x17, 0x95, 0x32, 0x00, 0x07,
    0xe5, 0x69, 0x2f, 0xe3, 0x40, 0x06, 0xe5, 0x1f, 0xe3, 0x71, 0x00, 0x04, 0xe5, 0xdf, 0xe4, 0x00,
    0x02, 0xe5, 0x80, 0x06, 0xe5, 0x32, 0xe3, 0x40, 0x05, 0xe5, 0x37, 0xe9, 0x00, 0x06, 0xe5, 0x3b,
    0x8c, 0x00, 0x02, 0xe4, 0x70, 0x0a, 0xee, 0x15, 0x48, 0x52, 0xa1, 0x70, 0x14, 0xee, 0x15, 0x48,
    0x52, 0xa1, 0x7f, 0xef, 0xaf, 0xe0, 0x65, 0x8f, 0xeb, 0xe2, 0x3f, 0xe0
};

static void magic_decode_send_skip(uint16_t offset, uint8_t skip_chars) {
    const uint8_t* data = magic_string_data + offset;
    uint8_t len = data[0];
    data++;

    uint8_t byteIndex = 0;
    bool highNibble = true;
    uint8_t charCount = 0;

    while (charCount < len) {
        uint8_t code;
        char c = '\0';

        if (highNibble) {
            code = (data[byteIndex] >> 4) & 0x0F;
            if (code >= 14) {
                code = data[byteIndex];
                byteIndex++;
                highNibble = true;
                if (code >= 0xE0 && code < 0xE0 + sizeof(magic_char_extended)) {
                    c = magic_char_extended[code - 0xE0];
                    if (skip_chars > 0) {
                        skip_chars--;
                    } else {
                        send_char(c);
                    }
                    charCount++;
                }
            } else {
                highNibble = false;
                if (code < sizeof(magic_char_4bit)) {
                    c = magic_char_4bit[code];
                    if (skip_chars > 0) {
                        skip_chars--;
                    } else {
                        send_char(c);
                    }
                    charCount++;
                }
            }
        } else {
            code = data[byteIndex] & 0x0F;
            byteIndex++;
            highNibble = true;
            if (code == 0x0F) {
                continue;
            }
            if (code < sizeof(magic_char_4bit)) {
                c = magic_char_4bit[code];
                if (skip_chars > 0) {
                    skip_chars--;
                } else {
                    send_char(c);
                }
                charCount++;
            }
        }
    }
}

void magic_decode_send(uint16_t offset) {
    magic_decode_send_skip(offset, 0);
}

static void magic_decode_send_cap(uint16_t offset, char suffix) {
    if (magic_capitalize_next) {
        add_oneshot_mods(MOD_BIT(KC_LSFT));
    }
    magic_decode_send(offset);
    if (suffix != '\0') {
        set_suffix_state(suffix);
    }
    magic_capitalize_next = false;
}

typedef struct {
    uint16_t current_offset;
    uint16_t next_offset;
    uint8_t common_prefix_length;
    uint8_t next_last_char;
} magic_cycle_entry_t;

static const magic_cycle_entry_t magic_cycle_entries[] = {
    { MAGIC_STRING_A_P_P_R_O_V_A_L, MAGIC_STRING_A_P_P_R_O_V_E, 6, 'e' },
    { MAGIC_STRING_A_P_P_R_O_V_E, MAGIC_STRING_A_P_P_R_O_V_A_L, 6, 'l' },
    { MAGIC_STRING_B_E_C_A_M_E, MAGIC_STRING_B_E_C_O_M_E, 3, 'e' },
    { MAGIC_STRING_B_E_C_O_M_E, MAGIC_STRING_B_E_C_A_M_E, 3, 'e' },
    { MAGIC_STRING_D_I_S_A_B_L_E, MAGIC_STRING_E_N_A_B_L_E, 0, ('e' | SUFFIX_SPECIAL_ENDING) },
    { MAGIC_STRING_E_N_A_B_L_E, MAGIC_STRING_D_I_S_A_B_L_E, 0, ('e' | SUFFIX_SPECIAL_ENDING) },
    { MAGIC_STRING_E_X_C_E_P_T, MAGIC_STRING_E_X_C_E_P_T_I_O_N, 6, 'n' },
    { MAGIC_STRING_E_X_C_E_P_T_I_O_N, MAGIC_STRING_E_X_C_E_P_T, 6, 't' },
    { MAGIC_STRING_E_X_P_L_A_I_N, MAGIC_STRING_E_X_P_L_A_N_A_T_I_O_N, 5, 'n' },
    { MAGIC_STRING_E_X_P_L_A_N_A_T_I_O_N, MAGIC_STRING_E_X_P_L_A_I_N, 5, 'n' },
    { MAGIC_STRING_G_E_N_E_R_A_T_E, MAGIC_STRING_G_E_N_E_R_A_T_I_O_N, 7, 'n' },
    { MAGIC_STRING_G_E_N_E_R_A_T_I_O_N, MAGIC_STRING_G_E_N_E_R_A_T_E, 7, 'e' },
    { MAGIC_STRING_I_M_P_L_E_M_E_N_T, MAGIC_STRING_I_M_P_L_E_M_E_N_T_A_T_I_O_N, 9, 'n' },
    { MAGIC_STRING_I_M_P_L_E_M_E_N_T_A_T_I_O_N, MAGIC_STRING_I_M_P_L_E_M_E_N_T, 9, 't' },
    { MAGIC_STRING_I_M_P_O_S_S_I_B_L_E, MAGIC_STRING_P_O_S_S_I_B_L_E, 0, ('e' | SUFFIX_SPECIAL_ENDING) },
    { MAGIC_STRING_I_M_P_R_O_V_E, MAGIC_STRING_I_M_P_R_O_V_E_M_E_N_T, 7, 't' },
    { MAGIC_STRING_I_M_P_R_O_V_E_M_E_N_T, MAGIC_STRING_I_M_P_R_O_V_E, 7, 'e' },
    { MAGIC_STRING_I_N_S_T_R_U_M_E_N_T, MAGIC_STRING_I_N_S_T_R_U_M_E_N_T_A_T_I_O_N, 10, 'n' },
    { MAGIC_STRING_I_N_S_T_R_U_M_E_N_T_A_T_I_O_N, MAGIC_STRING_I_N_S_T_R_U_M_E_N_T, 10, 't' },
    { MAGIC_STRING_K_N_E_W, MAGIC_STRING_K_N_O_W_N, 2, 'n' },
    { MAGIC_STRING_K_N_O_W, MAGIC_STRING_K_N_O_W_L_E_D_G_E, 4, 'e' },
    { MAGIC_STRING_K_N_O_W_L_E_D_G_E, MAGIC_STRING_K_N_O_W, 4, 'w' },
    { MAGIC_STRING_K_N_O_W_N, MAGIC_STRING_K_N_E_W, 2, 'w' },
    { MAGIC_STRING_M_I_G_R_A_T_E, MAGIC_STRING_M_I_G_R_A_T_I_O_N, 6, 'n' },
    { MAGIC_STRING_M_I_G_R_A_T_I_O_N, MAGIC_STRING_M_I_G_R_A_T_E, 6, 'e' },
    { MAGIC_STRING_P_O_S_S_I_B_L_E, MAGIC_STRING_I_M_P_O_S_S_I_B_L_E, 0, ('e' | SUFFIX_SPECIAL_ENDING) },
    { MAGIC_STRING_R_E_Q_U_I_R_E, MAGIC_STRING_R_E_Q_U_I_R_E_M_E_N_T, 7, 't' },
    { MAGIC_STRING_R_E_Q_U_I_R_E_M_E_N_T, MAGIC_STRING_R_E_Q_U_I_R_E, 7, 'e' },
    { MAGIC_STRING_R_E_S_O_L_U_T_I_O_N, MAGIC_STRING_R_E_S_O_L_V_E, 5, 'e' },
    { MAGIC_STRING_R_E_S_O_L_V_E, MAGIC_STRING_R_E_S_O_L_U_T_I_O_N, 5, 'n' },
    { MAGIC_STRING_T_H_A_N_K_Y_O_U, MAGIC_STRING_T_H_A_N_K_S, 5, 's' },
    { MAGIC_STRING_T_H_A_N_K_S, MAGIC_STRING_T_H_A_N_K_Y_O_U, 5, 'u' },
    { MAGIC_STRING_V_A_L_I_D_A_T_E, MAGIC_STRING_V_A_L_I_D_A_T_I_O_N, 7, 'n' },
    { MAGIC_STRING_V_A_L_I_D_A_T_I_O_N, MAGIC_STRING_V_A_L_I_D_A_T_E, 7, 'e' }
};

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

// Two-variable tracking for real logical keys.
// prev_keycode = the prior resolved key press (what adaptives and magics check against).
// last_keycode = the most recent resolved key press (shifts to prev_keycode on the next keypress).
// Key presses first remember the real trigger keycode. If an adaptive fires,
// last_keycode is then overwritten with the emitted logical output so the next
// adaptive sees what was typed, not the physical substitute key.
// Combo components like KC_C from P=KC_C+KC_X are never recorded — only KC_P is.
static uint16_t prev_keycode = KC_NO;
static uint16_t last_keycode = KC_NO;
static bool prev_keycode_is_adaptive = false;
static bool last_keycode_is_adaptive = false;
static uint16_t last_magic_trigger = KC_NO;
static uint16_t last_magic_repeat_keycode = KC_NO;
static uint16_t magic_repeat_keycode = KC_NO;

static inline uint16_t unshift_letter_keycode(uint16_t keycode) {
    if (keycode >= S(KC_A) && keycode <= S(KC_Z)) {
        return keycode - S(KC_A) + KC_A;
    }
    return keycode;
}

static inline uint16_t maybe_shift_letter_keycode(uint16_t keycode) {
    if (keycode >= KC_A && keycode <= KC_Z && ((get_mods() | get_oneshot_mods()) & MOD_MASK_SHIFT)) {
        return S(keycode);
    }
    return keycode;
}

static uint16_t magic_prepare_last_keycode(uint16_t keycode) {
    uint16_t unshifted = unshift_letter_keycode(keycode);
    magic_capitalize_next = unshifted != keycode;
    return unshifted;
}

static bool repeat_last_magic_key(uint16_t trigger) {
    if (last_magic_trigger != trigger || last_magic_repeat_keycode == KC_NO) {
        return false;
    }
    tap_code16(last_magic_repeat_keycode);
    set_last_keycode(last_magic_repeat_keycode);
    return true;
}

static bool repeat_magic_key(uint16_t keycode) {
    switch (keycode) {
case MAGIC_A: return repeat_last_magic_key(MAGIC_A);
case MAGIC_B: return repeat_last_magic_key(MAGIC_B);
case MAGIC_C: return repeat_last_magic_key(MAGIC_C);
case MAGIC_D: return repeat_last_magic_key(MAGIC_D);
case MAGIC_E: return repeat_last_magic_key(MAGIC_E);
case MAGIC_F: return repeat_last_magic_key(MAGIC_F);
case MAGIC_G: return repeat_last_magic_key(MAGIC_G);
case MAGIC_H: return repeat_last_magic_key(MAGIC_H);
case MAGIC_I: return repeat_last_magic_key(MAGIC_I);
case MAGIC_J: return repeat_last_magic_key(MAGIC_J);
case MAGIC_K: return repeat_last_magic_key(MAGIC_K);
    default:
        return false;
    }
}

static void remember_real_keycode(uint16_t keycode) {
    keycode = maybe_shift_letter_keycode(keycode);
    prev_keycode = last_keycode;
    prev_keycode_is_adaptive = last_keycode_is_adaptive;
    last_keycode = keycode;
    last_keycode_is_adaptive = false;
    last_magic_trigger = KC_NO;
    last_magic_repeat_keycode = KC_NO;
}

// Multi-key substitutions (such as the eh combo) do not have one logical
// keycode that can safely be used as adaptive context for the next key.
static void clear_last_keycode(void) {
    last_keycode = KC_NO;
    prev_keycode_is_adaptive = false;
    last_keycode_is_adaptive = false;
    last_magic_trigger = KC_NO;
    last_magic_repeat_keycode = KC_NO;
    set_last_keycode(KC_NO);
}

bool tap(uint16_t keycode) {
    tap_code16(keycode);
    last_keycode_is_adaptive = false;
    set_last_keycode(keycode);
    return false;
}

bool tap_adaptive(uint16_t pressed_keycode, uint16_t output_keycode) {
    last_keycode = output_keycode;
    last_keycode_is_adaptive = true;
    tap_code16(output_keycode);
    set_last_keycode(output_keycode);
    return false;
}

static inline void magic_replace_decode_send_cap(uint16_t offset, char suffix) {
    if (magic_context_key_emitted) {
        tap_code16(KC_BSPC);
    }
    magic_decode_send_cap(offset, suffix);
}

static void magic_tap_repeatable(uint16_t keycode) {
    tap_code16(keycode);
    magic_remembered_keycode = keycode;
    magic_repeat_keycode = keycode;
}

static inline void magic_replace_tap_repeatable(uint16_t keycode) {
    if (magic_context_key_emitted) {
        tap_code16(KC_BSPC);
    }
    magic_tap_repeatable(keycode);
}

static bool process_magic_suffix(uint16_t keycode) {
    switch (keycode) {
    case MAGIC_A:
        tap_code16(KC_BSPC);
        if (last_magic_char == 'y' && suffix_special_ending) {
            tap_code16(KC_BSPC); tap_code16(KC_I); tap_code16(KC_E);
        } else if (last_magic_char != 'e') { tap_code16(KC_E); }
        tap_code16(KC_D); tap_code16(KC_SPC);
        set_magic_ending('d'); clear_suffix_cycle_state();
        return true;
    case MAGIC_B:
        tap_code16(KC_BSPC); tap_code16(KC_QUES); tap_code16(KC_SPC);
        set_magic_ending('?');
        clear_suffix_cycle_state();
        return true;
    case MAGIC_D:
        tap_code16(KC_BSPC); tap_code16(KC_N); tap_code16(KC_QUOTE); tap_code16(KC_T); tap_code16(KC_SPC);
        set_magic_ending('t');
        clear_suffix_cycle_state();
        return true;
    case MAGIC_E:
        tap_code16(KC_BSPC);
        if (last_magic_char == 'y' && suffix_special_ending) {
            tap_code16(KC_BSPC); tap_code16(KC_I); tap_code16(KC_E);
        } else if (last_magic_char == 's' || last_magic_char == 'x' || (last_magic_char == 'h' && suffix_special_ending)) {
            tap_code16(KC_E);
        }
        tap_code16(KC_S); tap_code16(KC_SPC);
        set_magic_ending('s'); clear_suffix_cycle_state();
        return true;
    case MAGIC_G:
        tap_code16(KC_BSPC); tap_code16(KC_COMMA); tap_code16(KC_SPC);
        set_magic_ending(',');
        clear_suffix_cycle_state();
        return true;
    case MAGIC_H:
        return process_magic_cycle_next();
    case MAGIC_I:
        tap_code16(KC_T); tap_code16(KC_H); tap_code16(KC_E);; tap_code16(KC_SPC);
        clear_suffix_state();
        return true;
    case MAGIC_J:
        tap_code16(KC_BSPC); return true;
    case MAGIC_K:
        tap_code16(KC_BSPC);
        if (last_magic_char == 'e' && suffix_special_ending) { tap_code16(KC_BSPC); }
        else { tap_code16(KC_L); }
        tap_code16(KC_Y); tap_code16(KC_SPC);
        set_magic_ending('y' | SUFFIX_SPECIAL_ENDING); clear_suffix_cycle_state();
        return true;
    default:
        return false;
    }
}

static bool is_magic_keycode(uint16_t keycode) {
    switch (keycode) {
        case MAGIC_A:
        case MAGIC_B:
        case MAGIC_C:
        case MAGIC_D:
        case MAGIC_E:
        case MAGIC_F:
        case MAGIC_G:
        case MAGIC_H:
        case MAGIC_I:
        case MAGIC_J:
        case MAGIC_K:
            return true;
    default:
        return false;
    }
}

static bool process_magic_key_with_context(uint16_t keycode, uint16_t context_keycode,
                                           bool allow_repeat, bool context_emitted) {
    magic_context_key_emitted = context_emitted;
    switch (keycode) {
        case MAGIC_A: {
            if (allow_repeat && repeat_last_magic_key(MAGIC_A)) {
                return false;
            }
            magic_remembered_keycode = MAGIC_A;
            magic_repeat_keycode = KC_NO;
            uint16_t magic_context_prepared = magic_prepare_last_keycode(context_keycode);
            switch (magic_context_prepared) {
                case KC_B: magic_replace_decode_send_cap_cycle(MAGIC_STRING_D_I_S_A_B_L_E, ('e' | SUFFIX_SPECIAL_ENDING), MAGIC_STRING_D_I_S_A_B_L_E); /* emits "disable " */ break;
                case KC_C: magic_replace_decode_send_cap_cycle(MAGIC_STRING_APOSTROPHE_L_L, '\0', MAGIC_CYCLE_NONE); /* emits "'ll " */ break;
                case KC_D: magic_tap_repeatable(KC_F); break;
                case KC_F: magic_replace_decode_send_cap_cycle(MAGIC_STRING_C_O_N_F_U_S_I_N_G, 'g', MAGIC_CYCLE_NONE); /* emits "confusing " */ break;
                case KC_G: magic_tap_repeatable(KC_F); break;
                case KC_I: magic_replace_decode_send_cap_cycle(MAGIC_STRING_I_APOSTROPHE_L_L, 'l', MAGIC_CYCLE_NONE); /* emits "I'll " */ break;
                case KC_K: magic_tap_repeatable(KC_Y); break;
                case KC_L: magic_tap_repeatable(KC_R); break;
                case KC_M: magic_tap_repeatable(KC_R); break;
                case KC_N: magic_tap_repeatable(KC_R); break;
                case KC_P: magic_tap_repeatable(KC_F); break;
                case KC_R: magic_decode_send_suffix_cycle(MAGIC_STRING_E_Q_U_I_R_E, 'e', MAGIC_STRING_R_E_Q_U_I_R_E); /* emits "equire " -> "require " */ break;
                case KC_S: magic_tap_repeatable(KC_R); break;
                case KC_T: magic_tap_repeatable(KC_Z); break;
                case KC_V: magic_decode_send_suffix_cycle(MAGIC_STRING_A_L_I_D_A_T_E, 'e', MAGIC_STRING_V_A_L_I_D_A_T_E); /* emits "alidate " -> "validate " */ break;
                case KC_W: magic_replace_decode_send_cap_cycle(MAGIC_STRING_A_L_W_A_Y_S, 's', MAGIC_CYCLE_NONE); /* emits "always " */ break;
                case KC_X: magic_tap_repeatable(KC_R); break;
            default:
                            if (context_keycode != KC_NO && !is_magic_keycode(context_keycode)) {
                                tap_code16(context_keycode);
                                magic_remembered_keycode = context_keycode;
                                magic_repeat_keycode = context_keycode;
                                break;
                            }
                            break;
            }
            break;
        }
        case MAGIC_B: {
            if (allow_repeat && repeat_last_magic_key(MAGIC_B)) {
                return false;
            }
            magic_remembered_keycode = MAGIC_B;
            magic_repeat_keycode = KC_NO;
            uint16_t magic_context_prepared = magic_prepare_last_keycode(context_keycode);
            switch (magic_context_prepared) {
                case KC_B: magic_tap_repeatable(KC_H); break;
                case KC_C: magic_replace_decode_send_cap_cycle(MAGIC_STRING_APOSTROPHE_V_E, '\0', MAGIC_CYCLE_NONE); /* emits "'ve " */ break;
                case KC_D: magic_tap_repeatable(KC_H); break;
                case KC_F: magic_tap_repeatable(KC_H); break;
                case KC_G: magic_tap_repeatable(KC_T); break;
                case KC_I: magic_replace_decode_send_cap_cycle(MAGIC_STRING_I_APOSTROPHE_V_E, 'e', MAGIC_CYCLE_NONE); /* emits "I've " */ break;
                case KC_K: magic_tap_repeatable(KC_H); break;
                case KC_L: magic_tap_repeatable(KC_H); break;
                case KC_M: magic_tap_repeatable(KC_H); break;
                case KC_N: magic_tap_repeatable(KC_H); break;
                case KC_P: magic_decode_send_suffix_cycle(MAGIC_STRING_E_O_P_L_E, ('e' | SUFFIX_SPECIAL_ENDING), MAGIC_CYCLE_NONE); /* emits "eople " -> "people " */ break;
                case KC_R: magic_replace_decode_send_cap_cycle(MAGIC_STRING_A_D_D_R_E_S_S, 's', MAGIC_CYCLE_NONE); /* emits "address " */ break;
                case KC_S: magic_decode_send_suffix_cycle(MAGIC_STRING_C_R_E_E_N_S_H_O_T, 't', MAGIC_CYCLE_NONE); /* emits "creenshot " -> "screenshot " */ break;
                case KC_T: magic_decode_send_suffix_cycle(MAGIC_STRING_H_O_U_G_H, 'h', MAGIC_CYCLE_NONE); /* emits "hough " -> "though " */ break;
                case KC_V: magic_replace_decode_send_cap_cycle(MAGIC_STRING_E_V_E_R_Y_T_H_I_N_G, 'g', MAGIC_CYCLE_NONE); /* emits "everything " */ break;
                case KC_W: magic_decode_send_suffix_cycle(MAGIC_STRING_A_S_N_APOSTROPHE_T, 't', MAGIC_CYCLE_NONE); /* emits "asn't " -> "wasn't " */ break;
                case KC_X: magic_tap_repeatable(KC_H); break;
            default:
                            break;
            }
            break;
        }
        case MAGIC_C: {
            if (allow_repeat && repeat_last_magic_key(MAGIC_C)) {
                return false;
            }
            magic_remembered_keycode = MAGIC_C;
            magic_repeat_keycode = KC_NO;
            uint16_t magic_context_prepared = magic_prepare_last_keycode(context_keycode);
            switch (magic_context_prepared) {
                case KC_A: magic_tap_repeatable(KC_A); break;
                case KC_E: magic_tap_repeatable(KC_H); break;
                case KC_H: magic_tap_repeatable(KC_Y); break;
                case KC_O: magic_tap_repeatable(KC_H); break;
                case KC_SPC: magic_replace_decode_send_cap(MAGIC_STRING_DOT, '\0'); /* emits ". " */ add_oneshot_mods(MOD_BIT(KC_LSFT)); clear_suffix_state(); magic_remembered_keycode = KC_SPC; break;
                case KC_U: magic_tap_repeatable(KC_H); break;
            default:
                            break;
            }
            break;
        }
        case MAGIC_D: {
            if (allow_repeat && repeat_last_magic_key(MAGIC_D)) {
                return false;
            }
            magic_remembered_keycode = MAGIC_D;
            magic_repeat_keycode = KC_NO;
            uint16_t magic_context_prepared = magic_prepare_last_keycode(context_keycode);
            switch (magic_context_prepared) {
                case KC_B: magic_replace_decode_send_cap_cycle(MAGIC_STRING_P_O_S_S_I_B_L_E, ('e' | SUFFIX_SPECIAL_ENDING), MAGIC_STRING_P_O_S_S_I_B_L_E); /* emits "possible " */ break;
                case KC_C: magic_replace_decode_send_cap_cycle(MAGIC_STRING_N_APOSTROPHE_T, '\0', MAGIC_CYCLE_NONE); /* emits "n't " */ break;
                case KC_D: magic_decode_send_suffix_cycle(MAGIC_STRING_O_N_APOSTROPHE_T, 't', MAGIC_CYCLE_NONE); /* emits "on't " -> "don't " */ break;
                case KC_F: magic_replace_decode_send_cap_cycle(MAGIC_STRING_C_O_U_L_D, 'd', MAGIC_CYCLE_NONE); /* emits "could " */ break;
                case KC_G: magic_replace_decode_send_cap_cycle(MAGIC_STRING_S_U_G_G_E_S_T, 't', MAGIC_CYCLE_NONE); /* emits "suggest " */ break;
                case KC_K: magic_replace_decode_send_cap_cycle(MAGIC_STRING_T_H_I_N_K, 'k', MAGIC_CYCLE_NONE); /* emits "think " */ break;
                case KC_L: magic_decode_send_suffix_cycle(MAGIC_STRING_A_N_G_U_A_G_E, 'e', MAGIC_CYCLE_NONE); /* emits "anguage " -> "language " */ break;
                case KC_M: magic_replace_decode_send_cap_cycle(MAGIC_STRING_I_M_P_L_E_M_E_N_T, 't', MAGIC_STRING_I_M_P_L_E_M_E_N_T); /* emits "implement " */ break;
                case KC_N: magic_replace_decode_send_cap_cycle(MAGIC_STRING_O_N_L_Y, ('y' | SUFFIX_SPECIAL_ENDING), MAGIC_CYCLE_NONE); /* emits "only " */ break;
                case KC_P: magic_replace_decode_send_cap_cycle(MAGIC_STRING_A_P_P_L_Y, ('y' | SUFFIX_SPECIAL_ENDING), MAGIC_CYCLE_NONE); /* emits "apply " */ break;
                case KC_R: magic_replace_decode_send_cap_cycle(MAGIC_STRING_M_E_R_G_E, 'e', MAGIC_CYCLE_NONE); /* emits "merge " */ break;
                case KC_S: magic_decode_send_suffix_cycle(MAGIC_STRING_H_O_U_L_D, 'd', MAGIC_CYCLE_NONE); /* emits "hould " -> "should " */ break;
                case KC_T: magic_replace_decode_send_cap_cycle(MAGIC_STRING_J_U_S_T, 't', MAGIC_CYCLE_NONE); /* emits "just " */ break;
                case KC_V: magic_replace_decode_send_cap_cycle(MAGIC_STRING_I_M_P_R_O_V_E, 'e', MAGIC_STRING_I_M_P_R_O_V_E); /* emits "improve " */ break;
                case KC_W: magic_decode_send_suffix_cycle(MAGIC_STRING_O_U_L_D, 'd', MAGIC_CYCLE_NONE); /* emits "ould " -> "would " */ break;
                case KC_X: magic_replace_decode_send_cap_cycle(MAGIC_STRING_E_X_C_E_P_T, 't', MAGIC_STRING_E_X_C_E_P_T); /* emits "except " */ break;
            default:
                            break;
            }
            break;
        }
        case MAGIC_E: {
            if (allow_repeat && repeat_last_magic_key(MAGIC_E)) {
                return false;
            }
            magic_remembered_keycode = MAGIC_E;
            magic_repeat_keycode = KC_NO;
            uint16_t magic_context_prepared = magic_prepare_last_keycode(context_keycode);
            switch (magic_context_prepared) {
                case KC_A: magic_tap_repeatable(KC_E); break;
                case KC_B: magic_replace_decode_send_cap_cycle(MAGIC_STRING_O_B_S_E_R_V_A_B_I_L_I_T_Y, ('y' | SUFFIX_SPECIAL_ENDING), MAGIC_CYCLE_NONE); /* emits "observability " */ break;
                case KC_C: magic_replace_decode_send_cap_cycle(MAGIC_STRING_APOSTROPHE_S, '\0', MAGIC_CYCLE_NONE); /* emits "'s " */ break;
                case KC_D: magic_decode_send_suffix_cycle(MAGIC_STRING_O_E_S, 's', MAGIC_CYCLE_NONE); /* emits "oes " -> "does " */ break;
                case KC_E: magic_tap_repeatable(KC_U); break;
                case KC_F: magic_replace_decode_send_cap_cycle(MAGIC_STRING_B_E_F_O_R_E, 'e', MAGIC_CYCLE_NONE); /* emits "before " */ break;
                case KC_G: magic_replace_decode_send_cap_cycle(MAGIC_STRING_C_H_A_N_G_E, 'e', MAGIC_CYCLE_NONE); /* emits "change " */ break;
                case KC_K: magic_replace_decode_send_cap_cycle(MAGIC_STRING_Q_U_E_S_T_I_O_N, 'n', MAGIC_CYCLE_NONE); /* emits "question " */ break;
                case KC_L: magic_replace_decode_send_cap_cycle(MAGIC_STRING_A_L_R_E_A_D_Y, ('y' | SUFFIX_SPECIAL_ENDING), MAGIC_CYCLE_NONE); /* emits "already " */ break;
                case KC_M: magic_decode_send_suffix_cycle(MAGIC_STRING_I_G_R_A_T_E, 'e', MAGIC_STRING_M_I_G_R_A_T_E); /* emits "igrate " -> "migrate " */ break;
                case KC_N: magic_replace_decode_send_cap_cycle(MAGIC_STRING_A_N_Y_T_H_I_N_G, 'g', MAGIC_CYCLE_NONE); /* emits "anything " */ break;
                case KC_P: magic_replace_decode_send_cap_cycle(MAGIC_STRING_U_P_G_R_A_D_E, 'e', MAGIC_CYCLE_NONE); /* emits "upgrade " */ break;
                case KC_R: magic_decode_send_suffix_cycle(MAGIC_STRING_E_P_L_Y, ('y' | SUFFIX_SPECIAL_ENDING), MAGIC_CYCLE_NONE); /* emits "eply " -> "reply " */ break;
                case KC_T: magic_decode_send_suffix_cycle(MAGIC_STRING_H_R_O_U_G_H, 'h', MAGIC_CYCLE_NONE); /* emits "hrough " -> "through " */ break;
                case KC_V: magic_decode_send_suffix_cycle(MAGIC_STRING_E_R_S_I_O_N, 'n', MAGIC_CYCLE_NONE); /* emits "ersion " -> "version " */ break;
                case KC_W: magic_decode_send_suffix_cycle(MAGIC_STRING_O_R_K, 'k', MAGIC_CYCLE_NONE); /* emits "ork " -> "work " */ break;
                case KC_X: magic_replace_decode_send_cap_cycle(MAGIC_STRING_E_X_P_L_A_I_N, 'n', MAGIC_STRING_E_X_P_L_A_I_N); /* emits "explain " */ break;
            default:
                            break;
            }
            break;
        }
        case MAGIC_F: {
            if (allow_repeat && repeat_last_magic_key(MAGIC_F)) {
                return false;
            }
            magic_remembered_keycode = MAGIC_F;
            magic_repeat_keycode = KC_NO;
            uint16_t magic_context_prepared = magic_prepare_last_keycode(context_keycode);
            switch (magic_context_prepared) {
                case KC_C: magic_replace_decode_send_cap_cycle(MAGIC_STRING_APOSTROPHE_D, '\0', MAGIC_CYCLE_NONE); /* emits "'d " */ break;
                case KC_D: magic_decode_send_suffix_cycle(MAGIC_STRING_I_F_F_I_C_U_L_T_Y, ('y' | SUFFIX_SPECIAL_ENDING), MAGIC_CYCLE_NONE); /* emits "ifficulty " -> "difficulty " */ break;
                case KC_F: magic_replace_decode_send_cap_cycle(MAGIC_STRING_P_E_R_F_O_R_M_A_N_C_E, 'e', MAGIC_CYCLE_NONE); /* emits "performance " */ break;
                case KC_G: magic_decode_send_suffix_cycle(MAGIC_STRING_E_N_E_R_A_T_E, 'e', MAGIC_STRING_G_E_N_E_R_A_T_E); /* emits "enerate " -> "generate " */ break;
                case KC_I: magic_replace_decode_send_cap_cycle(MAGIC_STRING_I_APOSTROPHE_D, 'd', MAGIC_CYCLE_NONE); /* emits "I'd " */ break;
                case KC_K: magic_replace_decode_send_cap_cycle(MAGIC_STRING_T_H_A_N_K_S, 's', MAGIC_STRING_T_H_A_N_K_S); /* emits "thanks " */ break;
                case KC_L: magic_tap_repeatable(KC_B); break;
                case KC_M: magic_tap_repeatable(KC_V); break;
                case KC_N: magic_tap_repeatable(KC_P); break;
                case KC_P: magic_replace_decode_send_cap_cycle(MAGIC_STRING_E_X_A_M_P_L_E, ('e' | SUFFIX_SPECIAL_ENDING), MAGIC_CYCLE_NONE); /* emits "example " */ break;
                case KC_R: magic_replace_decode_send_cap_cycle(MAGIC_STRING_I_M_P_O_R_T_A_N_T, 't', MAGIC_CYCLE_NONE); /* emits "important " */ break;
                case KC_S: magic_decode_send_suffix_cycle(MAGIC_STRING_I_M_I_L_A_R, 'r', MAGIC_CYCLE_NONE); /* emits "imilar " -> "similar " */ break;
                case KC_T: magic_decode_send_suffix_cycle(MAGIC_STRING_H_R_E_A_D, 'd', MAGIC_CYCLE_NONE); /* emits "hread " -> "thread " */ break;
                case KC_W: magic_replace_decode_send_cap_cycle(MAGIC_STRING_F_O_L_L_O_W_I_N_G, 'g', MAGIC_CYCLE_NONE); /* emits "following " */ break;
                case KC_X: magic_replace_decode_send_cap_cycle(MAGIC_STRING_E_X_C_L_U_D_E, 'e', MAGIC_CYCLE_NONE); /* emits "exclude " */ break;
            default:
                            break;
            }
            break;
        }
        case MAGIC_G: {
            if (allow_repeat && repeat_last_magic_key(MAGIC_G)) {
                return false;
            }
            magic_remembered_keycode = MAGIC_G;
            magic_repeat_keycode = KC_NO;
            uint16_t magic_context_prepared = magic_prepare_last_keycode(context_keycode);
            switch (magic_context_prepared) {
        
            default:
                            break;
            }
            break;
        }
        case MAGIC_H: {
            if (allow_repeat && repeat_last_magic_key(MAGIC_H)) {
                return false;
            }
            magic_remembered_keycode = MAGIC_H;
            magic_repeat_keycode = KC_NO;
            uint16_t magic_context_prepared = magic_prepare_last_keycode(context_keycode);
            switch (magic_context_prepared) {
                case KC_B: magic_decode_send_suffix_cycle(MAGIC_STRING_E_C_O_M_E, 'e', MAGIC_STRING_B_E_C_O_M_E); /* emits "ecome " -> "become " */ break;
                case KC_C: magic_tap_repeatable(KC_N); break;
                case KC_COMMA: magic_decode_send_cap_cycle(MAGIC_STRING_A_N_D, '\0', MAGIC_CYCLE_NONE); /* emits " and " */ break;
                case KC_D: magic_decode_send_suffix_cycle(MAGIC_STRING_I_D_N_APOSTROPHE_T, 't', MAGIC_CYCLE_NONE); /* emits "idn't " -> "didn't " */ break;
                case KC_ENT: magic_decode_send_cap_cycle(MAGIC_STRING_A_N_D_2, 'd', MAGIC_CYCLE_NONE); /* emits "and " */ break;
                case KC_F: magic_decode_send_suffix_cycle(MAGIC_STRING_O_C_U_S_E_D, 'd', MAGIC_CYCLE_NONE); /* emits "ocused " -> "focused " */ break;
                case KC_G: magic_decode_send_suffix_cycle(MAGIC_STRING_O_E_S, 's', MAGIC_CYCLE_NONE); /* emits "oes " -> "goes " */ break;
                case KC_K: magic_replace_decode_send_cap_cycle(MAGIC_STRING_U_P_D_A_T_E, 'e', MAGIC_CYCLE_NONE); /* emits "update " */ break;
                case KC_L: magic_tap_repeatable(KC_N); break;
                case KC_M: magic_replace_decode_send_cap_cycle(MAGIC_STRING_I_N_S_T_R_U_M_E_N_T, 't', MAGIC_STRING_I_N_S_T_R_U_M_E_N_T); /* emits "instrument " */ break;
                case KC_N: magic_replace_decode_send_cap_cycle(MAGIC_STRING_U_N_D_E_R_S_T_A_N_D, 'd', MAGIC_CYCLE_NONE); /* emits "understand " */ break;
                case KC_O: magic_tap_repeatable(KC_H); break;
                case KC_P: magic_tap_repeatable(KC_N); break;
                case KC_R: magic_replace_decode_send_cap_cycle(MAGIC_STRING_A_P_P_R_O_V_E, 'e', MAGIC_STRING_A_P_P_R_O_V_E); /* emits "approve " */ break;
                case KC_S: magic_decode_send_suffix_cycle(MAGIC_STRING_O_M_E_T_H_I_N_G, 'g', MAGIC_CYCLE_NONE); /* emits "omething " -> "something " */ break;
                case KC_SPC: magic_decode_send_cap_cycle(MAGIC_STRING_A_N_D_2, 'd', MAGIC_CYCLE_NONE); /* emits "and " */ break;
                case KC_T: magic_tap_repeatable(KC_N); break;
                case KC_TAB: magic_decode_send_cap_cycle(MAGIC_STRING_A_N_D_2, 'd', MAGIC_CYCLE_NONE); /* emits "and " */ break;
                case KC_V: magic_replace_decode_send_cap_cycle(MAGIC_STRING_M_A_N_A_G_E_M_E_N_T, 't', MAGIC_CYCLE_NONE); /* emits "management " */ break;
                case KC_W: magic_decode_send_suffix_cycle(MAGIC_STRING_H_Y_2, ('y' | SUFFIX_SPECIAL_ENDING), MAGIC_CYCLE_NONE); /* emits "hy " -> "why " */ break;
                case KC_X: magic_replace_decode_send_cap_cycle(MAGIC_STRING_E_X_I_T, 't', MAGIC_CYCLE_NONE); /* emits "exit " */ break;
            default:
                            break;
            }
            break;
        }
        case MAGIC_I: {
            if (allow_repeat && repeat_last_magic_key(MAGIC_I)) {
                return false;
            }
            magic_remembered_keycode = MAGIC_I;
            magic_repeat_keycode = KC_NO;
            uint16_t magic_context_prepared = magic_prepare_last_keycode(context_keycode);
            switch (magic_context_prepared) {
                case KC_B: magic_decode_send_suffix_cycle(MAGIC_STRING_E_C_A_U_S_E, 'e', MAGIC_CYCLE_NONE); /* emits "ecause " -> "because " */ break;
                case KC_C: magic_replace_decode_send_cap_cycle(MAGIC_STRING_APOSTROPHE_R_E, '\0', MAGIC_CYCLE_NONE); /* emits "'re " */ break;
                case KC_COMMA: magic_decode_send_cap_cycle(MAGIC_STRING_B_U_T, '\0', MAGIC_CYCLE_NONE); /* emits " but " */ break;
                case KC_D: magic_decode_send_suffix_cycle(MAGIC_STRING_O_E_S_N_APOSTROPHE_T, 't', MAGIC_CYCLE_NONE); /* emits "oesn't " -> "doesn't " */ break;
                case KC_ENT: magic_decode_send_cap_cycle(MAGIC_STRING_T_H_E, 'e', MAGIC_CYCLE_NONE); /* emits "the " */ break;
                case KC_F: magic_replace_decode_send_cap_cycle(MAGIC_STRING_K_N_E_W, 'w', MAGIC_STRING_K_N_E_W); /* emits "knew " */ break;
                case KC_G: magic_tap_repeatable(KC_M); break;
                case KC_I: magic_replace_decode_send_cap_cycle(MAGIC_STRING_W_E_APOSTROPHE_R_E, 'e', MAGIC_CYCLE_NONE); /* emits "we're " */ break;
                case KC_K: magic_decode_send_suffix_cycle(MAGIC_STRING_N_O_W, 'w', MAGIC_STRING_K_N_O_W); /* emits "now " -> "know " */ break;
                case KC_L: magic_tap_repeatable(KC_M); break;
                case KC_M: magic_decode_send(MAGIC_STRING_E_N_T); /* emits "ent" -> "ment" */ magic_remembered_keycode = KC_T; break;
                case KC_N: magic_replace_decode_send_cap_cycle(MAGIC_STRING_W_O_N_APOSTROPHE_T, 't', MAGIC_CYCLE_NONE); /* emits "won't " */ break;
                case KC_P: magic_decode_send(MAGIC_STRING_P_L); /* emits "pl" -> "ppl" */ magic_remembered_keycode = KC_L; break;
                case KC_R: magic_replace_decode_send_cap_cycle(MAGIC_STRING_I_N_S_T_R_U_C_T_I_O_N, 'n', MAGIC_CYCLE_NONE); /* emits "instruction " */ break;
                case KC_S: magic_decode_send(MAGIC_STRING_I_O_N); /* emits "ion" -> "sion" */ magic_remembered_keycode = KC_N; break;
                case KC_SPC: magic_decode_send_cap_cycle(MAGIC_STRING_T_H_E, 'e', MAGIC_CYCLE_NONE); /* emits "the " */ break;
                case KC_T: magic_decode_send(MAGIC_STRING_I_O_N); /* emits "ion" -> "tion" */ magic_remembered_keycode = KC_N; break;
                case KC_TAB: magic_decode_send_cap_cycle(MAGIC_STRING_T_H_E, 'e', MAGIC_CYCLE_NONE); /* emits "the " */ break;
                case KC_V: magic_replace_decode_send_cap_cycle(MAGIC_STRING_R_E_S_O_L_V_E, 'e', MAGIC_STRING_R_E_S_O_L_V_E); /* emits "resolve " */ break;
                case KC_W: magic_tap_repeatable(KC_S); break;
                case KC_X: magic_tap_repeatable(KC_W); break;
            default:
                            break;
            }
            break;
        }
        case MAGIC_J: {
            if (allow_repeat && repeat_last_magic_key(MAGIC_J)) {
                return false;
            }
            magic_remembered_keycode = MAGIC_J;
            magic_repeat_keycode = KC_NO;
            uint16_t magic_context_prepared = magic_prepare_last_keycode(context_keycode);
            switch (magic_context_prepared) {
                case KC_B: magic_tap_repeatable(KC_D); break;
                case KC_C: magic_tap_repeatable(KC_D); break;
                case KC_ENT: magic_tap_repeatable(KC_BSPC); break;
                case KC_F: magic_tap_repeatable(KC_D); break;
                case KC_G: magic_tap_repeatable(KC_D); break;
                case KC_K: magic_tap_repeatable(KC_X); break;
                case KC_L: magic_tap_repeatable(KC_C); break;
                case KC_M: magic_tap_repeatable(KC_L); break;
                case KC_N: magic_tap_repeatable(KC_X); break;
                case KC_O: magic_tap_repeatable(KC_E); break;
                case KC_P: magic_tap_repeatable(KC_D); break;
                case KC_R: magic_tap_repeatable(KC_X); break;
                case KC_S: magic_tap_repeatable(KC_D); break;
                case KC_SPC: magic_tap_repeatable(KC_BSPC); break;
                case KC_T: magic_decode_send_suffix_cycle(MAGIC_STRING_H_O_U_G_H_T, 't', MAGIC_CYCLE_NONE); /* emits "hought " -> "thought " */ break;
                case KC_TAB: magic_tap_repeatable(KC_BSPC); break;
                case KC_W: magic_tap_repeatable(KC_X); break;
                case KC_X: magic_replace_decode_send_cap_cycle(MAGIC_STRING_E_X_P_L_I_C_I_T, 't', MAGIC_CYCLE_NONE); /* emits "explicit " */ break;
            default:
                            break;
            }
            break;
        }
        case MAGIC_K: {
            if (allow_repeat && repeat_last_magic_key(MAGIC_K)) {
                return false;
            }
            magic_remembered_keycode = MAGIC_K;
            magic_repeat_keycode = KC_NO;
            uint16_t magic_context_prepared = magic_prepare_last_keycode(context_keycode);
            switch (magic_context_prepared) {
        
            default:
                            break;
            }
            break;
        }
    default:
        return true;
    }
    magic_capitalize_next = false;
    last_magic_trigger = keycode;
    last_magic_repeat_keycode = magic_repeat_keycode;
    prev_keycode = last_keycode;
    prev_keycode_is_adaptive = last_keycode_is_adaptive;
    last_keycode = magic_remembered_keycode;
    last_keycode_is_adaptive = false;
    set_last_keycode(magic_remembered_keycode);
    return false;
}

bool process_record_generated(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        // Adaptive keys: runs after combo resolution in process_record_user,
        // so combo components are suppressed and prev_keycode reflects the
        // resolved combo keycode (e.g. KC_P not KC_C).
        if (layer != _LMODS && layer != _RMODS && layer != _LLIT && layer != _RLIT && !prev_keycode_is_adaptive) {
            uint16_t adaptive_prev_keycode = unshift_letter_keycode(prev_keycode);
            switch (keycode) {
                case KC_B:
                    switch (adaptive_prev_keycode) {
                        case KC_L: return tap_adaptive(KC_B, KC_K);
                    }
                    break;
                case KC_D:
                    switch (adaptive_prev_keycode) {
                        case KC_B: return tap_adaptive(KC_D, KC_S);
                        case KC_C: return tap_adaptive(KC_D, KC_C);
                        case KC_F: return tap_adaptive(KC_D, KC_F);
                        case KC_G: return tap_adaptive(KC_D, KC_N);
                        case KC_P: return tap_adaptive(KC_D, KC_L);
                        case KC_S: return tap_adaptive(KC_D, KC_P);
                    }
                    break;
                case KC_E:
                    switch (adaptive_prev_keycode) {
                        case KC_A: return tap_adaptive(KC_E, KC_U);
                    }
                    break;
                case KC_F:
                    switch (adaptive_prev_keycode) {
                        case KC_D: return tap_adaptive(KC_F, KC_D);
                        case KC_G: return tap_adaptive(KC_F, KC_L);
                        case KC_R: return tap_adaptive(KC_F, KC_R);
                    }
                    break;
                case KC_H:
                    switch (adaptive_prev_keycode) {
                        case KC_B: return tap_adaptive(KC_H, KC_B);
                        case KC_D: return tap_adaptive(KC_H, KC_G);
                        case KC_E: return tap_adaptive(KC_H, KC_E);
                        case KC_F: return tap_adaptive(KC_H, KC_S);
                        case KC_K: return tap_adaptive(KC_H, KC_N);
                        case KC_L: return tap_adaptive(KC_H, KC_P);
                        case KC_M: return tap_adaptive(KC_H, KC_M);
                        case KC_N: return tap_adaptive(KC_H, KC_N);
                        case KC_O: return tap_adaptive(KC_H, KC_O);
                        case KC_U: return tap_adaptive(KC_H, KC_A);
                        case KC_X: tap_code16(KC_P); return tap_adaptive(KC_H, KC_L);
                    }
                    break;
                case KC_N:
                    switch (adaptive_prev_keycode) {
                        case KC_C: return tap_adaptive(KC_N, KC_K);
                        case KC_P: return tap_adaptive(KC_N, KC_P);
                        case KC_T: return tap_adaptive(KC_N, KC_T);
                    }
                    break;
                case KC_P:
                    switch (adaptive_prev_keycode) {
                        case KC_N: return tap_adaptive(KC_P, KC_K);
                    }
                    break;
                case KC_R:
                    switch (adaptive_prev_keycode) {
                        case KC_L: return tap_adaptive(KC_R, KC_L);
                        case KC_M: tap_code16(KC_P); return tap_adaptive(KC_R, KC_L);
                        case KC_N: return tap_adaptive(KC_R, KC_G);
                        case KC_S: return tap_adaptive(KC_R, KC_S);
                        case KC_X: return tap_adaptive(KC_R, KC_C);
                    }
                    break;
                case KC_T:
                    switch (adaptive_prev_keycode) {
                        case KC_G: return tap_adaptive(KC_T, KC_G);
                        case KC_M: return tap_adaptive(KC_T, KC_B);
                    }
                    break;
                case KC_U:
                    switch (adaptive_prev_keycode) {
                        case KC_E: return tap_adaptive(KC_U, KC_O);
                    }
                    break;
                case KC_V:
                    switch (adaptive_prev_keycode) {
                        case KC_M: return tap_adaptive(KC_V, KC_T);
                    }
                    break;
                case KC_W:
                    switch (adaptive_prev_keycode) {
                        case KC_X: return tap_adaptive(KC_W, KC_P);
                    }
                    break;
                case KC_X:
                    switch (adaptive_prev_keycode) {
                        case KC_N: return tap_adaptive(KC_X, KC_L);
                        case KC_R: return tap_adaptive(KC_X, KC_F);
                        case KC_W: return tap_adaptive(KC_X, KC_N);
                    }
                    break;
                case KC_Y:
                    switch (adaptive_prev_keycode) {
                        case KC_K: return tap_adaptive(KC_Y, KC_T);
                        case KC_X: tap_code16(KC_C); return tap_adaptive(KC_Y, KC_L);
                    }
                    break;
            }
        }
    }
    if (record->tap.count) {
        if (record->event.pressed) {
            switch (keycode) {
            
            default:
                break;
            }
        }
    } else {
        if (record->event.pressed) {
            if (!process_magic_key_with_context(keycode, last_keycode, true, true)) {
                return false;
            }
            switch (keycode) {
            
                default:
                    break;
            }
        }
    }
    return true;
}

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
    
    default:
        // Do not select the hold action when another key is pressed.
        return false;
    }
}

bool remember_last_key_user(uint16_t keycode, keyrecord_t* record,
                            uint8_t* remembered_mods) {
    switch (keycode) {
        case MAGIC_A:
        case MAGIC_B:
        case MAGIC_C:
        case MAGIC_D:
        case MAGIC_E:
        case MAGIC_F:
        case MAGIC_G:
        case MAGIC_H:
        case MAGIC_I:
        case MAGIC_J:
        case MAGIC_K:
            return false;
    }

    remember_real_keycode(keycode);
    return true;  // Other keys can be repeated.
}
