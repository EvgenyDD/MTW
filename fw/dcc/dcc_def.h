#define DCC_POLAR_P 0
#define DCC_POLAR_N 1
#define DCC_POLAR_CUTOUT 2

#define DCC_BIT_UNDEF 0
#define DCC_BIT_0 1
#define DCC_BIT_1 2
#define DCC_BIT_00 3
#define DCC_BIT_01 4
#define DCC_BIT_10 5
#define DCC_BIT_11 6

// NMRA-DCC
#define DCC_LEN_0 100 // 95..9900
#define DCC_LEN_1 58  // 52..64

// non-NMRA-DCC
#define DCC_LEN_00 20 // 16..24
#define DCC_LEN_01 40 // 28..44
#define DCC_LEN_10 73 // 70..76
#define DCC_LEN_11 86 // 83..89

#define DCC_LEN_1_MIN 52
#define DCC_LEN_1_MAX 64
#define DCC_LEN_0_MIN 90
#define DCC_LEN_0_MAX 10000

#define DCC_LEN_00_MIN 16
#define DCC_LEN_00_MAX 24
#define DCC_LEN_01_MIN 28
#define DCC_LEN_01_MAX 44
#define DCC_LEN_10_MIN 70
#define DCC_LEN_10_MAX 76
#define DCC_LEN_11_MIN 83
#define DCC_LEN_11_MAX 89

#define DCC_ID_BROADCAST 0

#define DCC_MAX_BYTES 16
#define DCC_DECODE_MAX (12 + 9 * DCC_MAX_BYTES + 1 + 1)

#define PREAMBLE_LEN_MIN 12

#define DCC_CMD_DECODER_CONSIST_CTRL (0 << 5)
#define DCC_CMD_ADV (1 << 5)
#define DCC_CMD_SPEED_DIR_REV (2 << 5)
#define DCC_CMD_SPEED_DIR_FWD (3 << 5)
#define DCC_CMD_FGRP_1 (4 << 5)
#define DCC_CMD_FGRP_2 (5 << 5)
#define DCC_CMD_FEAT_EXP (6 << 5)
#define DCC_CMD_CV (7 << 5)

#define CV_OP_RD_4B 0
#define CV_OP_RD_1B 1
#define CV_OP_WR_1b 2
#define CV_OP_WR_1B 3