/**
 * @file upd78c11_tbl.c
 * @brief Opcode dispatch tables for NEC uPD78C11.
 */
#include "upd78c11_internal.h"
#include "upd78c11_ops.h"

const upd_opcode_t g_op48[256] = {
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 00: 0100 1000 0000 0000                      */
	{op_SLRC_A,        2, 8, 8,(UPD_L0|UPD_L1)}, /* 01: 0100 1000 0000 0001                      */
	{op_SLRC_B,        2, 8, 8,(UPD_L0|UPD_L1)}, /* 02: 0100 1000 0000 0010                      */
	{op_SLRC_C,        2, 8, 8,(UPD_L0|UPD_L1)}, /* 03: 0100 1000 0000 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 04: 0100 1000 0000 0100                      */
	{op_SLLC_A,        2, 8, 8,(UPD_L0|UPD_L1)}, /* 05: 0100 1000 0000 0101                      */
	{op_SLLC_B,        2, 8, 8,(UPD_L0|UPD_L1)}, /* 06: 0100 1000 0000 0110                      */
	{op_SLLC_C,        2, 8, 8,(UPD_L0|UPD_L1)}, /* 07: 0100 1000 0000 0111                      */
	{op_SK_NV,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 08: 0100 1000 0000 1000                      */ /* not directly documented, but has flag set to '-' which I assume is always 0, so this opcode is 'Skip Never' */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 09: 0100 1000 0000 1001                      */
	{op_SK_CY,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 0a: 0100 1000 0000 1010                      */
	{op_SK_HC,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 0b: 0100 1000 0000 1011                      */
	{op_SK_Z,          2, 8, 8,(UPD_L0|UPD_L1)}, /* 0c: 0100 1000 0000 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0d: 0100 1000 0000 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0e: 0100 1000 0000 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0f: 0100 1000 0000 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 10: 0100 1000 0001 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 11: 0100 1000 0001 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 12: 0100 1000 0001 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 13: 0100 1000 0001 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 14: 0100 1000 0001 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 15: 0100 1000 0001 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 16: 0100 1000 0001 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 17: 0100 1000 0001 0111                      */
	{op_SKN_NV,        2, 8, 8,(UPD_L0|UPD_L1)}, /* 18: 0100 1000 0001 1000                      */ /* not directly documented, but has flag set to '-' which I assume is always 0, so this opcode is 'Skip Always' */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 19: 0100 1000 0001 1001                      */
	{op_SKN_CY,        2, 8, 8,(UPD_L0|UPD_L1)}, /* 1a: 0100 1000 0001 1010                      */
	{op_SKN_HC,        2, 8, 8,(UPD_L0|UPD_L1)}, /* 1b: 0100 1000 0001 1011                      */
	{op_SKN_Z,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 1c: 0100 1000 0001 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1d: 0100 1000 0001 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1e: 0100 1000 0001 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1f: 0100 1000 0001 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 20: 0100 1000 0010 0000                      */
	{op_SLR_A,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 21: 0100 1000 0010 0001                      */
	{op_SLR_B,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 22: 0100 1000 0010 0010                      */
	{op_SLR_C,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 23: 0100 1000 0010 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 24: 0100 1000 0010 0100                      */
	{op_SLL_A,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 25: 0100 1000 0010 0101                      */
	{op_SLL_B,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 26: 0100 1000 0010 0110                      */
	{op_SLL_C,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 27: 0100 1000 0010 0111                      */
	{op_JEA,           2, 8, 8,(UPD_L0|UPD_L1)}, /* 28: 0100 1000 0010 1000                      */
	{op_CALB,          2,17, 8,(UPD_L0|UPD_L1)}, /* 29: 0100 1000 0010 1001                      */
	{op_CLC,           2, 8, 8,(UPD_L0|UPD_L1)}, /* 2a: 0100 1000 0010 1010                      */
	{op_STC,           2, 8, 8,(UPD_L0|UPD_L1)}, /* 2b: 0100 1000 0010 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2c: 0100 1000 0010 1100                      */
	{op_MUL_A,         2,32, 8,(UPD_L0|UPD_L1)}, /* 2d: 0100 1000 0010 1101                      */
	{op_MUL_B,         2,32, 8,(UPD_L0|UPD_L1)}, /* 2e: 0100 1000 0010 1110                      */
	{op_MUL_C,         2,32, 8,(UPD_L0|UPD_L1)}, /* 2f: 0100 1000 0010 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 30: 0100 1000 0011 0000                      */
	{op_RLR_A,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 31: 0100 1000 0011 0001                      */
	{op_RLR_B,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 32: 0100 1000 0011 0010                      */
	{op_RLR_C,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 33: 0100 1000 0011 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 34: 0100 1000 0011 0100                      */
	{op_RLL_A,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 35: 0100 1000 0011 0101                      */
	{op_RLL_B,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 36: 0100 1000 0011 0110                      */
	{op_RLL_C,         2, 8, 8,(UPD_L0|UPD_L1)}, /* 37: 0100 1000 0011 0111                      */
	{op_RLD,           2,17, 8,(UPD_L0|UPD_L1)}, /* 38: 0100 1000 0011 1000                      */
	{op_RRD,           2,17, 8,(UPD_L0|UPD_L1)}, /* 39: 0100 1000 0011 1001                      */
	{op_NEGA,          2, 8, 8,(UPD_L0|UPD_L1)}, /* 3a: 0100 1000 0011 1010                      */
	{op_HLT,           2,12, 8,(UPD_L0|UPD_L1)}, /* 3b: 0100 1000 0011 1011                      */ /* Note the timing differs between the upd7810 and upd78c10: 7810 takes 11 cycles, 78c10 takes 12; both take 8 when skipped */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3c: 0100 1000 0011 1100                      */
	{op_DIV_A,         2,59, 8,(UPD_L0|UPD_L1)}, /* 3d: 0100 1000 0011 1101                      */
	{op_DIV_B,         2,59, 8,(UPD_L0|UPD_L1)}, /* 3e: 0100 1000 0011 1110                      */
	{op_DIV_C,         2,59, 8,(UPD_L0|UPD_L1)}, /* 3f: 0100 1000 0011 1111                      */

	{op_SKIT_NMI,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 40: 0100 1000 0100 0000                      */
	{op_SKIT_FT0,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 41: 0100 1000 0100 0001                      */
	{op_SKIT_FT1,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 42: 0100 1000 0100 0010                      */
	{op_SKIT_F1,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 43: 0100 1000 0100 0011                      */
	{op_SKIT_F2,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 44: 0100 1000 0100 0100                      */
	{op_SKIT_FE0,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 45: 0100 1000 0100 0101                      */
	{op_SKIT_FE1,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 46: 0100 1000 0100 0110                      */
	{op_SKIT_FEIN,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 47: 0100 1000 0100 0111                      */
	{op_SKIT_FAD,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 48: 0100 1000 0100 1000                      */
	{op_SKIT_FSR,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 49: 0100 1000 0100 1001                      */
	{op_SKIT_FST,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4a: 0100 1000 0100 1010                      */
	{op_SKIT_ER,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 4b: 0100 1000 0100 1011                      */
	{op_SKIT_OV,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 4c: 0100 1000 0100 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4d: 0100 1000 0100 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4e: 0100 1000 0100 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4f: 0100 1000 0100 1111                      */

	{op_SKIT_AN4,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 50: 0100 1000 0101 0000                      */
	{op_SKIT_AN5,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 51: 0100 1000 0101 0001                      */
	{op_SKIT_AN6,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 52: 0100 1000 0101 0010                      */
	{op_SKIT_AN7,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 53: 0100 1000 0101 0011                      */
	{op_SKIT_SB,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 54: 0100 1000 0101 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 55: 0100 1000 0101 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 56: 0100 1000 0101 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 57: 0100 1000 0101 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 58: 0100 1000 0101 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 59: 0100 1000 0101 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5a: 0100 1000 0101 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5b: 0100 1000 0101 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5c: 0100 1000 0101 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5d: 0100 1000 0101 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5e: 0100 1000 0101 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5f: 0100 1000 0101 1111                      */

	{op_SKNIT_NMI,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 60: 0100 1000 0110 0000                      */
	{op_SKNIT_FT0,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 61: 0100 1000 0110 0001                      */
	{op_SKNIT_FT1,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 62: 0100 1000 0110 0010                      */
	{op_SKNIT_F1,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 63: 0100 1000 0110 0011                      */
	{op_SKNIT_F2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 64: 0100 1000 0110 0100                      */
	{op_SKNIT_FE0,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 65: 0100 1000 0110 0101                      */
	{op_SKNIT_FE1,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 66: 0100 1000 0110 0110                      */
	{op_SKNIT_FEIN,    2, 8, 8,(UPD_L0|UPD_L1)}, /* 67: 0100 1000 0110 0111                      */
	{op_SKNIT_FAD,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 68: 0100 1000 0110 1000                      */
	{op_SKNIT_FSR,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 69: 0100 1000 0110 1001                      */
	{op_SKNIT_FST,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 6a: 0100 1000 0110 1010                      */
	{op_SKNIT_ER,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6b: 0100 1000 0110 1011                      */
	{op_SKNIT_OV,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6c: 0100 1000 0110 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6d: 0100 1000 0110 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6e: 0100 1000 0110 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6f: 0100 1000 0110 1111                      */

	{op_SKNIT_AN4,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 70: 0100 1000 0111 0000                      */
	{op_SKNIT_AN5,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 71: 0100 1000 0111 0001                      */
	{op_SKNIT_AN6,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 72: 0100 1000 0111 0010                      */
	{op_SKNIT_AN7,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 73: 0100 1000 0111 0011                      */
	{op_SKNIT_SB,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 74: 0100 1000 0111 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 75: 0100 1000 0111 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 76: 0100 1000 0111 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 77: 0100 1000 0111 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 78: 0100 1000 0111 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 79: 0100 1000 0111 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7a: 0100 1000 0111 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7b: 0100 1000 0111 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7c: 0100 1000 0111 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7d: 0100 1000 0111 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7e: 0100 1000 0111 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7f: 0100 1000 0111 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 80: 0100 1000 1000 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 81: 0100 1000 1000 0001                      */
	{op_LDEAX_D,       2,14, 8,(UPD_L0|UPD_L1)}, /* 82: 0100 1000 1000 0010                      */
	{op_LDEAX_H,       2,14, 8,(UPD_L0|UPD_L1)}, /* 83: 0100 1000 1000 0011                      */
	{op_LDEAX_Dp,      2,14, 8,(UPD_L0|UPD_L1)}, /* 84: 0100 1000 1000 0100                      */
	{op_LDEAX_Hp,      2,14, 8,(UPD_L0|UPD_L1)}, /* 85: 0100 1000 1000 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 86: 0100 1000 1000 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 87: 0100 1000 1000 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 88: 0100 1000 1000 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 89: 0100 1000 1000 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8a: 0100 1000 1000 1010                      */
	{op_LDEAX_D_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 8b: 0100 1000 1000 1011 xxxx xxxx            */
	{op_LDEAX_H_A,     2,20,11,(UPD_L0|UPD_L1)}, /* 8c: 0100 1000 1000 1100                      */
	{op_LDEAX_H_B,     2,20,11,(UPD_L0|UPD_L1)}, /* 8d: 0100 1000 1000 1101                      */
	{op_LDEAX_H_EA,    2,20,11,(UPD_L0|UPD_L1)}, /* 8e: 0100 1000 1000 1110                      */
	{op_LDEAX_H_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 8f: 0100 1000 1000 1111 xxxx xxxx            */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 90: 0100 1000 1000 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 91: 0100 1000 1000 0001                      */
	{op_STEAX_D,       2,14, 8,(UPD_L0|UPD_L1)}, /* 92: 0100 1000 1000 0010                      */
	{op_STEAX_H,       2,14, 8,(UPD_L0|UPD_L1)}, /* 93: 0100 1000 1000 0011                      */
	{op_STEAX_Dp,      2,14, 8,(UPD_L0|UPD_L1)}, /* 94: 0100 1000 1000 0100                      */
	{op_STEAX_Hp,      2,14, 8,(UPD_L0|UPD_L1)}, /* 95: 0100 1000 1000 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 96: 0100 1000 1000 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 97: 0100 1000 1000 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 98: 0100 1000 1000 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 99: 0100 1000 1000 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9a: 0100 1000 1000 1010                      */
	{op_STEAX_D_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 9b: 0100 1000 1000 1011 xxxx xxxx            */
	{op_STEAX_H_A,     2,20,11,(UPD_L0|UPD_L1)}, /* 9c: 0100 1000 1000 1100                      */
	{op_STEAX_H_B,     2,20,11,(UPD_L0|UPD_L1)}, /* 9d: 0100 1000 1000 1101                      */
	{op_STEAX_H_EA,    2,20,11,(UPD_L0|UPD_L1)}, /* 9e: 0100 1000 1000 1110                      */
	{op_STEAX_H_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 9f: 0100 1000 1000 1111 xxxx xxxx            */

	{op_DSLR_EA,       2, 8, 8,(UPD_L0|UPD_L1)}, /* a0: 0100 1000 1010 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a1: 0100 1000 1010 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a2: 0100 1000 1010 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a3: 0100 1000 1010 0011                      */
	{op_DSLL_EA,       2, 8, 8,(UPD_L0|UPD_L1)}, /* a4: 0100 1000 1010 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a5: 0100 1000 1010 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a6: 0100 1000 1010 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a7: 0100 1000 1010 0111                      */
	{op_TABLE,         2,17, 8,(UPD_L0|UPD_L1)}, /* a8: 0100 1000 1010 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a9: 0100 1000 1010 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* aa: 0100 1000 1010 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ab: 0100 1000 1010 1011                      */
//  {op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ac: 0100 1000 1010 1100                      */
//  {op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ad: 0100 1000 1010 1101                      */
//  {op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ae: 0100 1000 1010 1110                      */
//  {op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* af: 0100 1000 1010 1111                      */
	{op_EXA,           2, 8, 8,(UPD_L0|UPD_L1)}, /* ac: 0100 1000 1010 1100                      */  /* 7807 only */
	{op_EXR,           2, 8, 8,(UPD_L0|UPD_L1)}, /* ad: 0100 1000 1010 1101                      */  /* 7807 only */
	{op_EXH,           2, 8, 8,(UPD_L0|UPD_L1)}, /* ae: 0100 1000 1010 1110                      */  /* 7807 only */
	{op_EXX,           2, 8, 8,(UPD_L0|UPD_L1)}, /* af: 0100 1000 1010 1111                      */  /* 7807 only */
	{op_DRLR_EA,       2, 8, 8,(UPD_L0|UPD_L1)}, /* b0: 0100 1000 1011 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b1: 0100 1000 1011 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b2: 0100 1000 1011 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b3: 0100 1000 1011 0011                      */
	{op_DRLL_EA,       2, 8, 8,(UPD_L0|UPD_L1)}, /* b4: 0100 1000 1011 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b5: 0100 1000 1011 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b6: 0100 1000 1011 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b7: 0100 1000 1011 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b8: 0100 1000 1011 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b9: 0100 1000 1011 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ba: 0100 1000 1011 1010                      */
	{op_STOP,          2,12, 8,(UPD_L0|UPD_L1)}, /* bb: 0100 1000 1011 1011                      */ /* CMOS 78c1x only */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* bc: 0100 1000 1011 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* bd: 0100 1000 1011 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* be: 0100 1000 1011 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* bf: 0100 1000 1011 1111                      */

	{op_DMOV_EA_ECNT,  2,14, 8,(UPD_L0|UPD_L1)}, /* c0: 0100 1000 1100 0000                      */
	{op_DMOV_EA_ECPT,  2,14, 8,(UPD_L0|UPD_L1)}, /* c1: 0100 1000 1100 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c2: 0100 1000 1100 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c3: 0100 1000 1100 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c4: 0100 1000 1100 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c5: 0100 1000 1100 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c6: 0100 1000 1100 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c7: 0100 1000 1100 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c8: 0100 1000 1100 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c9: 0100 1000 1100 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ca: 0100 1000 1100 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* cb: 0100 1000 1100 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* cc: 0100 1000 1100 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* cd: 0100 1000 1100 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ce: 0100 1000 1100 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* cf: 0100 1000 1100 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d0: 0100 1000 1101 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d1: 0100 1000 1101 0001                      */
	{op_DMOV_ETM0_EA,  2,14, 8,(UPD_L0|UPD_L1)}, /* d2: 0100 1000 1101 0010                      */
	{op_DMOV_ETM1_EA,  2,14, 8,(UPD_L0|UPD_L1)}, /* d3: 0100 1000 1101 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d4: 0100 1000 1101 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d5: 0100 1000 1101 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d6: 0100 1000 1101 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d7: 0100 1000 1101 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d8: 0100 1000 1101 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d9: 0100 1000 1101 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* da: 0100 1000 1101 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* db: 0100 1000 1101 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* dc: 0100 1000 1101 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* dd: 0100 1000 1101 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* de: 0100 1000 1101 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* df: 0100 1000 1101 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e0: 0100 1000 1110 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e1: 0100 1000 1110 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e2: 0100 1000 1110 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e3: 0100 1000 1110 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e4: 0100 1000 1110 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e5: 0100 1000 1110 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e6: 0100 1000 1110 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e7: 0100 1000 1110 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e8: 0100 1000 1110 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e9: 0100 1000 1110 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ea: 0100 1000 1110 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* eb: 0100 1000 1110 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ec: 0100 1000 1110 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ed: 0100 1000 1110 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ee: 0100 1000 1110 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ef: 0100 1000 1110 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f0: 0100 1000 1111 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f1: 0100 1000 1111 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f2: 0100 1000 1111 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f3: 0100 1000 1111 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f4: 0100 1000 1111 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f5: 0100 1000 1111 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f6: 0100 1000 1111 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f7: 0100 1000 1111 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f8: 0100 1000 1111 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f9: 0100 1000 1111 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fa: 0100 1000 1111 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fb: 0100 1000 1111 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fc: 0100 1000 1111 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fd: 0100 1000 1111 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fe: 0100 1000 1111 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}  /* ff: 0100 1000 1111 1111                      */
};

const upd_opcode_t g_op4C[256] = {
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 00: 0100 1100 0000 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 01: 0100 1100 0000 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 02: 0100 1100 0000 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 03: 0100 1100 0000 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 04: 0100 1100 0000 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 05: 0100 1100 0000 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 06: 0100 1100 0000 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 07: 0100 1100 0000 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 08: 0100 1100 0000 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 09: 0100 1100 0000 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0a: 0100 1100 0000 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0b: 0100 1100 0000 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0c: 0100 1100 0000 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0d: 0100 1100 0000 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0e: 0100 1100 0000 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0f: 0100 1100 0000 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 10: 0100 1100 0001 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 11: 0100 1100 0001 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 12: 0100 1100 0001 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 13: 0100 1100 0001 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 14: 0100 1100 0001 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 15: 0100 1100 0001 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 16: 0100 1100 0001 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 17: 0100 1100 0001 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 18: 0100 1100 0001 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 19: 0100 1100 0001 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1a: 0100 1100 0001 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1b: 0100 1100 0001 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1c: 0100 1100 0001 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1d: 0100 1100 0001 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1e: 0100 1100 0001 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1f: 0100 1100 0001 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 20: 0100 1100 0010 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 21: 0100 1100 0010 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 22: 0100 1100 0010 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 23: 0100 1100 0010 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 24: 0100 1100 0010 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 25: 0100 1100 0010 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 26: 0100 1100 0010 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 27: 0100 1100 0010 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 28: 0100 1100 0010 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 29: 0100 1100 0010 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2a: 0100 1100 0010 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2b: 0100 1100 0010 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2c: 0100 1100 0010 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2d: 0100 1100 0010 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2e: 0100 1100 0010 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2f: 0100 1100 0010 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 30: 0100 1100 0011 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 31: 0100 1100 0011 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 32: 0100 1100 0011 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 33: 0100 1100 0011 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 34: 0100 1100 0011 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 35: 0100 1100 0011 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 36: 0100 1100 0011 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 37: 0100 1100 0011 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 38: 0100 1100 0011 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 39: 0100 1100 0011 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3a: 0100 1100 0011 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3b: 0100 1100 0011 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3c: 0100 1100 0011 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3d: 0100 1100 0011 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3e: 0100 1100 0011 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3f: 0100 1100 0011 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 40: 0100 1100 0100 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 41: 0100 1100 0100 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 42: 0100 1100 0100 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 43: 0100 1100 0100 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 44: 0100 1100 0100 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 45: 0100 1100 0100 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 46: 0100 1100 0100 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 47: 0100 1100 0100 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 48: 0100 1100 0100 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 49: 0100 1100 0100 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4a: 0100 1100 0100 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4b: 0100 1100 0100 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4c: 0100 1100 0100 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4d: 0100 1100 0100 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4e: 0100 1100 0100 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4f: 0100 1100 0100 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 50: 0100 1100 0101 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 51: 0100 1100 0101 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 52: 0100 1100 0101 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 53: 0100 1100 0101 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 54: 0100 1100 0101 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 55: 0100 1100 0101 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 56: 0100 1100 0101 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 57: 0100 1100 0101 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 58: 0100 1100 0101 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 59: 0100 1100 0101 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5a: 0100 1100 0101 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5b: 0100 1100 0101 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5c: 0100 1100 0101 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5d: 0100 1100 0101 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5e: 0100 1100 0101 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5f: 0100 1100 0101 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 60: 0100 1100 0110 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 61: 0100 1100 0110 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 62: 0100 1100 0110 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 63: 0100 1100 0110 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 64: 0100 1100 0110 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 65: 0100 1100 0110 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 66: 0100 1100 0110 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 67: 0100 1100 0110 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 68: 0100 1100 0110 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 69: 0100 1100 0110 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6a: 0100 1100 0110 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6b: 0100 1100 0110 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6c: 0100 1100 0110 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6d: 0100 1100 0110 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6e: 0100 1100 0110 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6f: 0100 1100 0110 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 70: 0100 1100 0111 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 71: 0100 1100 0111 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 72: 0100 1100 0111 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 73: 0100 1100 0111 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 74: 0100 1100 0111 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 75: 0100 1100 0111 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 76: 0100 1100 0111 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 77: 0100 1100 0111 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 78: 0100 1100 0111 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 79: 0100 1100 0111 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7a: 0100 1100 0111 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7b: 0100 1100 0111 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7c: 0100 1100 0111 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7d: 0100 1100 0111 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7e: 0100 1100 0111 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7f: 0100 1100 0111 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 80: 0100 1100 1000 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 81: 0100 1100 1000 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 82: 0100 1100 1000 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 83: 0100 1100 1000 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 84: 0100 1100 1000 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 85: 0100 1100 1000 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 86: 0100 1100 1000 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 87: 0100 1100 1000 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 88: 0100 1100 1000 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 89: 0100 1100 1000 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8a: 0100 1100 1000 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8b: 0100 1100 1000 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8c: 0100 1100 1000 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8d: 0100 1100 1000 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8e: 0100 1100 1000 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8f: 0100 1100 1000 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 90: 0100 1100 1001 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 91: 0100 1100 1001 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 92: 0100 1100 1001 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 93: 0100 1100 1001 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 94: 0100 1100 1001 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 95: 0100 1100 1001 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 96: 0100 1100 1001 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 97: 0100 1100 1001 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 98: 0100 1100 1001 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 99: 0100 1100 1001 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9a: 0100 1100 1001 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9b: 0100 1100 1001 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9c: 0100 1100 1001 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9d: 0100 1100 1001 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9e: 0100 1100 1001 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9f: 0100 1100 1001 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a0: 0100 1100 1010 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a1: 0100 1100 1010 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a2: 0100 1100 1010 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a3: 0100 1100 1010 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a4: 0100 1100 1010 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a5: 0100 1100 1010 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a6: 0100 1100 1010 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a7: 0100 1100 1010 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a8: 0100 1100 1010 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a9: 0100 1100 1010 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* aa: 0100 1100 1010 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ab: 0100 1100 1010 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ac: 0100 1100 1010 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ad: 0100 1100 1010 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ae: 0100 1100 1010 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* af: 0100 1100 1010 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b0: 0100 1100 1011 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b1: 0100 1100 1011 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b2: 0100 1100 1011 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b3: 0100 1100 1011 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b4: 0100 1100 1011 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b5: 0100 1100 1011 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b6: 0100 1100 1011 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b7: 0100 1100 1011 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b8: 0100 1100 1011 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b9: 0100 1100 1011 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ba: 0100 1100 1011 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* bb: 0100 1100 1011 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* bc: 0100 1100 1011 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* bd: 0100 1100 1011 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* be: 0100 1100 1011 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* bf: 0100 1100 1011 1111                      */

	{op_MOV_A_PA,      2,10, 8,(UPD_L0|UPD_L1)}, /* c0: 0100 1100 1100 0000                      */
	{op_MOV_A_PB,      2,10, 8,(UPD_L0|UPD_L1)}, /* c1: 0100 1100 1100 0001                      */
	{op_MOV_A_PC,      2,10, 8,(UPD_L0|UPD_L1)}, /* c2: 0100 1100 1100 0010                      */
	{op_MOV_A_PD,      2,10, 8,(UPD_L0|UPD_L1)}, /* c3: 0100 1100 1100 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c4: 0100 1100 1100 0100                      */
	{op_MOV_A_PF,      2,10, 8,(UPD_L0|UPD_L1)}, /* c5: 0100 1100 1100 0101                      */
	{op_MOV_A_MKH,     2,10, 8,(UPD_L0|UPD_L1)}, /* c6: 0100 1100 1100 0110                      */
	{op_MOV_A_MKL,     2,10, 8,(UPD_L0|UPD_L1)}, /* c7: 0100 1100 1100 0111                      */
	{op_MOV_A_ANM,     2,10, 8,(UPD_L0|UPD_L1)}, /* c8: 0100 1100 1100 1000                      */
	{op_MOV_A_SMH,     2,10, 8,(UPD_L0|UPD_L1)}, /* c9: 0100 1100 1100 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ca: 0100 1100 1100 1010                      */
	{op_MOV_A_EOM,     2,10, 8,(UPD_L0|UPD_L1)}, /* cb: 0100 1100 1100 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* cc: 0100 1100 1100 1100                      */
	{op_MOV_A_TMM,     2,10, 8,(UPD_L0|UPD_L1)}, /* cd: 0100 1100 1100 1101                      */
//  {op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ce: 0100 1100 1100 1110                      */
	{op_MOV_A_PT,      2,10, 8,(UPD_L0|UPD_L1)}, /* ce: 0100 1100 1100 1110                      */  /* 7807 only */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* cf: 0100 1100 1100 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d0: 0100 1100 1101 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d1: 0100 1100 1101 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d2: 0100 1100 1101 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d3: 0100 1100 1101 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d4: 0100 1100 1101 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d5: 0100 1100 1101 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d6: 0100 1100 1101 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d7: 0100 1100 1101 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d8: 0100 1100 1101 1000                      */
	{op_MOV_A_RXB,     2,10, 8,(UPD_L0|UPD_L1)}, /* d9: 0100 1100 1101 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* da: 0100 1100 1101 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* db: 0100 1100 1101 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* dc: 0100 1100 1101 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* dd: 0100 1100 1101 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* de: 0100 1100 1101 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* df: 0100 1100 1101 1111                      */

	{op_MOV_A_CR0,     2,10, 8,(UPD_L0|UPD_L1)}, /* e0: 0100 1100 1110 0000                      */
	{op_MOV_A_CR1,     2,10, 8,(UPD_L0|UPD_L1)}, /* e1: 0100 1100 1110 0001                      */
	{op_MOV_A_CR2,     2,10, 8,(UPD_L0|UPD_L1)}, /* e2: 0100 1100 1110 0010                      */
	{op_MOV_A_CR3,     2,10, 8,(UPD_L0|UPD_L1)}, /* e3: 0100 1100 1110 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e4: 0100 1100 1110 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e5: 0100 1100 1110 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e6: 0100 1100 1110 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e7: 0100 1100 1110 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e8: 0100 1100 1110 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e9: 0100 1100 1110 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ea: 0100 1100 1110 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* eb: 0100 1100 1110 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ec: 0100 1100 1110 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ed: 0100 1100 1110 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ee: 0100 1100 1110 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ef: 0100 1100 1110 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f0: 0100 1100 1111 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f1: 0100 1100 1111 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f2: 0100 1100 1111 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f3: 0100 1100 1111 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f4: 0100 1100 1111 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f5: 0100 1100 1111 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f6: 0100 1100 1111 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f7: 0100 1100 1111 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f8: 0100 1100 1111 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f9: 0100 1100 1111 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fa: 0100 1100 1111 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fb: 0100 1100 1111 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fc: 0100 1100 1111 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fd: 0100 1100 1111 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fe: 0100 1100 1111 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ff: 0100 1100 1111 1111                      */
};

const upd_opcode_t g_op4D[256] = {
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 00: 0100 1101 0000 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 01: 0100 1101 0000 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 02: 0100 1101 0000 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 03: 0100 1101 0000 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 04: 0100 1101 0000 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 05: 0100 1101 0000 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 06: 0100 1101 0000 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 07: 0100 1101 0000 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 08: 0100 1101 0000 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 09: 0100 1101 0000 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0a: 0100 1101 0000 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0b: 0100 1101 0000 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0c: 0100 1101 0000 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0d: 0100 1101 0000 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0e: 0100 1101 0000 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0f: 0100 1101 0000 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 10: 0100 1101 0001 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 11: 0100 1101 0001 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 12: 0100 1101 0001 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 13: 0100 1101 0001 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 14: 0100 1101 0001 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 15: 0100 1101 0001 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 16: 0100 1101 0001 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 17: 0100 1101 0001 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 18: 0100 1101 0001 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 19: 0100 1101 0001 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1a: 0100 1101 0001 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1b: 0100 1101 0001 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1c: 0100 1101 0001 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1d: 0100 1101 0001 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1e: 0100 1101 0001 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1f: 0100 1101 0001 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 20: 0100 1101 0010 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 21: 0100 1101 0010 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 22: 0100 1101 0010 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 23: 0100 1101 0010 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 24: 0100 1101 0010 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 25: 0100 1101 0010 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 26: 0100 1101 0010 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 27: 0100 1101 0010 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 28: 0100 1101 0010 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 29: 0100 1101 0010 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2a: 0100 1101 0010 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2b: 0100 1101 0010 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2c: 0100 1101 0010 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2d: 0100 1101 0010 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2e: 0100 1101 0010 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2f: 0100 1101 0010 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 30: 0100 1101 0011 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 31: 0100 1101 0011 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 32: 0100 1101 0011 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 33: 0100 1101 0011 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 34: 0100 1101 0011 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 35: 0100 1101 0011 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 36: 0100 1101 0011 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 37: 0100 1101 0011 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 38: 0100 1101 0011 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 39: 0100 1101 0011 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3a: 0100 1101 0011 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3b: 0100 1101 0011 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3c: 0100 1101 0011 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3d: 0100 1101 0011 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3e: 0100 1101 0011 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3f: 0100 1101 0011 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 40: 0100 1101 0100 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 41: 0100 1101 0100 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 42: 0100 1101 0100 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 43: 0100 1101 0100 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 44: 0100 1101 0100 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 45: 0100 1101 0100 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 46: 0100 1101 0100 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 47: 0100 1101 0100 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 48: 0100 1101 0100 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 49: 0100 1101 0100 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4a: 0100 1101 0100 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4b: 0100 1101 0100 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4c: 0100 1101 0100 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4d: 0100 1101 0100 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4e: 0100 1101 0100 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4f: 0100 1101 0100 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 50: 0100 1101 0101 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 51: 0100 1101 0101 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 52: 0100 1101 0101 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 53: 0100 1101 0101 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 54: 0100 1101 0101 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 55: 0100 1101 0101 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 56: 0100 1101 0101 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 57: 0100 1101 0101 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 58: 0100 1101 0101 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 59: 0100 1101 0101 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5a: 0100 1101 0101 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5b: 0100 1101 0101 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5c: 0100 1101 0101 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5d: 0100 1101 0101 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5e: 0100 1101 0101 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5f: 0100 1101 0101 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 60: 0100 1101 0110 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 61: 0100 1101 0110 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 62: 0100 1101 0110 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 63: 0100 1101 0110 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 64: 0100 1101 0110 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 65: 0100 1101 0110 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 66: 0100 1101 0110 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 67: 0100 1101 0110 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 68: 0100 1101 0110 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 69: 0100 1101 0110 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6a: 0100 1101 0110 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6b: 0100 1101 0110 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6c: 0100 1101 0110 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6d: 0100 1101 0110 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6e: 0100 1101 0110 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 6f: 0100 1101 0110 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 70: 0100 1101 0111 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 71: 0100 1101 0111 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 72: 0100 1101 0111 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 73: 0100 1101 0111 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 74: 0100 1101 0111 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 75: 0100 1101 0111 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 76: 0100 1101 0111 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 77: 0100 1101 0111 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 78: 0100 1101 0111 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 79: 0100 1101 0111 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7a: 0100 1101 0111 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7b: 0100 1101 0111 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7c: 0100 1101 0111 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7d: 0100 1101 0111 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7e: 0100 1101 0111 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 7f: 0100 1101 0111 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 80: 0100 1101 1000 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 81: 0100 1101 1000 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 82: 0100 1101 1000 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 83: 0100 1101 1000 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 84: 0100 1101 1000 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 85: 0100 1101 1000 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 86: 0100 1101 1000 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 87: 0100 1101 1000 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 88: 0100 1101 1000 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 89: 0100 1101 1000 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8a: 0100 1101 1000 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8b: 0100 1101 1000 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8c: 0100 1101 1000 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8d: 0100 1101 1000 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8e: 0100 1101 1000 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8f: 0100 1101 1000 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 90: 0100 1101 1001 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 91: 0100 1101 1001 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 92: 0100 1101 1001 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 93: 0100 1101 1001 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 94: 0100 1101 1001 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 95: 0100 1101 1001 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 96: 0100 1101 1001 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 97: 0100 1101 1001 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 98: 0100 1101 1001 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 99: 0100 1101 1001 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9a: 0100 1101 1001 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9b: 0100 1101 1001 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9c: 0100 1101 1001 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9d: 0100 1101 1001 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9e: 0100 1101 1001 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9f: 0100 1101 1001 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a0: 0100 1101 1010 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a1: 0100 1101 1010 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a2: 0100 1101 1010 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a3: 0100 1101 1010 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a4: 0100 1101 1010 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a5: 0100 1101 1010 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a6: 0100 1101 1010 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a7: 0100 1101 1010 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a8: 0100 1101 1010 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a9: 0100 1101 1010 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* aa: 0100 1101 1010 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ab: 0100 1101 1010 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ac: 0100 1101 1010 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ad: 0100 1101 1010 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ae: 0100 1101 1010 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* af: 0100 1101 1010 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b0: 0100 1101 1011 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b1: 0100 1101 1011 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b2: 0100 1101 1011 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b3: 0100 1101 1011 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b4: 0100 1101 1011 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b5: 0100 1101 1011 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b6: 0100 1101 1011 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b7: 0100 1101 1011 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b8: 0100 1101 1011 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b9: 0100 1101 1011 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ba: 0100 1101 1011 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* bb: 0100 1101 1011 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* bc: 0100 1101 1011 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* bd: 0100 1101 1011 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* be: 0100 1101 1011 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* bf: 0100 1101 1011 1111                      */

	{op_MOV_PA_A,      2,10, 8,(UPD_L0|UPD_L1)}, /* c0: 0100 1101 1100 0000                      */
	{op_MOV_PB_A,      2,10, 8,(UPD_L0|UPD_L1)}, /* c1: 0100 1101 1100 0001                      */
	{op_MOV_PC_A,      2,10, 8,(UPD_L0|UPD_L1)}, /* c2: 0100 1101 1100 0010                      */
	{op_MOV_PD_A,      2,10, 8,(UPD_L0|UPD_L1)}, /* c3: 0100 1101 1100 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c4: 0100 1101 1100 0100                      */
	{op_MOV_PF_A,      2,10, 8,(UPD_L0|UPD_L1)}, /* c5: 0100 1101 1100 0101                      */
	{op_MOV_MKH_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* c6: 0100 1101 1100 0110                      */
	{op_MOV_MKL_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* c7: 0100 1101 1100 0111                      */
	{op_MOV_ANM_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* c8: 0100 1101 1100 1000                      */
	{op_MOV_SMH_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* c9: 0100 1101 1100 1001                      */
	{op_MOV_SML_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* ca: 0100 1101 1100 1010                      */
	{op_MOV_EOM_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* cb: 0100 1101 1100 1011                      */
	{op_MOV_ETMM_A,    2,10, 8,(UPD_L0|UPD_L1)}, /* cc: 0100 1101 1100 1100                      */
	{op_MOV_TMM_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* cd: 0100 1101 1100 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ce: 0100 1101 1100 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* cf: 0100 1101 1100 1111                      */

	{op_MOV_MM_A,      2,10, 8,(UPD_L0|UPD_L1)}, /* d0: 0100 1101 1101 0000                      */
	{op_MOV_MCC_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* d1: 0100 1101 1101 0001                      */
	{op_MOV_MA_A,      2,10, 8,(UPD_L0|UPD_L1)}, /* d2: 0100 1101 1101 0010                      */
	{op_MOV_MB_A,      2,10, 8,(UPD_L0|UPD_L1)}, /* d3: 0100 1101 1101 0011                      */
	{op_MOV_MC_A,      2,10, 8,(UPD_L0|UPD_L1)}, /* d4: 0100 1101 1101 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d5: 0100 1101 1101 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d6: 0100 1101 1101 0110                      */
	{op_MOV_MF_A,      2,10, 8,(UPD_L0|UPD_L1)}, /* d7: 0100 1101 1101 0111                      */
	{op_MOV_TXB_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* d8: 0100 1101 1101 1000                      */
	// not right, documentation conflict? {op_MOV_ZCM_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* d8: 0100 1101 1101 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d9: 0100 1101 1101 1001                      */
	{op_MOV_TM0_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* da: 0100 1101 1101 1010                      */
	// not right, documentation conflict? {op_MOV_TXB_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* da: 0100 1101 1101 1010                      */
	{op_MOV_TM1_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* db: 0100 1101 1101 1011                      */
	// not right, documentation conflict? {op_MOV_TM0_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* db: 0100 1101 1101 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* dc: 0100 1101 1101 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* dd: 0100 1101 1101 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* de: 0100 1101 1101 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* df: 0100 1101 1101 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e0: 0100 1101 1110 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e1: 0100 1101 1110 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e2: 0100 1101 1110 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e3: 0100 1101 1110 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e4: 0100 1101 1110 0100                      */
	{op_MOV_MT_A,      2,10, 8,(UPD_L0|UPD_L1)}, /* e5: 0100 1101 1110 0101                      */  /* 7807 only */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e6: 0100 1101 1110 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e7: 0100 1101 1110 0111                      */
	{op_MOV_ZCM_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* e8: 0100 1101 1110 1000                      */
	// not right, documentation conflict? {op_MOV_TM1_A,     2,10, 8,(UPD_L0|UPD_L1)}, /* e8: 0100 1101 1110 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e9: 0100 1101 1110 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ea: 0100 1101 1110 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* eb: 0100 1101 1110 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ec: 0100 1101 1110 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ed: 0100 1101 1110 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ee: 0100 1101 1110 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ef: 0100 1101 1110 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f0: 0100 1101 1111 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f1: 0100 1101 1111 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f2: 0100 1101 1111 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f3: 0100 1101 1111 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f4: 0100 1101 1111 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f5: 0100 1101 1111 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f6: 0100 1101 1111 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f7: 0100 1101 1111 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f8: 0100 1101 1111 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f9: 0100 1101 1111 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fa: 0100 1101 1111 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fb: 0100 1101 1111 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fc: 0100 1101 1111 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fd: 0100 1101 1111 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fe: 0100 1101 1111 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}  /* ff: 0100 1101 1111 1111                      */
};

const upd_opcode_t g_op60[256] = {
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 00: 0110 0000 0000 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 01: 0110 0000 0000 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 02: 0110 0000 0000 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 03: 0110 0000 0000 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 04: 0110 0000 0000 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 05: 0110 0000 0000 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 06: 0110 0000 0000 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 07: 0110 0000 0000 0111                      */
	{op_ANA_V_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 08: 0110 0000 0000 1000                      */
	{op_ANA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 09: 0110 0000 0000 1001                      */
	{op_ANA_B_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 0a: 0110 0000 0000 1010                      */
	{op_ANA_C_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 0b: 0110 0000 0000 1011                      */
	{op_ANA_D_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 0c: 0110 0000 0000 1100                      */
	{op_ANA_E_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 0d: 0110 0000 0000 1101                      */
	{op_ANA_H_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 0e: 0110 0000 0000 1110                      */
	{op_ANA_L_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 0f: 0110 0000 0000 1111                      */

	{op_XRA_V_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 10: 0110 0000 0001 0000                      */
	{op_XRA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 11: 0110 0000 0001 0001                      */
	{op_XRA_B_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 12: 0110 0000 0001 0010                      */
	{op_XRA_C_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 13: 0110 0000 0001 0011                      */
	{op_XRA_D_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 14: 0110 0000 0001 0100                      */
	{op_XRA_E_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 15: 0110 0000 0001 0101                      */
	{op_XRA_H_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 16: 0110 0000 0001 0110                      */
	{op_XRA_L_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 17: 0110 0000 0001 0111                      */
	{op_ORA_V_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 18: 0110 0000 0001 1000                      */
	{op_ORA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 19: 0110 0000 0001 1001                      */
	{op_ORA_B_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 1a: 0110 0000 0001 1010                      */
	{op_ORA_C_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 1b: 0110 0000 0001 1011                      */
	{op_ORA_D_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 1c: 0110 0000 0001 1100                      */
	{op_ORA_E_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 1d: 0110 0000 0001 1101                      */
	{op_ORA_H_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 1e: 0110 0000 0001 1110                      */
	{op_ORA_L_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 1f: 0110 0000 0001 1111                      */

	{op_ADDNC_V_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 20: 0110 0000 0010 0000                      */
	{op_ADDNC_A_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 21: 0110 0000 0010 0001                      */
	{op_ADDNC_B_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 22: 0110 0000 0010 0010                      */
	{op_ADDNC_C_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 23: 0110 0000 0010 0011                      */
	{op_ADDNC_D_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 24: 0110 0000 0010 0100                      */
	{op_ADDNC_E_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 25: 0110 0000 0010 0101                      */
	{op_ADDNC_H_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 26: 0110 0000 0010 0110                      */
	{op_ADDNC_L_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 27: 0110 0000 0010 0111                      */
	{op_GTA_V_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 28: 0110 0000 0010 1000                      */
	{op_GTA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 29: 0110 0000 0010 1001                      */
	{op_GTA_B_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 2a: 0110 0000 0010 1010                      */
	{op_GTA_C_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 2b: 0110 0000 0010 1011                      */
	{op_GTA_D_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 2c: 0110 0000 0010 1100                      */
	{op_GTA_E_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 2d: 0110 0000 0010 1101                      */
	{op_GTA_H_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 2e: 0110 0000 0010 1110                      */
	{op_GTA_L_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 2f: 0110 0000 0010 1111                      */

	{op_SUBNB_V_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 30: 0110 0000 0011 0000                      */
	{op_SUBNB_A_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 31: 0110 0000 0011 0001                      */
	{op_SUBNB_B_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 32: 0110 0000 0011 0010                      */
	{op_SUBNB_C_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 33: 0110 0000 0011 0011                      */
	{op_SUBNB_D_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 34: 0110 0000 0011 0100                      */
	{op_SUBNB_E_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 35: 0110 0000 0011 0101                      */
	{op_SUBNB_H_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 36: 0110 0000 0011 0110                      */
	{op_SUBNB_L_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* 37: 0110 0000 0011 0111                      */
	{op_LTA_V_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 38: 0110 0000 0011 1000                      */
	{op_LTA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 39: 0110 0000 0011 1001                      */
	{op_LTA_B_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 3a: 0110 0000 0011 1010                      */
	{op_LTA_C_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 3b: 0110 0000 0011 1011                      */
	{op_LTA_D_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 3c: 0110 0000 0011 1100                      */
	{op_LTA_E_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 3d: 0110 0000 0011 1101                      */
	{op_LTA_H_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 3e: 0110 0000 0011 1110                      */
	{op_LTA_L_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 3f: 0110 0000 0011 1111                      */

	{op_ADD_V_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 40: 0110 0000 0100 0000                      */
	{op_ADD_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 41: 0110 0000 0100 0001                      */
	{op_ADD_B_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 42: 0110 0000 0100 0010                      */
	{op_ADD_C_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 43: 0110 0000 0100 0011                      */
	{op_ADD_D_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 44: 0110 0000 0100 0100                      */
	{op_ADD_E_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 45: 0110 0000 0100 0101                      */
	{op_ADD_H_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 46: 0110 0000 0100 0110                      */
	{op_ADD_L_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 47: 0110 0000 0100 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 48: 0110 0000 0100 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 49: 0110 0000 0100 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4a: 0110 0000 0100 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4b: 0110 0000 0100 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4c: 0110 0000 0100 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4d: 0110 0000 0100 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4e: 0110 0000 0100 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4f: 0110 0000 0100 1111                      */

	{op_ADC_V_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 50: 0110 0000 0101 0000                      */
	{op_ADC_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 51: 0110 0000 0101 0001                      */
	{op_ADC_B_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 52: 0110 0000 0101 0010                      */
	{op_ADC_C_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 53: 0110 0000 0101 0011                      */
	{op_ADC_D_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 54: 0110 0000 0101 0100                      */
	{op_ADC_E_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 55: 0110 0000 0101 0101                      */
	{op_ADC_H_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 56: 0110 0000 0101 0110                      */
	{op_ADC_L_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 57: 0110 0000 0101 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 58: 0110 0000 0101 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 59: 0110 0000 0101 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5a: 0110 0000 0101 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5b: 0110 0000 0101 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5c: 0110 0000 0101 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5d: 0110 0000 0101 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5e: 0110 0000 0101 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5f: 0110 0000 0101 1111                      */

	{op_SUB_V_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 60: 0110 0000 0110 0000                      */
	{op_SUB_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 61: 0110 0000 0110 0001                      */
	{op_SUB_B_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 62: 0110 0000 0110 0010                      */
	{op_SUB_C_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 63: 0110 0000 0110 0011                      */
	{op_SUB_D_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 64: 0110 0000 0110 0100                      */
	{op_SUB_E_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 65: 0110 0000 0110 0101                      */
	{op_SUB_H_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 66: 0110 0000 0110 0110                      */
	{op_SUB_L_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 67: 0110 0000 0110 0111                      */
	{op_NEA_V_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 68: 0110 0000 0110 1000                      */
	{op_NEA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 69: 0110 0000 0110 1001                      */
	{op_NEA_B_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 6a: 0110 0000 0110 1010                      */
	{op_NEA_C_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 6b: 0110 0000 0110 1011                      */
	{op_NEA_D_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 6c: 0110 0000 0110 1100                      */
	{op_NEA_E_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 6d: 0110 0000 0110 1101                      */
	{op_NEA_H_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 6e: 0110 0000 0110 1110                      */
	{op_NEA_L_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 6f: 0110 0000 0110 1111                      */

	{op_SBB_V_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 70: 0110 0000 0111 0000                      */
	{op_SBB_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 71: 0110 0000 0111 0001                      */
	{op_SBB_B_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 72: 0110 0000 0111 0010                      */
	{op_SBB_C_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 73: 0110 0000 0111 0011                      */
	{op_SBB_D_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 74: 0110 0000 0111 0100                      */
	{op_SBB_E_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 75: 0110 0000 0111 0101                      */
	{op_SBB_H_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 76: 0110 0000 0111 0110                      */
	{op_SBB_L_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 77: 0110 0000 0111 0111                      */
	{op_EQA_V_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 78: 0110 0000 0111 1000                      */
	{op_EQA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 79: 0110 0000 0111 1001                      */
	{op_EQA_B_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 7a: 0110 0000 0111 1010                      */
	{op_EQA_C_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 7b: 0110 0000 0111 1011                      */
	{op_EQA_D_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 7c: 0110 0000 0111 1100                      */
	{op_EQA_E_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 7d: 0110 0000 0111 1101                      */
	{op_EQA_H_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 7e: 0110 0000 0111 1110                      */
	{op_EQA_L_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 7f: 0110 0000 0111 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 80: 0110 0000 1000 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 81: 0110 0000 1000 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 82: 0110 0000 1000 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 83: 0110 0000 1000 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 84: 0110 0000 1000 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 85: 0110 0000 1000 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 86: 0110 0000 1000 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 87: 0110 0000 1000 0111                      */
	{op_ANA_A_V,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 88: 0110 0000 1000 1000                      */
	{op_ANA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 89: 0110 0000 1000 1001                      */
	{op_ANA_A_B,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 8a: 0110 0000 1000 1010                      */
	{op_ANA_A_C,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 8b: 0110 0000 1000 1011                      */
	{op_ANA_A_D,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 8c: 0110 0000 1000 1100                      */
	{op_ANA_A_E,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 8d: 0110 0000 1000 1101                      */
	{op_ANA_A_H,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 8e: 0110 0000 1000 1110                      */
	{op_ANA_A_L,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 8f: 0110 0000 1000 1111                      */

	{op_XRA_A_V,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 90: 0110 0000 1001 0000                      */
	{op_XRA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 91: 0110 0000 1001 0001                      */
	{op_XRA_A_B,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 92: 0110 0000 1001 0010                      */
	{op_XRA_A_C,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 93: 0110 0000 1001 0011                      */
	{op_XRA_A_D,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 94: 0110 0000 1001 0100                      */
	{op_XRA_A_E,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 95: 0110 0000 1001 0101                      */
	{op_XRA_A_H,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 96: 0110 0000 1001 0110                      */
	{op_XRA_A_L,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 97: 0110 0000 1001 0111                      */
	{op_ORA_A_V,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 98: 0110 0000 1001 1000                      */
	{op_ORA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 99: 0110 0000 1001 1001                      */
	{op_ORA_A_B,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 9a: 0110 0000 1001 1010                      */
	{op_ORA_A_C,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 9b: 0110 0000 1001 1011                      */
	{op_ORA_A_D,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 9c: 0110 0000 1001 1100                      */
	{op_ORA_A_E,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 9d: 0110 0000 1001 1101                      */
	{op_ORA_A_H,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 9e: 0110 0000 1001 1110                      */
	{op_ORA_A_L,       2, 8, 8,(UPD_L0|UPD_L1)}, /* 9f: 0110 0000 1001 1111                      */

	{op_ADDNC_A_V,     2, 8, 8,(UPD_L0|UPD_L1)}, /* a0: 0110 0000 1010 0000                      */
	{op_ADDNC_A_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* a1: 0110 0000 1010 0001                      */
	{op_ADDNC_A_B,     2, 8, 8,(UPD_L0|UPD_L1)}, /* a2: 0110 0000 1010 0010                      */
	{op_ADDNC_A_C,     2, 8, 8,(UPD_L0|UPD_L1)}, /* a3: 0110 0000 1010 0011                      */
	{op_ADDNC_A_D,     2, 8, 8,(UPD_L0|UPD_L1)}, /* a4: 0110 0000 1010 0100                      */
	{op_ADDNC_A_E,     2, 8, 8,(UPD_L0|UPD_L1)}, /* a5: 0110 0000 1010 0101                      */
	{op_ADDNC_A_H,     2, 8, 8,(UPD_L0|UPD_L1)}, /* a6: 0110 0000 1010 0110                      */
	{op_ADDNC_A_L,     2, 8, 8,(UPD_L0|UPD_L1)}, /* a7: 0110 0000 1010 0111                      */
	{op_GTA_A_V,       2, 8, 8,(UPD_L0|UPD_L1)}, /* a8: 0110 0000 1010 1000                      */
	{op_GTA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* a9: 0110 0000 1010 1001                      */
	{op_GTA_A_B,       2, 8, 8,(UPD_L0|UPD_L1)}, /* aa: 0110 0000 1010 1010                      */
	{op_GTA_A_C,       2, 8, 8,(UPD_L0|UPD_L1)}, /* ab: 0110 0000 1010 1011                      */
	{op_GTA_A_D,       2, 8, 8,(UPD_L0|UPD_L1)}, /* ac: 0110 0000 1010 1100                      */
	{op_GTA_A_E,       2, 8, 8,(UPD_L0|UPD_L1)}, /* ad: 0110 0000 1010 1101                      */
	{op_GTA_A_H,       2, 8, 8,(UPD_L0|UPD_L1)}, /* ae: 0110 0000 1010 1110                      */
	{op_GTA_A_L,       2, 8, 8,(UPD_L0|UPD_L1)}, /* af: 0110 0000 1010 1111                      */

	{op_SUBNB_A_V,     2, 8, 8,(UPD_L0|UPD_L1)}, /* b0: 0110 0000 1011 0000                      */
	{op_SUBNB_A_A,     2, 8, 8,(UPD_L0|UPD_L1)}, /* b1: 0110 0000 1011 0001                      */
	{op_SUBNB_A_B,     2, 8, 8,(UPD_L0|UPD_L1)}, /* b2: 0110 0000 1011 0010                      */
	{op_SUBNB_A_C,     2, 8, 8,(UPD_L0|UPD_L1)}, /* b3: 0110 0000 1011 0011                      */
	{op_SUBNB_A_D,     2, 8, 8,(UPD_L0|UPD_L1)}, /* b4: 0110 0000 1011 0100                      */
	{op_SUBNB_A_E,     2, 8, 8,(UPD_L0|UPD_L1)}, /* b5: 0110 0000 1011 0101                      */
	{op_SUBNB_A_H,     2, 8, 8,(UPD_L0|UPD_L1)}, /* b6: 0110 0000 1011 0110                      */
	{op_SUBNB_A_L,     2, 8, 8,(UPD_L0|UPD_L1)}, /* b7: 0110 0000 1011 0111                      */
	{op_LTA_A_V,       2, 8, 8,(UPD_L0|UPD_L1)}, /* b8: 0110 0000 1011 1000                      */
	{op_LTA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* b9: 0110 0000 1011 1001                      */
	{op_LTA_A_B,       2, 8, 8,(UPD_L0|UPD_L1)}, /* ba: 0110 0000 1011 1010                      */
	{op_LTA_A_C,       2, 8, 8,(UPD_L0|UPD_L1)}, /* bb: 0110 0000 1011 1011                      */
	{op_LTA_A_D,       2, 8, 8,(UPD_L0|UPD_L1)}, /* bc: 0110 0000 1011 1100                      */
	{op_LTA_A_E,       2, 8, 8,(UPD_L0|UPD_L1)}, /* bd: 0110 0000 1011 1101                      */
	{op_LTA_A_H,       2, 8, 8,(UPD_L0|UPD_L1)}, /* be: 0110 0000 1011 1110                      */
	{op_LTA_A_L,       2, 8, 8,(UPD_L0|UPD_L1)}, /* bf: 0110 0000 1011 1111                      */

	{op_ADD_A_V,       2, 8, 8,(UPD_L0|UPD_L1)}, /* c0: 0110 0000 1100 0000                      */
	{op_ADD_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* c1: 0110 0000 1100 0001                      */
	{op_ADD_A_B,       2, 8, 8,(UPD_L0|UPD_L1)}, /* c2: 0110 0000 1100 0010                      */
	{op_ADD_A_C,       2, 8, 8,(UPD_L0|UPD_L1)}, /* c3: 0110 0000 1100 0011                      */
	{op_ADD_A_D,       2, 8, 8,(UPD_L0|UPD_L1)}, /* c4: 0110 0000 1100 0100                      */
	{op_ADD_A_E,       2, 8, 8,(UPD_L0|UPD_L1)}, /* c5: 0110 0000 1100 0101                      */
	{op_ADD_A_H,       2, 8, 8,(UPD_L0|UPD_L1)}, /* c6: 0110 0000 1100 0110                      */
	{op_ADD_A_L,       2, 8, 8,(UPD_L0|UPD_L1)}, /* c7: 0110 0000 1100 0111                      */
	{op_ONA_A_V,       2, 8, 8,(UPD_L0|UPD_L1)}, /* c8: 0110 0000 1100 1000                      */
	{op_ONA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* c9: 0110 0000 1100 1001                      */
	{op_ONA_A_B,       2, 8, 8,(UPD_L0|UPD_L1)}, /* ca: 0110 0000 1100 1010                      */
	{op_ONA_A_C,       2, 8, 8,(UPD_L0|UPD_L1)}, /* cb: 0110 0000 1100 1011                      */
	{op_ONA_A_D,       2, 8, 8,(UPD_L0|UPD_L1)}, /* cc: 0110 0000 1100 1100                      */
	{op_ONA_A_E,       2, 8, 8,(UPD_L0|UPD_L1)}, /* cd: 0110 0000 1100 1101                      */
	{op_ONA_A_H,       2, 8, 8,(UPD_L0|UPD_L1)}, /* ce: 0110 0000 1100 1110                      */
	{op_ONA_A_L,       2, 8, 8,(UPD_L0|UPD_L1)}, /* cf: 0110 0000 1100 1111                      */

	{op_ADC_A_V,       2, 8, 8,(UPD_L0|UPD_L1)}, /* d0: 0110 0000 1101 0000                      */
	{op_ADC_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* d1: 0110 0000 1101 0001                      */
	{op_ADC_A_B,       2, 8, 8,(UPD_L0|UPD_L1)}, /* d2: 0110 0000 1101 0010                      */
	{op_ADC_A_C,       2, 8, 8,(UPD_L0|UPD_L1)}, /* d3: 0110 0000 1101 0011                      */
	{op_ADC_A_D,       2, 8, 8,(UPD_L0|UPD_L1)}, /* d4: 0110 0000 1101 0100                      */
	{op_ADC_A_E,       2, 8, 8,(UPD_L0|UPD_L1)}, /* d5: 0110 0000 1101 0101                      */
	{op_ADC_A_H,       2, 8, 8,(UPD_L0|UPD_L1)}, /* d6: 0110 0000 1101 0110                      */
	{op_ADC_A_L,       2, 8, 8,(UPD_L0|UPD_L1)}, /* d7: 0110 0000 1101 0111                      */
	{op_OFFA_A_V,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d8: 0110 0000 1101 1000                      */
	{op_OFFA_A_A,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d9: 0110 0000 1101 1001                      */
	{op_OFFA_A_B,      2, 8, 8,(UPD_L0|UPD_L1)}, /* da: 0110 0000 1101 1010                      */
	{op_OFFA_A_C,      2, 8, 8,(UPD_L0|UPD_L1)}, /* db: 0110 0000 1101 1011                      */
	{op_OFFA_A_D,      2, 8, 8,(UPD_L0|UPD_L1)}, /* dc: 0110 0000 1101 1100                      */
	{op_OFFA_A_E,      2, 8, 8,(UPD_L0|UPD_L1)}, /* dd: 0110 0000 1101 1101                      */
	{op_OFFA_A_H,      2, 8, 8,(UPD_L0|UPD_L1)}, /* de: 0110 0000 1101 1110                      */
	{op_OFFA_A_L,      2, 8, 8,(UPD_L0|UPD_L1)}, /* df: 0110 0000 1101 1111                      */

	{op_SUB_A_V,       2, 8, 8,(UPD_L0|UPD_L1)}, /* e0: 0110 0000 1110 0000                      */
	{op_SUB_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* e1: 0110 0000 1110 0001                      */
	{op_SUB_A_B,       2, 8, 8,(UPD_L0|UPD_L1)}, /* e2: 0110 0000 1110 0010                      */
	{op_SUB_A_C,       2, 8, 8,(UPD_L0|UPD_L1)}, /* e3: 0110 0000 1110 0011                      */
	{op_SUB_A_D,       2, 8, 8,(UPD_L0|UPD_L1)}, /* e4: 0110 0000 1110 0100                      */
	{op_SUB_A_E,       2, 8, 8,(UPD_L0|UPD_L1)}, /* e5: 0110 0000 1110 0101                      */
	{op_SUB_A_H,       2, 8, 8,(UPD_L0|UPD_L1)}, /* e6: 0110 0000 1110 0110                      */
	{op_SUB_A_L,       2, 8, 8,(UPD_L0|UPD_L1)}, /* e7: 0110 0000 1110 0111                      */
	{op_NEA_A_V,       2, 8, 8,(UPD_L0|UPD_L1)}, /* e8: 0110 0000 1110 1000                      */
	{op_NEA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* e9: 0110 0000 1110 1001                      */
	{op_NEA_A_B,       2, 8, 8,(UPD_L0|UPD_L1)}, /* ea: 0110 0000 1110 1010                      */
	{op_NEA_A_C,       2, 8, 8,(UPD_L0|UPD_L1)}, /* eb: 0110 0000 1110 1011                      */
	{op_NEA_A_D,       2, 8, 8,(UPD_L0|UPD_L1)}, /* ec: 0110 0000 1110 1100                      */
	{op_NEA_A_E,       2, 8, 8,(UPD_L0|UPD_L1)}, /* ed: 0110 0000 1110 1101                      */
	{op_NEA_A_H,       2, 8, 8,(UPD_L0|UPD_L1)}, /* ee: 0110 0000 1110 1110                      */
	{op_NEA_A_L,       2, 8, 8,(UPD_L0|UPD_L1)}, /* ef: 0110 0000 1110 1111                      */

	{op_SBB_A_V,       2, 8, 8,(UPD_L0|UPD_L1)}, /* f0: 0110 0000 1111 0000                      */
	{op_SBB_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* f1: 0110 0000 1111 0001                      */
	{op_SBB_A_B,       2, 8, 8,(UPD_L0|UPD_L1)}, /* f2: 0110 0000 1111 0010                      */
	{op_SBB_A_C,       2, 8, 8,(UPD_L0|UPD_L1)}, /* f3: 0110 0000 1111 0011                      */
	{op_SBB_A_D,       2, 8, 8,(UPD_L0|UPD_L1)}, /* f4: 0110 0000 1111 0100                      */
	{op_SBB_A_E,       2, 8, 8,(UPD_L0|UPD_L1)}, /* f5: 0110 0000 1111 0101                      */
	{op_SBB_A_H,       2, 8, 8,(UPD_L0|UPD_L1)}, /* f6: 0110 0000 1111 0110                      */
	{op_SBB_A_L,       2, 8, 8,(UPD_L0|UPD_L1)}, /* f7: 0110 0000 1111 0111                      */
	{op_EQA_A_V,       2, 8, 8,(UPD_L0|UPD_L1)}, /* f8: 0110 0000 1111 1000                      */
	{op_EQA_A_A,       2, 8, 8,(UPD_L0|UPD_L1)}, /* f9: 0110 0000 1111 1001                      */
	{op_EQA_A_B,       2, 8, 8,(UPD_L0|UPD_L1)}, /* fa: 0110 0000 1111 1010                      */
	{op_EQA_A_C,       2, 8, 8,(UPD_L0|UPD_L1)}, /* fb: 0110 0000 1111 1011                      */
	{op_EQA_A_D,       2, 8, 8,(UPD_L0|UPD_L1)}, /* fc: 0110 0000 1111 1100                      */
	{op_EQA_A_E,       2, 8, 8,(UPD_L0|UPD_L1)}, /* fd: 0110 0000 1111 1101                      */
	{op_EQA_A_H,       2, 8, 8,(UPD_L0|UPD_L1)}, /* fe: 0110 0000 1111 1110                      */
	{op_EQA_A_L,       2, 8, 8,(UPD_L0|UPD_L1)}  /* ff: 0110 0000 1111 1111                      */
};

const upd_opcode_t g_op64[256] = {
	{op_MVI_PA_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 00: 0110 0100 0000 0000 xxxx xxxx            */
	{op_MVI_PB_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 01: 0110 0100 0000 0001 xxxx xxxx            */
	{op_MVI_PC_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 02: 0110 0100 0000 0010 xxxx xxxx            */
	{op_MVI_PD_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 03: 0110 0100 0000 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 04: 0110 0100 0000 0100 xxxx xxxx            */
	{op_MVI_PF_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 05: 0110 0100 0000 0101 xxxx xxxx            */
	{op_MVI_MKH_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 06: 0110 0100 0000 0110 xxxx xxxx            */
	{op_MVI_MKL_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 07: 0110 0100 0000 0111 xxxx xxxx            */
	{op_ANI_PA_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 08: 0110 0100 0000 1000 xxxx xxxx            */
	{op_ANI_PB_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 09: 0110 0100 0000 1001 xxxx xxxx            */
	{op_ANI_PC_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 0a: 0110 0100 0000 1010 xxxx xxxx            */
	{op_ANI_PD_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 0b: 0110 0100 0000 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 0c: 0110 0100 0000 1100 xxxx xxxx            */
	{op_ANI_PF_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 0d: 0110 0100 0000 1101 xxxx xxxx            */
	{op_ANI_MKH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 0e: 0110 0100 0000 1110 xxxx xxxx            */
	{op_ANI_MKL_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 0f: 0110 0100 0000 1111 xxxx xxxx            */

	{op_XRI_PA_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 10: 0110 0100 0001 0000 xxxx xxxx            */
	{op_XRI_PB_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 11: 0110 0100 0001 0001 xxxx xxxx            */
	{op_XRI_PC_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 12: 0110 0100 0001 0010 xxxx xxxx            */
	{op_XRI_PD_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 13: 0110 0100 0001 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 14: 0110 0100 0001 0100 xxxx xxxx            */
	{op_XRI_PF_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 15: 0110 0100 0001 0101 xxxx xxxx            */
	{op_XRI_MKH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 16: 0110 0100 0001 0110 xxxx xxxx            */
	{op_XRI_MKL_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 17: 0110 0100 0001 0111 xxxx xxxx            */
	{op_ORI_PA_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 18: 0110 0100 0001 1000 xxxx xxxx            */
	{op_ORI_PB_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 19: 0110 0100 0001 1001 xxxx xxxx            */
	{op_ORI_PC_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 1a: 0110 0100 0001 1010 xxxx xxxx            */
	{op_ORI_PD_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 1b: 0110 0100 0001 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 1c: 0110 0100 0001 1100 xxxx xxxx            */
	{op_ORI_PF_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 1d: 0110 0100 0001 1101 xxxx xxxx            */
	{op_ORI_MKH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 1e: 0110 0100 0001 1110 xxxx xxxx            */
	{op_ORI_MKL_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 1f: 0110 0100 0001 1111 xxxx xxxx            */

	{op_ADINC_PA_xx,   3,20,11,(UPD_L0|UPD_L1)}, /* 20: 0110 0100 0010 0000 xxxx xxxx            */
	{op_ADINC_PB_xx,   3,20,11,(UPD_L0|UPD_L1)}, /* 21: 0110 0100 0010 0001 xxxx xxxx            */
	{op_ADINC_PC_xx,   3,20,11,(UPD_L0|UPD_L1)}, /* 22: 0110 0100 0010 0010 xxxx xxxx            */
	{op_ADINC_PD_xx,   3,20,11,(UPD_L0|UPD_L1)}, /* 23: 0110 0100 0010 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 24: 0110 0100 0010 0100 xxxx xxxx            */
	{op_ADINC_PF_xx,   3,20,11,(UPD_L0|UPD_L1)}, /* 25: 0110 0100 0010 0101 xxxx xxxx            */
	{op_ADINC_MKH_xx,  3,20,11,(UPD_L0|UPD_L1)}, /* 26: 0110 0100 0010 0110 xxxx xxxx            */
	{op_ADINC_MKL_xx,  3,20,11,(UPD_L0|UPD_L1)}, /* 27: 0110 0100 0010 0111 xxxx xxxx            */
	{op_GTI_PA_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 28: 0110 0100 0010 1000 xxxx xxxx            */
	{op_GTI_PB_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 29: 0110 0100 0010 1001 xxxx xxxx            */
	{op_GTI_PC_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 2a: 0110 0100 0010 1010 xxxx xxxx            */
	{op_GTI_PD_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 2b: 0110 0100 0010 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 2c: 0110 0100 0010 1100 xxxx xxxx            */
	{op_GTI_PF_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 2d: 0110 0100 0010 1101 xxxx xxxx            */
	{op_GTI_MKH_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 2e: 0110 0100 0010 1110 xxxx xxxx            */
	{op_GTI_MKL_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 2f: 0110 0100 0010 1111 xxxx xxxx            */

	{op_SUINB_PA_xx,   3,20,11,(UPD_L0|UPD_L1)}, /* 30: 0110 0100 0011 0000 xxxx xxxx            */
	{op_SUINB_PB_xx,   3,20,11,(UPD_L0|UPD_L1)}, /* 31: 0110 0100 0011 0001 xxxx xxxx            */
	{op_SUINB_PC_xx,   3,20,11,(UPD_L0|UPD_L1)}, /* 32: 0110 0100 0011 0010 xxxx xxxx            */
	{op_SUINB_PD_xx,   3,20,11,(UPD_L0|UPD_L1)}, /* 33: 0110 0100 0011 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 34: 0110 0100 0011 0100 xxxx xxxx            */
	{op_SUINB_PF_xx,   3,20,11,(UPD_L0|UPD_L1)}, /* 35: 0110 0100 0011 0101 xxxx xxxx            */
	{op_SUINB_MKH_xx,  3,20,11,(UPD_L0|UPD_L1)}, /* 36: 0110 0100 0011 0110 xxxx xxxx            */
	{op_SUINB_MKL_xx,  3,20,11,(UPD_L0|UPD_L1)}, /* 37: 0110 0100 0011 0111 xxxx xxxx            */
	{op_LTI_PA_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 38: 0110 0100 0011 1000 xxxx xxxx            */
	{op_LTI_PB_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 39: 0110 0100 0011 1001 xxxx xxxx            */
	{op_LTI_PC_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 3a: 0110 0100 0011 1010 xxxx xxxx            */
	{op_LTI_PD_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 3b: 0110 0100 0011 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 3c: 0110 0100 0011 1100 xxxx xxxx            */
	{op_LTI_PF_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 3d: 0110 0100 0011 1101 xxxx xxxx            */
	{op_LTI_MKH_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 3e: 0110 0100 0011 1110 xxxx xxxx            */
	{op_LTI_MKL_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 3f: 0110 0100 0011 1111 xxxx xxxx            */

	{op_ADI_PA_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 40: 0110 0100 0100 0000 xxxx xxxx            */
	{op_ADI_PB_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 41: 0110 0100 0100 0001 xxxx xxxx            */
	{op_ADI_PC_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 42: 0110 0100 0100 0010 xxxx xxxx            */
	{op_ADI_PD_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 43: 0110 0100 0100 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 44: 0110 0100 0100 0100 xxxx xxxx            */
	{op_ADI_PF_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 45: 0110 0100 0100 0101 xxxx xxxx            */
	{op_ADI_MKH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 46: 0110 0100 0100 0110 xxxx xxxx            */
	{op_ADI_MKL_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 47: 0110 0100 0100 0111 xxxx xxxx            */
	{op_ONI_PA_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 48: 0110 0100 0100 1000 xxxx xxxx            */
	{op_ONI_PB_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 49: 0110 0100 0100 1001 xxxx xxxx            */
	{op_ONI_PC_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 4a: 0110 0100 0100 1010 xxxx xxxx            */
	{op_ONI_PD_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 4b: 0110 0100 0100 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 4c: 0110 0100 0100 1100 xxxx xxxx            */
	{op_ONI_PF_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 4d: 0110 0100 0100 1101 xxxx xxxx            */
	{op_ONI_MKH_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 4e: 0110 0100 0100 1110 xxxx xxxx            */
	{op_ONI_MKL_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 4f: 0110 0100 0100 1111 xxxx xxxx            */

	{op_ACI_PA_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 50: 0110 0100 0101 0000 xxxx xxxx            */
	{op_ACI_PB_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 51: 0110 0100 0101 0001 xxxx xxxx            */
	{op_ACI_PC_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 52: 0110 0100 0101 0010 xxxx xxxx            */
	{op_ACI_PD_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 53: 0110 0100 0101 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 54: 0110 0100 0101 0100 xxxx xxxx            */
	{op_ACI_PF_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 55: 0110 0100 0101 0101 xxxx xxxx            */
	{op_ACI_MKH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 56: 0110 0100 0101 0110 xxxx xxxx            */
	{op_ACI_MKL_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 57: 0110 0100 0101 0111 xxxx xxxx            */
	{op_OFFI_PA_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 58: 0110 0100 0101 1000 xxxx xxxx            */
	{op_OFFI_PB_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 59: 0110 0100 0101 1001 xxxx xxxx            */
	{op_OFFI_PC_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 5a: 0110 0100 0101 1010 xxxx xxxx            */
	{op_OFFI_PD_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 5b: 0110 0100 0101 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 5c: 0110 0100 0101 1100 xxxx xxxx            */
	{op_OFFI_PF_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 5d: 0110 0100 0101 1101 xxxx xxxx            */
	{op_OFFI_MKH_xx,   3,14,11,(UPD_L0|UPD_L1)}, /* 5e: 0110 0100 0101 1110 xxxx xxxx            */
	{op_OFFI_MKL_xx,   3,14,11,(UPD_L0|UPD_L1)}, /* 5f: 0110 0100 0101 1111 xxxx xxxx            */

	{op_SUI_PA_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 60: 0110 0100 0110 0000 xxxx xxxx            */
	{op_SUI_PB_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 61: 0110 0100 0110 0001 xxxx xxxx            */
	{op_SUI_PC_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 62: 0110 0100 0110 0010 xxxx xxxx            */
	{op_SUI_PD_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 63: 0110 0100 0110 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 64: 0110 0100 0110 0100 xxxx xxxx            */
	{op_SUI_PF_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 65: 0110 0100 0110 0101 xxxx xxxx            */
	{op_SUI_MKH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 66: 0110 0100 0110 0110 xxxx xxxx            */
	{op_SUI_MKL_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 67: 0110 0100 0110 0111 xxxx xxxx            */
	{op_NEI_PA_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 68: 0110 0100 0110 1000 xxxx xxxx            */
	{op_NEI_PB_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 69: 0110 0100 0110 1001 xxxx xxxx            */
	{op_NEI_PC_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 6a: 0110 0100 0110 1010 xxxx xxxx            */
	{op_NEI_PD_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 6b: 0110 0100 0110 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 6c: 0110 0100 0110 1100 xxxx xxxx            */
	{op_NEI_PF_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 6d: 0110 0100 0110 1101 xxxx xxxx            */
	{op_NEI_MKH_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 6e: 0110 0100 0110 1110 xxxx xxxx            */
	{op_NEI_MKL_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 6f: 0110 0100 0110 1111 xxxx xxxx            */

	{op_SBI_PA_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 70: 0110 0100 0111 0000 xxxx xxxx            */
	{op_SBI_PB_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 71: 0110 0100 0111 0001 xxxx xxxx            */
	{op_SBI_PC_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 72: 0110 0100 0111 0010 xxxx xxxx            */
	{op_SBI_PD_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 73: 0110 0100 0111 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 74: 0110 0100 0111 0100 xxxx xxxx            */
	{op_SBI_PF_xx,     3,20,11,(UPD_L0|UPD_L1)}, /* 75: 0110 0100 0111 0101 xxxx xxxx            */
	{op_SBI_MKH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 76: 0110 0100 0111 0110 xxxx xxxx            */
	{op_SBI_MKL_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 77: 0110 0100 0111 0111 xxxx xxxx            */
	{op_EQI_PA_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 78: 0110 0100 0111 1000 xxxx xxxx            */
	{op_EQI_PB_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 79: 0110 0100 0111 1001 xxxx xxxx            */
	{op_EQI_PC_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 7a: 0110 0100 0111 1010 xxxx xxxx            */
	{op_EQI_PD_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 7b: 0110 0100 0111 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 7c: 0110 0100 0111 1100 xxxx xxxx            */
	{op_EQI_PF_xx,     3,14,11,(UPD_L0|UPD_L1)}, /* 7d: 0110 0100 0111 1101 xxxx xxxx            */
	{op_EQI_MKH_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 7e: 0110 0100 0111 1110 xxxx xxxx            */
	{op_EQI_MKL_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 7f: 0110 0100 0111 1111 xxxx xxxx            */

	{op_MVI_ANM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 80: 0110 0100 1000 0000 xxxx xxxx            */
	{op_MVI_SMH_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 81: 0110 0100 1000 0001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 82: 0110 0100 1000 0010 xxxx xxxx            */
	{op_MVI_EOM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 83: 0110 0100 1000 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 84: 0110 0100 1000 0100 xxxx xxxx            */
	{op_MVI_TMM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* 85: 0110 0100 1000 0101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 86: 0110 0100 1000 0110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 87: 0110 0100 1000 0111 xxxx xxxx            */
	{op_ANI_ANM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 88: 0110 0100 1000 1000 xxxx xxxx            */
	{op_ANI_SMH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 89: 0110 0100 1000 1001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 8a: 0110 0100 1000 1010 xxxx xxxx            */
	{op_ANI_EOM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 8b: 0110 0100 1000 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 8c: 0110 0100 1000 1100 xxxx xxxx            */
	{op_ANI_TMM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 8d: 0110 0100 1000 1101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 8e: 0110 0100 1000 1110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 8f: 0110 0100 1000 1111 xxxx xxxx            */

	{op_XRI_ANM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 90: 0110 0100 1001 0000 xxxx xxxx            */
	{op_XRI_SMH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 91: 0110 0100 1001 0001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 92: 0110 0100 1001 0010 xxxx xxxx            */
	{op_XRI_EOM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 93: 0110 0100 1001 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 94: 0110 0100 1001 0100 xxxx xxxx            */
	{op_XRI_TMM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 95: 0110 0100 1001 0101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 96: 0110 0100 1001 0110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 97: 0110 0100 1001 0111 xxxx xxxx            */
	{op_ORI_ANM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 98: 0110 0100 1001 1000 xxxx xxxx            */
	{op_ORI_SMH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 99: 0110 0100 1001 1001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 9a: 0110 0100 1001 1010 xxxx xxxx            */
	{op_ORI_EOM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 9b: 0110 0100 1001 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 9c: 0110 0100 1001 1100 xxxx xxxx            */
	{op_ORI_TMM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* 9d: 0110 0100 1001 1101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 9e: 0110 0100 1001 1110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* 9f: 0110 0100 1001 1111 xxxx xxxx            */

	{op_ADINC_ANM_xx,  3,20,11,(UPD_L0|UPD_L1)}, /* a0: 0110 0100 1010 0000 xxxx xxxx            */
	{op_ADINC_SMH_xx,  3,20,11,(UPD_L0|UPD_L1)}, /* a1: 0110 0100 1010 0001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* a2: 0110 0100 1010 0010 xxxx xxxx            */
	{op_ADINC_EOM_xx,  3,20,11,(UPD_L0|UPD_L1)}, /* a3: 0110 0100 1010 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* a4: 0110 0100 1010 0100 xxxx xxxx            */
	{op_ADINC_TMM_xx,  3,20,11,(UPD_L0|UPD_L1)}, /* a5: 0110 0100 1010 0101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* a6: 0110 0100 1010 0110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* a7: 0110 0100 1010 0111 xxxx xxxx            */
	{op_GTI_ANM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* a8: 0110 0100 1010 1000 xxxx xxxx            */
	{op_GTI_SMH_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* a9: 0110 0100 1010 1001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* aa: 0110 0100 1010 1010 xxxx xxxx            */
	{op_GTI_EOM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* ab: 0110 0100 1010 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* ac: 0110 0100 1010 1100 xxxx xxxx            */
	{op_GTI_TMM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* ad: 0110 0100 1010 1101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* ae: 0110 0100 1010 1110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* af: 0110 0100 1010 1111 xxxx xxxx            */

	{op_SUINB_ANM_xx,  3,20,11,(UPD_L0|UPD_L1)}, /* b0: 0110 0100 1011 0000 xxxx xxxx            */
	{op_SUINB_SMH_xx,  3,20,11,(UPD_L0|UPD_L1)}, /* b1: 0110 0100 1011 0001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* b2: 0110 0100 1011 0010 xxxx xxxx            */
	{op_SUINB_EOM_xx,  3,20,11,(UPD_L0|UPD_L1)}, /* b3: 0110 0100 1011 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* b4: 0110 0100 1011 0100 xxxx xxxx            */
	{op_SUINB_TMM_xx,  3,20,11,(UPD_L0|UPD_L1)}, /* b5: 0110 0100 1011 0101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* b6: 0110 0100 1011 0110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* b7: 0110 0100 1011 0111 xxxx xxxx            */
	{op_LTI_ANM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* b8: 0110 0100 1011 1000 xxxx xxxx            */
	{op_LTI_SMH_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* b9: 0110 0100 1011 1001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* ba: 0110 0100 1011 1010 xxxx xxxx            */
	{op_LTI_EOM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* bb: 0110 0100 1011 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* bc: 0110 0100 1011 1100 xxxx xxxx            */
	{op_LTI_TMM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* bd: 0110 0100 1011 1101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* be: 0110 0100 1011 1110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* bf: 0110 0100 1011 1111 xxxx xxxx            */

	{op_ADI_ANM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* c0: 0110 0100 1100 0000 xxxx xxxx            */
	{op_ADI_SMH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* c1: 0110 0100 1100 0001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* c2: 0110 0100 1100 0010 xxxx xxxx            */
	{op_ADI_EOM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* c3: 0110 0100 1100 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* c4: 0110 0100 1100 0100 xxxx xxxx            */
	{op_ADI_TMM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* c5: 0110 0100 1100 0101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* c6: 0110 0100 1100 0110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* c7: 0110 0100 1100 0111 xxxx xxxx            */
	{op_ONI_ANM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* c8: 0110 0100 1100 1000 xxxx xxxx            */
	{op_ONI_SMH_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* c9: 0110 0100 1100 1001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* ca: 0110 0100 1100 1010 xxxx xxxx            */
	{op_ONI_EOM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* cb: 0110 0100 1100 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* cc: 0110 0100 1100 1100 xxxx xxxx            */
	{op_ONI_TMM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* cd: 0110 0100 1100 1101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* ce: 0110 0100 1100 1110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* cf: 0110 0100 1100 1111 xxxx xxxx            */

	{op_ACI_ANM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* d0: 0110 0100 1101 0000 xxxx xxxx            */
	{op_ACI_SMH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* d1: 0110 0100 1101 0001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* d2: 0110 0100 1101 0010 xxxx xxxx            */
	{op_ACI_EOM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* d3: 0110 0100 1101 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* d4: 0110 0100 1101 0100 xxxx xxxx            */
	{op_ACI_TMM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* d5: 0110 0100 1101 0101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* d6: 0110 0100 1101 0110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* d7: 0110 0100 1101 0111 xxxx xxxx            */
	{op_OFFI_ANM_xx,   3,14,11,(UPD_L0|UPD_L1)}, /* d8: 0110 0100 1101 1000 xxxx xxxx            */
	{op_OFFI_SMH_xx,   3,14,11,(UPD_L0|UPD_L1)}, /* d9: 0110 0100 1101 1001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* da: 0110 0100 1101 1010 xxxx xxxx            */
	{op_OFFI_EOM_xx,   3,14,11,(UPD_L0|UPD_L1)}, /* db: 0110 0100 1101 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* dc: 0110 0100 1101 1100 xxxx xxxx            */
	{op_OFFI_TMM_xx,   3,14,11,(UPD_L0|UPD_L1)}, /* dd: 0110 0100 1101 1101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* de: 0110 0100 1101 1110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* df: 0110 0100 1101 1111 xxxx xxxx            */

	{op_SUI_ANM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* e0: 0110 0100 1110 0000 xxxx xxxx            */
	{op_SUI_SMH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* e1: 0110 0100 1110 0001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* e2: 0110 0100 1110 0010 xxxx xxxx            */
	{op_SUI_EOM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* e3: 0110 0100 1110 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* e4: 0110 0100 1110 0100 xxxx xxxx            */
	{op_SUI_TMM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* e5: 0110 0100 1110 0101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* e6: 0110 0100 1110 0110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* e7: 0110 0100 1110 0111 xxxx xxxx            */
	{op_NEI_ANM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* e8: 0110 0100 1110 1000 xxxx xxxx            */
	{op_NEI_SMH_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* e9: 0110 0100 1110 1001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* ea: 0110 0100 1110 1010 xxxx xxxx            */
	{op_NEI_EOM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* eb: 0110 0100 1110 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* ec: 0110 0100 1110 1100 xxxx xxxx            */
	{op_NEI_TMM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* ed: 0110 0100 1110 1101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* ee: 0110 0100 1110 1110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* ef: 0110 0100 1110 1111 xxxx xxxx            */

	{op_SBI_ANM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* f0: 0110 0100 1111 0000 xxxx xxxx            */
	{op_SBI_SMH_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* f1: 0110 0100 1111 0001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* f2: 0110 0100 1111 0010 xxxx xxxx            */
	{op_SBI_EOM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* f3: 0110 0100 1111 0011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* f4: 0110 0100 1111 0100 xxxx xxxx            */
	{op_SBI_TMM_xx,    3,20,11,(UPD_L0|UPD_L1)}, /* f5: 0110 0100 1111 0101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* f6: 0110 0100 1111 0110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* f7: 0110 0100 1111 0111 xxxx xxxx            */
	{op_EQI_ANM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* f8: 0110 0100 1111 1000 xxxx xxxx            */
	{op_EQI_SMH_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* f9: 0110 0100 1111 1001 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* fa: 0110 0100 1111 1010 xxxx xxxx            */
	{op_EQI_EOM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* fb: 0110 0100 1111 1011 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* fc: 0110 0100 1111 1100 xxxx xxxx            */
	{op_EQI_TMM_xx,    3,14,11,(UPD_L0|UPD_L1)}, /* fd: 0110 0100 1111 1101 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}, /* fe: 0110 0100 1111 1110 xxxx xxxx            */
	{op_illegal2,      3,11,11,(UPD_L0|UPD_L1)}  /* ff: 0110 0100 1111 1111 xxxx xxxx            */
};

const upd_opcode_t g_op70[256] = {
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 00: 0111 0000 0000 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 01: 0111 0000 0000 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 02: 0111 0000 0000 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 03: 0111 0000 0000 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 04: 0111 0000 0000 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 05: 0111 0000 0000 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 06: 0111 0000 0000 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 07: 0111 0000 0000 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 08: 0111 0000 0000 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 09: 0111 0000 0000 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0a: 0111 0000 0000 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0b: 0111 0000 0000 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0c: 0111 0000 0000 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 0d: 0111 0000 0000 1101                      */
	{op_SSPD_w,        4,20,14,(UPD_L0|UPD_L1)}, /* 0e: 0111 0000 0000 1110 llll llll hhhh hhhh  */
	{op_LSPD_w,        4,20,14,(UPD_L0|UPD_L1)}, /* 0f: 0111 0000 0000 1111 llll llll hhhh hhhh  */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 10: 0111 0000 0001 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 11: 0111 0000 0001 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 12: 0111 0000 0001 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 13: 0111 0000 0001 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 14: 0111 0000 0001 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 15: 0111 0000 0001 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 16: 0111 0000 0001 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 17: 0111 0000 0001 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 18: 0111 0000 0001 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 19: 0111 0000 0001 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1a: 0111 0000 0001 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1b: 0111 0000 0001 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1c: 0111 0000 0001 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 1d: 0111 0000 0001 1101                      */
	{op_SBCD_w,        4,20,14,(UPD_L0|UPD_L1)}, /* 1e: 0111 0000 0001 1110 llll llll hhhh hhhh  */
	{op_LBCD_w,        4,20,14,(UPD_L0|UPD_L1)}, /* 1f: 0111 0000 0001 1111 llll llll hhhh hhhh  */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 20: 0111 0000 0010 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 21: 0111 0000 0010 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 22: 0111 0000 0010 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 23: 0111 0000 0010 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 24: 0111 0000 0010 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 25: 0111 0000 0010 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 26: 0111 0000 0010 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 27: 0111 0000 0010 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 28: 0111 0000 0010 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 29: 0111 0000 0010 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2a: 0111 0000 0010 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2b: 0111 0000 0010 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2c: 0111 0000 0010 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 2d: 0111 0000 0010 1101                      */
	{op_SDED_w,        4,20,14,(UPD_L0|UPD_L1)}, /* 2e: 0111 0000 0010 1110 llll llll hhhh hhhh  */
	{op_LDED_w,        4,20,14,(UPD_L0|UPD_L1)}, /* 2f: 0111 0000 0010 1111 llll llll hhhh hhhh  */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 30: 0111 0000 0011 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 31: 0111 0000 0011 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 32: 0111 0000 0011 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 33: 0111 0000 0011 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 34: 0111 0000 0011 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 35: 0111 0000 0011 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 36: 0111 0000 0011 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 37: 0111 0000 0011 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 38: 0111 0000 0011 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 39: 0111 0000 0011 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3a: 0111 0000 0011 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3b: 0111 0000 0011 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3c: 0111 0000 0011 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 3d: 0111 0000 0011 1101                      */
	{op_SHLD_w,        4,20,14,(UPD_L0|UPD_L1)}, /* 3e: 0111 0000 0011 1110 llll llll hhhh hhhh  */
	{op_LHLD_w,        4,20,14,(UPD_L0|UPD_L1)}, /* 3f: 0111 0000 0011 1111 llll llll hhhh hhhh  */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 40: 0111 0000 0100 0000                      */
	{op_EADD_EA_A,     2,11, 8,(UPD_L0|UPD_L1)}, /* 41: 0111 0000 0100 0001                      */
	{op_EADD_EA_B,     2,11, 8,(UPD_L0|UPD_L1)}, /* 42: 0111 0000 0100 0010                      */
	{op_EADD_EA_C,     2,11, 8,(UPD_L0|UPD_L1)}, /* 43: 0111 0000 0100 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 44: 0111 0000 0100 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 45: 0111 0000 0100 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 46: 0111 0000 0100 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 47: 0111 0000 0100 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 48: 0111 0000 0100 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 49: 0111 0000 0100 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4a: 0111 0000 0100 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4b: 0111 0000 0100 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4c: 0111 0000 0100 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4d: 0111 0000 0100 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4e: 0111 0000 0100 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 4f: 0111 0000 0100 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 50: 0111 0000 0101 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 51: 0111 0000 0101 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 52: 0111 0000 0101 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 53: 0111 0000 0101 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 54: 0111 0000 0101 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 55: 0111 0000 0101 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 56: 0111 0000 0101 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 57: 0111 0000 0101 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 58: 0111 0000 0101 1000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 59: 0111 0000 0101 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5a: 0111 0000 0101 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5b: 0111 0000 0101 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5c: 0111 0000 0101 1100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5d: 0111 0000 0101 1101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5e: 0111 0000 0101 1110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 5f: 0111 0000 0101 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 60: 0111 0000 0110 0000                      */
	{op_ESUB_EA_A,     2,11, 8,(UPD_L0|UPD_L1)}, /* 61: 0111 0000 0110 0001                      */
	{op_ESUB_EA_B,     2,11, 8,(UPD_L0|UPD_L1)}, /* 62: 0111 0000 0110 0010                      */
	{op_ESUB_EA_C,     2,11, 8,(UPD_L0|UPD_L1)}, /* 63: 0111 0000 0110 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 64: 0111 0000 0110 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 65: 0111 0000 0110 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 66: 0111 0000 0110 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 67: 0111 0000 0110 0111                      */
	{op_MOV_V_w,       4,17,14,(UPD_L0|UPD_L1)}, /* 68: 0111 0000 0110 1000 llll llll hhhh hhhh  */
	{op_MOV_A_w,       4,17,14,(UPD_L0|UPD_L1)}, /* 69: 0111 0000 0110 1001 llll llll hhhh hhhh  */
	{op_MOV_B_w,       4,17,14,(UPD_L0|UPD_L1)}, /* 6a: 0111 0000 0110 1010 llll llll hhhh hhhh  */
	{op_MOV_C_w,       4,17,14,(UPD_L0|UPD_L1)}, /* 6b: 0111 0000 0110 1011 llll llll hhhh hhhh  */
	{op_MOV_D_w,       4,17,14,(UPD_L0|UPD_L1)}, /* 6c: 0111 0000 0110 1100 llll llll hhhh hhhh  */
	{op_MOV_E_w,       4,17,14,(UPD_L0|UPD_L1)}, /* 6d: 0111 0000 0110 1101 llll llll hhhh hhhh  */
	{op_MOV_H_w,       4,17,14,(UPD_L0|UPD_L1)}, /* 6e: 0111 0000 0110 1110 llll llll hhhh hhhh  */
	{op_MOV_L_w,       4,17,14,(UPD_L0|UPD_L1)}, /* 6f: 0111 0000 0110 1111 llll llll hhhh hhhh  */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 70: 0111 0000 0111 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 71: 0111 0000 0111 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 72: 0111 0000 0111 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 73: 0111 0000 0111 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 74: 0111 0000 0111 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 75: 0111 0000 0111 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 76: 0111 0000 0111 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 77: 0111 0000 0111 0111                      */
	{op_MOV_w_V,       4,17,14,(UPD_L0|UPD_L1)}, /* 78: 0111 0000 0111 1000 llll llll hhhh hhhh  */
	{op_MOV_w_A,       4,17,14,(UPD_L0|UPD_L1)}, /* 79: 0111 0000 0111 1001 llll llll hhhh hhhh  */
	{op_MOV_w_B,       4,17,14,(UPD_L0|UPD_L1)}, /* 7a: 0111 0000 0111 1010 llll llll hhhh hhhh  */
	{op_MOV_w_C,       4,17,14,(UPD_L0|UPD_L1)}, /* 7b: 0111 0000 0111 1011 llll llll hhhh hhhh  */
	{op_MOV_w_D,       4,17,14,(UPD_L0|UPD_L1)}, /* 7c: 0111 0000 0111 1100 llll llll hhhh hhhh  */
	{op_MOV_w_E,       4,17,14,(UPD_L0|UPD_L1)}, /* 7d: 0111 0000 0111 1101 llll llll hhhh hhhh  */
	{op_MOV_w_H,       4,17,14,(UPD_L0|UPD_L1)}, /* 7e: 0111 0000 0111 1110 llll llll hhhh hhhh  */
	{op_MOV_w_L,       4,17,14,(UPD_L0|UPD_L1)}, /* 7f: 0111 0000 0111 1111 llll llll hhhh hhhh  */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 80: 0111 0000 1000 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 81: 0111 0000 1000 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 82: 0111 0000 1000 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 83: 0111 0000 1000 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 84: 0111 0000 1000 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 85: 0111 0000 1000 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 86: 0111 0000 1000 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 87: 0111 0000 1000 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 88: 0111 0000 1000 1000                      */
	{op_ANAX_B,        2,11, 8,(UPD_L0|UPD_L1)}, /* 89: 0111 0000 1000 1001                      */
	{op_ANAX_D,        2,11, 8,(UPD_L0|UPD_L1)}, /* 8a: 0111 0000 1000 1010                      */
	{op_ANAX_H,        2,11, 8,(UPD_L0|UPD_L1)}, /* 8b: 0111 0000 1000 1011                      */
	{op_ANAX_Dp,       2,11, 8,(UPD_L0|UPD_L1)}, /* 8c: 0111 0000 1000 1100                      */
	{op_ANAX_Hp,       2,11, 8,(UPD_L0|UPD_L1)}, /* 8d: 0111 0000 1000 1101                      */
	{op_ANAX_Dm,       2,11, 8,(UPD_L0|UPD_L1)}, /* 8e: 0111 0000 1000 1110                      */
	{op_ANAX_Hm,       2,11, 8,(UPD_L0|UPD_L1)}, /* 8f: 0111 0000 1000 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 90: 0111 0000 1001 0000                      */
	{op_XRAX_B,        2,11, 8,(UPD_L0|UPD_L1)}, /* 91: 0111 0000 1001 0001                      */
	{op_XRAX_D,        2,11, 8,(UPD_L0|UPD_L1)}, /* 92: 0111 0000 1001 0010                      */
	{op_XRAX_H,        2,11, 8,(UPD_L0|UPD_L1)}, /* 93: 0111 0000 1001 0011                      */
	{op_XRAX_Dp,       2,11, 8,(UPD_L0|UPD_L1)}, /* 94: 0111 0000 1001 0100                      */
	{op_XRAX_Hp,       2,11, 8,(UPD_L0|UPD_L1)}, /* 95: 0111 0000 1001 0101                      */
	{op_XRAX_Dm,       2,11, 8,(UPD_L0|UPD_L1)}, /* 96: 0111 0000 1001 0110                      */
	{op_XRAX_Hm,       2,11, 8,(UPD_L0|UPD_L1)}, /* 97: 0111 0000 1001 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 98: 0111 0000 1001 1000                      */
	{op_ORAX_B,        2,11, 8,(UPD_L0|UPD_L1)}, /* 99: 0111 0000 1001 1001                      */
	{op_ORAX_D,        2,11, 8,(UPD_L0|UPD_L1)}, /* 9a: 0111 0000 1001 1010                      */
	{op_ORAX_H,        2,11, 8,(UPD_L0|UPD_L1)}, /* 9b: 0111 0000 1001 1011                      */
	{op_ORAX_Dp,       2,11, 8,(UPD_L0|UPD_L1)}, /* 9c: 0111 0000 1001 1100                      */
	{op_ORAX_Hp,       2,11, 8,(UPD_L0|UPD_L1)}, /* 9d: 0111 0000 1001 1101                      */
	{op_ORAX_Dm,       2,11, 8,(UPD_L0|UPD_L1)}, /* 9e: 0111 0000 1001 1110                      */
	{op_ORAX_Hm,       2,11, 8,(UPD_L0|UPD_L1)}, /* 9f: 0111 0000 1001 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a0: 0111 0000 1010 0000                      */
	{op_ADDNCX_B,      2,11, 8,(UPD_L0|UPD_L1)}, /* a1: 0111 0000 1010 0001                      */
	{op_ADDNCX_D,      2,11, 8,(UPD_L0|UPD_L1)}, /* a2: 0111 0000 1010 0010                      */
	{op_ADDNCX_H,      2,11, 8,(UPD_L0|UPD_L1)}, /* a3: 0111 0000 1010 0011                      */
	{op_ADDNCX_Dp,     2,11, 8,(UPD_L0|UPD_L1)}, /* a4: 0111 0000 1010 0100                      */
	{op_ADDNCX_Hp,     2,11, 8,(UPD_L0|UPD_L1)}, /* a5: 0111 0000 1010 0101                      */
	{op_ADDNCX_Dm,     2,11, 8,(UPD_L0|UPD_L1)}, /* a6: 0111 0000 1010 0110                      */
	{op_ADDNCX_Hm,     2,11, 8,(UPD_L0|UPD_L1)}, /* a7: 0111 0000 1010 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a8: 0111 0000 1010 1000                      */
	{op_GTAX_B,        2,11, 8,(UPD_L0|UPD_L1)}, /* a9: 0111 0000 1010 1001                      */
	{op_GTAX_D,        2,11, 8,(UPD_L0|UPD_L1)}, /* aa: 0111 0000 1010 1010                      */
	{op_GTAX_H,        2,11, 8,(UPD_L0|UPD_L1)}, /* ab: 0111 0000 1010 1011                      */
	{op_GTAX_Dp,       2,11, 8,(UPD_L0|UPD_L1)}, /* ac: 0111 0000 1010 1100                      */
	{op_GTAX_Hp,       2,11, 8,(UPD_L0|UPD_L1)}, /* ad: 0111 0000 1010 1101                      */
	{op_GTAX_Dm,       2,11, 8,(UPD_L0|UPD_L1)}, /* ae: 0111 0000 1010 1110                      */
	{op_GTAX_Hm,       2,11, 8,(UPD_L0|UPD_L1)}, /* af: 0111 0000 1010 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b0: 0111 0000 1011 0000                      */
	{op_SUBNBX_B,      2,11, 8,(UPD_L0|UPD_L1)}, /* b1: 0111 0000 1011 0001                      */
	{op_SUBNBX_D,      2,11, 8,(UPD_L0|UPD_L1)}, /* b2: 0111 0000 1011 0010                      */
	{op_SUBNBX_H,      2,11, 8,(UPD_L0|UPD_L1)}, /* b3: 0111 0000 1011 0011                      */
	{op_SUBNBX_Dp,     2,11, 8,(UPD_L0|UPD_L1)}, /* b4: 0111 0000 1011 0100                      */
	{op_SUBNBX_Hp,     2,11, 8,(UPD_L0|UPD_L1)}, /* b5: 0111 0000 1011 0101                      */
	{op_SUBNBX_Dm,     2,11, 8,(UPD_L0|UPD_L1)}, /* b6: 0111 0000 1011 0110                      */
	{op_SUBNBX_Hm,     2,11, 8,(UPD_L0|UPD_L1)}, /* b7: 0111 0000 1011 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b8: 0111 0000 1011 1000                      */
	{op_LTAX_B,        2,11, 8,(UPD_L0|UPD_L1)}, /* b9: 0111 0000 1011 1001                      */
	{op_LTAX_D,        2,11, 8,(UPD_L0|UPD_L1)}, /* ba: 0111 0000 1011 1010                      */
	{op_LTAX_H,        2,11, 8,(UPD_L0|UPD_L1)}, /* bb: 0111 0000 1011 1011                      */
	{op_LTAX_Dp,       2,11, 8,(UPD_L0|UPD_L1)}, /* bc: 0111 0000 1011 1100                      */
	{op_LTAX_Hp,       2,11, 8,(UPD_L0|UPD_L1)}, /* bd: 0111 0000 1011 1101                      */
	{op_LTAX_Dm,       2,11, 8,(UPD_L0|UPD_L1)}, /* be: 0111 0000 1011 1110                      */
	{op_LTAX_Hm,       2,11, 8,(UPD_L0|UPD_L1)}, /* bf: 0111 0000 1011 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c0: 0111 0000 1100 0000                      */
	{op_ADDX_B,        2,11, 8,(UPD_L0|UPD_L1)}, /* c1: 0111 0000 1100 0001                      */
	{op_ADDX_D,        2,11, 8,(UPD_L0|UPD_L1)}, /* c2: 0111 0000 1100 0010                      */
	{op_ADDX_H,        2,11, 8,(UPD_L0|UPD_L1)}, /* c3: 0111 0000 1100 0011                      */
	{op_ADDX_Dp,       2,11, 8,(UPD_L0|UPD_L1)}, /* c4: 0111 0000 1100 0100                      */
	{op_ADDX_Hp,       2,11, 8,(UPD_L0|UPD_L1)}, /* c5: 0111 0000 1100 0101                      */
	{op_ADDX_Dm,       2,11, 8,(UPD_L0|UPD_L1)}, /* c6: 0111 0000 1100 0110                      */
	{op_ADDX_Hm,       2,11, 8,(UPD_L0|UPD_L1)}, /* c7: 0111 0000 1100 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c8: 0111 0000 1100 1000                      */
	{op_ONAX_B,        2,11, 8,(UPD_L0|UPD_L1)}, /* c9: 0111 0000 1100 1001                      */
	{op_ONAX_D,        2,11, 8,(UPD_L0|UPD_L1)}, /* ca: 0111 0000 1100 1010                      */
	{op_ONAX_H,        2,11, 8,(UPD_L0|UPD_L1)}, /* cb: 0111 0000 1100 1011                      */
	{op_ONAX_Dp,       2,11, 8,(UPD_L0|UPD_L1)}, /* cc: 0111 0000 1100 1100                      */
	{op_ONAX_Hp,       2,11, 8,(UPD_L0|UPD_L1)}, /* cd: 0111 0000 1100 1101                      */
	{op_ONAX_Dm,       2,11, 8,(UPD_L0|UPD_L1)}, /* ce: 0111 0000 1100 1110                      */
	{op_ONAX_Hm,       2,11, 8,(UPD_L0|UPD_L1)}, /* cf: 0111 0000 1100 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d0: 0111 0000 1101 0000                      */
	{op_ADCX_B,        2,11, 8,(UPD_L0|UPD_L1)}, /* d1: 0111 0000 1101 0001                      */
	{op_ADCX_D,        2,11, 8,(UPD_L0|UPD_L1)}, /* d2: 0111 0000 1101 0010                      */
	{op_ADCX_H,        2,11, 8,(UPD_L0|UPD_L1)}, /* d3: 0111 0000 1101 0011                      */
	{op_ADCX_Dp,       2,11, 8,(UPD_L0|UPD_L1)}, /* d4: 0111 0000 1101 0100                      */
	{op_ADCX_Hp,       2,11, 8,(UPD_L0|UPD_L1)}, /* d5: 0111 0000 1101 0101                      */
	{op_ADCX_Dm,       2,11, 8,(UPD_L0|UPD_L1)}, /* d6: 0111 0000 1101 0110                      */
	{op_ADCX_Hm,       2,11, 8,(UPD_L0|UPD_L1)}, /* d7: 0111 0000 1101 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d8: 0111 0000 1101 1000                      */
	{op_OFFAX_B,       2,11, 8,(UPD_L0|UPD_L1)}, /* d9: 0111 0000 1101 1001                      */
	{op_OFFAX_D,       2,11, 8,(UPD_L0|UPD_L1)}, /* da: 0111 0000 1101 1010                      */
	{op_OFFAX_H,       2,11, 8,(UPD_L0|UPD_L1)}, /* db: 0111 0000 1101 1011                      */
	{op_OFFAX_Dp,      2,11, 8,(UPD_L0|UPD_L1)}, /* dc: 0111 0000 1101 1100                      */
	{op_OFFAX_Hp,      2,11, 8,(UPD_L0|UPD_L1)}, /* dd: 0111 0000 1101 1101                      */
	{op_OFFAX_Dm,      2,11, 8,(UPD_L0|UPD_L1)}, /* de: 0111 0000 1101 1110                      */
	{op_OFFAX_Hm,      2,11, 8,(UPD_L0|UPD_L1)}, /* df: 0111 0000 1101 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e0: 0111 0000 1110 0000                      */
	{op_SUBX_B,        2,11, 8,(UPD_L0|UPD_L1)}, /* e1: 0111 0000 1110 0001                      */
	{op_SUBX_D,        2,11, 8,(UPD_L0|UPD_L1)}, /* e2: 0111 0000 1110 0010                      */
	{op_SUBX_H,        2,11, 8,(UPD_L0|UPD_L1)}, /* e3: 0111 0000 1110 0011                      */
	{op_SUBX_Dp,       2,11, 8,(UPD_L0|UPD_L1)}, /* e4: 0111 0000 1110 0100                      */
	{op_SUBX_Hp,       2,11, 8,(UPD_L0|UPD_L1)}, /* e5: 0111 0000 1110 0101                      */
	{op_SUBX_Dm,       2,11, 8,(UPD_L0|UPD_L1)}, /* e6: 0111 0000 1110 0110                      */
	{op_SUBX_Hm,       2,11, 8,(UPD_L0|UPD_L1)}, /* e7: 0111 0000 1110 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e8: 0111 0000 1110 1000                      */
	{op_NEAX_B,        2,11, 8,(UPD_L0|UPD_L1)}, /* e9: 0111 0000 1110 1001                      */
	{op_NEAX_D,        2,11, 8,(UPD_L0|UPD_L1)}, /* ea: 0111 0000 1110 1010                      */
	{op_NEAX_H,        2,11, 8,(UPD_L0|UPD_L1)}, /* eb: 0111 0000 1110 1011                      */
	{op_NEAX_Dp,       2,11, 8,(UPD_L0|UPD_L1)}, /* ec: 0111 0000 1110 1100                      */
	{op_NEAX_Hp,       2,11, 8,(UPD_L0|UPD_L1)}, /* ed: 0111 0000 1110 1101                      */
	{op_NEAX_Dm,       2,11, 8,(UPD_L0|UPD_L1)}, /* ee: 0111 0000 1110 1110                      */
	{op_NEAX_Hm,       2,11, 8,(UPD_L0|UPD_L1)}, /* ef: 0111 0000 1110 1111                      */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f0: 0111 0000 1111 0000                      */
	{op_SBBX_B,        2,11, 8,(UPD_L0|UPD_L1)}, /* f1: 0111 0000 1111 0001                      */
	{op_SBBX_D,        2,11, 8,(UPD_L0|UPD_L1)}, /* f2: 0111 0000 1111 0010                      */
	{op_SBBX_H,        2,11, 8,(UPD_L0|UPD_L1)}, /* f3: 0111 0000 1111 0011                      */
	{op_SBBX_Dp,       2,11, 8,(UPD_L0|UPD_L1)}, /* f4: 0111 0000 1111 0100                      */
	{op_SBBX_Hp,       2,11, 8,(UPD_L0|UPD_L1)}, /* f5: 0111 0000 1111 0101                      */
	{op_SBBX_Dm,       2,11, 8,(UPD_L0|UPD_L1)}, /* f6: 0111 0000 1111 0110                      */
	{op_SBBX_Hm,       2,11, 8,(UPD_L0|UPD_L1)}, /* f7: 0111 0000 1111 0111                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f8: 0111 0000 1111 1000                      */
	{op_EQAX_B,        2,11, 8,(UPD_L0|UPD_L1)}, /* f9: 0111 0000 1111 1001                      */
	{op_EQAX_D,        2,11, 8,(UPD_L0|UPD_L1)}, /* fa: 0111 0000 1111 1010                      */
	{op_EQAX_H,        2,11, 8,(UPD_L0|UPD_L1)}, /* fb: 0111 0000 1111 1011                      */
	{op_EQAX_Dp,       2,11, 8,(UPD_L0|UPD_L1)}, /* fc: 0111 0000 1111 1100                      */
	{op_EQAX_Hp,       2,11, 8,(UPD_L0|UPD_L1)}, /* fd: 0111 0000 1111 1101                      */
	{op_EQAX_Dm,       2,11, 8,(UPD_L0|UPD_L1)}, /* fe: 0111 0000 1111 1110                      */
	{op_EQAX_Hm,       2,11, 8,(UPD_L0|UPD_L1)}  /* ff: 0111 0000 1111 1111                      */
};

const upd_opcode_t g_op74[256] = {
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 00: 0111 0100 0000 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 01: 0111 0100 0000 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 02: 0111 0100 0000 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 03: 0111 0100 0000 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 04: 0111 0100 0000 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 05: 0111 0100 0000 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 06: 0111 0100 0000 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 07: 0111 0100 0000 0111                      */
	{op_ANI_V_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 08: 0111 0100 0000 1000 xxxx xxxx            */
	{op_ANI_A_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 09: 0111 0100 0000 1001 xxxx xxxx            */
	{op_ANI_B_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 0a: 0111 0100 0000 1010 xxxx xxxx            */
	{op_ANI_C_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 0b: 0111 0100 0000 1011 xxxx xxxx            */
	{op_ANI_D_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 0c: 0111 0100 0000 1100 xxxx xxxx            */
	{op_ANI_E_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 0d: 0111 0100 0000 1101 xxxx xxxx            */
	{op_ANI_H_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 0e: 0111 0100 0000 1110 xxxx xxxx            */
	{op_ANI_L_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 0f: 0111 0100 0000 1111 xxxx xxxx            */

	{op_XRI_V_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 10: 0111 0100 0001 0000 xxxx xxxx            */
	{op_XRI_A_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 11: 0111 0100 0001 0001 xxxx xxxx            */
	{op_XRI_B_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 12: 0111 0100 0001 0010 xxxx xxxx            */
	{op_XRI_C_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 13: 0111 0100 0001 0011 xxxx xxxx            */
	{op_XRI_D_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 14: 0111 0100 0001 0100 xxxx xxxx            */
	{op_XRI_E_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 15: 0111 0100 0001 0101 xxxx xxxx            */
	{op_XRI_H_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 16: 0111 0100 0001 0110 xxxx xxxx            */
	{op_XRI_L_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 17: 0111 0100 0001 0111 xxxx xxxx            */
	{op_ORI_V_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 18: 0111 0100 0001 1000 xxxx xxxx            */
	{op_ORI_A_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 19: 0111 0100 0001 1001 xxxx xxxx            */
	{op_ORI_B_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 1a: 0111 0100 0001 1010 xxxx xxxx            */
	{op_ORI_C_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 1b: 0111 0100 0001 1011 xxxx xxxx            */
	{op_ORI_D_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 1c: 0111 0100 0001 1100 xxxx xxxx            */
	{op_ORI_E_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 1d: 0111 0100 0001 1101 xxxx xxxx            */
	{op_ORI_H_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 1e: 0111 0100 0001 1110 xxxx xxxx            */
	{op_ORI_L_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 1f: 0111 0100 0001 1111 xxxx xxxx            */

	{op_ADINC_V_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 20: 0111 0100 0010 0000 xxxx xxxx            */
	{op_ADINC_A_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 21: 0111 0100 0010 0001 xxxx xxxx            */
	{op_ADINC_B_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 22: 0111 0100 0010 0010 xxxx xxxx            */
	{op_ADINC_C_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 23: 0111 0100 0010 0011 xxxx xxxx            */
	{op_ADINC_D_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 24: 0111 0100 0010 0100 xxxx xxxx            */
	{op_ADINC_E_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 25: 0111 0100 0010 0101 xxxx xxxx            */
	{op_ADINC_H_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 26: 0111 0100 0010 0110 xxxx xxxx            */
	{op_ADINC_L_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 27: 0111 0100 0010 0111 xxxx xxxx            */
	{op_GTI_V_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 28: 0111 0100 0010 1000 xxxx xxxx            */
	{op_GTI_A_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 29: 0111 0100 0010 1001 xxxx xxxx            */
	{op_GTI_B_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 2a: 0111 0100 0010 1010 xxxx xxxx            */
	{op_GTI_C_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 2b: 0111 0100 0010 1011 xxxx xxxx            */
	{op_GTI_D_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 2c: 0111 0100 0010 1100 xxxx xxxx            */
	{op_GTI_E_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 2d: 0111 0100 0010 1101 xxxx xxxx            */
	{op_GTI_H_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 2e: 0111 0100 0010 1110 xxxx xxxx            */
	{op_GTI_L_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 2f: 0111 0100 0010 1111 xxxx xxxx            */

	{op_SUINB_V_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 30: 0111 0100 0011 0000 xxxx xxxx            */
	{op_SUINB_A_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 31: 0111 0100 0011 0001 xxxx xxxx            */
	{op_SUINB_B_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 32: 0111 0100 0011 0010 xxxx xxxx            */
	{op_SUINB_C_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 33: 0111 0100 0011 0011 xxxx xxxx            */
	{op_SUINB_D_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 34: 0111 0100 0011 0100 xxxx xxxx            */
	{op_SUINB_E_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 35: 0111 0100 0011 0101 xxxx xxxx            */
	{op_SUINB_H_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 36: 0111 0100 0011 0110 xxxx xxxx            */
	{op_SUINB_L_xx,    3,11,11,(UPD_L0|UPD_L1)}, /* 37: 0111 0100 0011 0111 xxxx xxxx            */
	{op_LTI_V_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 38: 0111 0100 0011 1000 xxxx xxxx            */
	{op_LTI_A_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 39: 0111 0100 0011 1001 xxxx xxxx            */
	{op_LTI_B_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 3a: 0111 0100 0011 1010 xxxx xxxx            */
	{op_LTI_C_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 3b: 0111 0100 0011 1011 xxxx xxxx            */
	{op_LTI_D_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 3c: 0111 0100 0011 1100 xxxx xxxx            */
	{op_LTI_E_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 3d: 0111 0100 0011 1101 xxxx xxxx            */
	{op_LTI_H_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 3e: 0111 0100 0011 1110 xxxx xxxx            */
	{op_LTI_L_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 3f: 0111 0100 0011 1111 xxxx xxxx            */

	{op_ADI_V_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 40: 0111 0100 0100 0000 xxxx xxxx            */
	{op_ADI_A_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 41: 0111 0100 0100 0001 xxxx xxxx            */
	{op_ADI_B_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 42: 0111 0100 0100 0010 xxxx xxxx            */
	{op_ADI_C_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 43: 0111 0100 0100 0011 xxxx xxxx            */
	{op_ADI_D_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 44: 0111 0100 0100 0100 xxxx xxxx            */
	{op_ADI_E_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 45: 0111 0100 0100 0101 xxxx xxxx            */
	{op_ADI_H_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 46: 0111 0100 0100 0110 xxxx xxxx            */
	{op_ADI_L_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 47: 0111 0100 0100 0111 xxxx xxxx            */
	{op_ONI_V_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 48: 0111 0100 0100 1000 xxxx xxxx            */
	{op_ONI_A_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 49: 0111 0100 0100 1001 xxxx xxxx            */
	{op_ONI_B_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 4a: 0111 0100 0100 1010 xxxx xxxx            */
	{op_ONI_C_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 4b: 0111 0100 0100 1011 xxxx xxxx            */
	{op_ONI_D_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 4c: 0111 0100 0100 1100 xxxx xxxx            */
	{op_ONI_E_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 4d: 0111 0100 0100 1101 xxxx xxxx            */
	{op_ONI_H_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 4e: 0111 0100 0100 1110 xxxx xxxx            */
	{op_ONI_L_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 4f: 0111 0100 0100 1111 xxxx xxxx            */

	{op_ACI_V_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 50: 0111 0100 0101 0000 xxxx xxxx            */
	{op_ACI_A_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 51: 0111 0100 0101 0001 xxxx xxxx            */
	{op_ACI_B_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 52: 0111 0100 0101 0010 xxxx xxxx            */
	{op_ACI_C_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 53: 0111 0100 0101 0011 xxxx xxxx            */
	{op_ACI_D_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 54: 0111 0100 0101 0100 xxxx xxxx            */
	{op_ACI_E_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 55: 0111 0100 0101 0101 xxxx xxxx            */
	{op_ACI_H_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 56: 0111 0100 0101 0110 xxxx xxxx            */
	{op_ACI_L_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 57: 0111 0100 0101 0111 xxxx xxxx            */
	{op_OFFI_V_xx,     3,11,11,(UPD_L0|UPD_L1)}, /* 58: 0111 0100 0101 1000 xxxx xxxx            */
	{op_OFFI_A_xx,     3,11,11,(UPD_L0|UPD_L1)}, /* 59: 0111 0100 0101 1001 xxxx xxxx            */
	{op_OFFI_B_xx,     3,11,11,(UPD_L0|UPD_L1)}, /* 5a: 0111 0100 0101 1010 xxxx xxxx            */
	{op_OFFI_C_xx,     3,11,11,(UPD_L0|UPD_L1)}, /* 5b: 0111 0100 0101 1011 xxxx xxxx            */
	{op_OFFI_D_xx,     3,11,11,(UPD_L0|UPD_L1)}, /* 5c: 0111 0100 0101 1100 xxxx xxxx            */
	{op_OFFI_E_xx,     3,11,11,(UPD_L0|UPD_L1)}, /* 5d: 0111 0100 0101 1101 xxxx xxxx            */
	{op_OFFI_H_xx,     3,11,11,(UPD_L0|UPD_L1)}, /* 5e: 0111 0100 0101 1110 xxxx xxxx            */
	{op_OFFI_L_xx,     3,11,11,(UPD_L0|UPD_L1)}, /* 5f: 0111 0100 0101 1111 xxxx xxxx            */

	{op_SUI_V_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 60: 0111 0100 0110 0000 xxxx xxxx            */
	{op_SUI_A_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 61: 0111 0100 0110 0001 xxxx xxxx            */
	{op_SUI_B_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 62: 0111 0100 0110 0010 xxxx xxxx            */
	{op_SUI_C_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 63: 0111 0100 0110 0011 xxxx xxxx            */
	{op_SUI_D_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 64: 0111 0100 0110 0100 xxxx xxxx            */
	{op_SUI_E_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 65: 0111 0100 0110 0101 xxxx xxxx            */
	{op_SUI_H_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 66: 0111 0100 0110 0110 xxxx xxxx            */
	{op_SUI_L_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 67: 0111 0100 0110 0111 xxxx xxxx            */
	{op_NEI_V_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 68: 0111 0100 0110 1000 xxxx xxxx            */
	{op_NEI_A_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 69: 0111 0100 0110 1001 xxxx xxxx            */
	{op_NEI_B_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 6a: 0111 0100 0110 1010 xxxx xxxx            */
	{op_NEI_C_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 6b: 0111 0100 0110 1011 xxxx xxxx            */
	{op_NEI_D_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 6c: 0111 0100 0110 1100 xxxx xxxx            */
	{op_NEI_E_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 6d: 0111 0100 0110 1101 xxxx xxxx            */
	{op_NEI_H_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 6e: 0111 0100 0110 1110 xxxx xxxx            */
	{op_NEI_L_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 6f: 0111 0100 0110 1111 xxxx xxxx            */

	{op_SBI_V_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 70: 0111 0100 0111 0000 xxxx xxxx            */
	{op_SBI_A_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 71: 0111 0100 0111 0001 xxxx xxxx            */
	{op_SBI_B_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 72: 0111 0100 0111 0010 xxxx xxxx            */
	{op_SBI_C_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 73: 0111 0100 0111 0011 xxxx xxxx            */
	{op_SBI_D_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 74: 0111 0100 0111 0100 xxxx xxxx            */
	{op_SBI_E_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 75: 0111 0100 0111 0101 xxxx xxxx            */
	{op_SBI_H_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 76: 0111 0100 0111 0110 xxxx xxxx            */
	{op_SBI_L_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 77: 0111 0100 0111 0111 xxxx xxxx            */
	{op_EQI_V_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 78: 0111 0100 0111 1000 xxxx xxxx            */
	{op_EQI_A_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 79: 0111 0100 0111 1001 xxxx xxxx            */
	{op_EQI_B_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 7a: 0111 0100 0111 1010 xxxx xxxx            */
	{op_EQI_C_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 7b: 0111 0100 0111 1011 xxxx xxxx            */
	{op_EQI_D_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 7c: 0111 0100 0111 1100 xxxx xxxx            */
	{op_EQI_E_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 7d: 0111 0100 0111 1101 xxxx xxxx            */
	{op_EQI_H_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 7e: 0111 0100 0111 1110 xxxx xxxx            */
	{op_EQI_L_xx,      3,11,11,(UPD_L0|UPD_L1)}, /* 7f: 0111 0100 0111 1111 xxxx xxxx            */

	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 80: 0111 0100 1000 0000                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 81: 0111 0100 1000 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 82: 0111 0100 1000 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 83: 0111 0100 1000 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 84: 0111 0100 1000 0100                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 85: 0111 0100 1000 0101                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 86: 0111 0100 1000 0110                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 87: 0111 0100 1000 0111                      */
	{op_ANAW_wa,       3,14,11,(UPD_L0|UPD_L1)}, /* 88: 0111 0100 1000 1000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 89: 0111 0100 1000 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8a: 0111 0100 1000 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8b: 0111 0100 1000 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 8c: 0111 0100 1000 1100                      */
	{op_DAN_EA_BC,     2,11, 8,(UPD_L0|UPD_L1)}, /* 8d: 0111 0100 1000 1101                      */
	{op_DAN_EA_DE,     2,11, 8,(UPD_L0|UPD_L1)}, /* 8e: 0111 0100 1000 1110                      */
	{op_DAN_EA_HL,     2,11, 8,(UPD_L0|UPD_L1)}, /* 8f: 0111 0100 1000 1111                      */

	{op_XRAW_wa,       3,14,11,(UPD_L0|UPD_L1)}, /* 90: 0111 0100 1001 0000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 91: 0111 0100 1001 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 92: 0111 0100 1001 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 93: 0111 0100 1001 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 94: 0111 0100 1001 0100                      */
	{op_DXR_EA_BC,     2,11, 8,(UPD_L0|UPD_L1)}, /* 95: 0111 0100 1001 0101                      */
	{op_DXR_EA_DE,     2,11, 8,(UPD_L0|UPD_L1)}, /* 96: 0111 0100 1001 0110                      */
	{op_DXR_EA_HL,     2,11, 8,(UPD_L0|UPD_L1)}, /* 97: 0111 0100 1001 0111                      */
	{op_ORAW_wa,       3,14,11,(UPD_L0|UPD_L1)}, /* 98: 0111 0100 1001 1000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 99: 0111 0100 1001 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9a: 0111 0100 1001 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9b: 0111 0100 1001 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* 9c: 0111 0100 1001 1100                      */
	{op_DOR_EA_BC,     2,11, 8,(UPD_L0|UPD_L1)}, /* 9d: 0111 0100 1001 1101                      */
	{op_DOR_EA_DE,     2,11, 8,(UPD_L0|UPD_L1)}, /* 9e: 0111 0100 1001 1110                      */
	{op_DOR_EA_HL,     2,11, 8,(UPD_L0|UPD_L1)}, /* 9f: 0111 0100 1001 1111                      */

	{op_ADDNCW_wa,     3,14,11,(UPD_L0|UPD_L1)}, /* a0: 0111 0100 1010 0000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a1: 0111 0100 1010 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a2: 0111 0100 1010 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a3: 0111 0100 1010 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a4: 0111 0100 1010 0100                      */
	{op_DADDNC_EA_BC,  2,11, 8,(UPD_L0|UPD_L1)}, /* a5: 0111 0100 1010 0101                      */
	{op_DADDNC_EA_DE,  2,11, 8,(UPD_L0|UPD_L1)}, /* a6: 0111 0100 1010 0110                      */
	{op_DADDNC_EA_HL,  2,11, 8,(UPD_L0|UPD_L1)}, /* a7: 0111 0100 1010 0111                      */
	{op_GTAW_wa,       3,14,11,(UPD_L0|UPD_L1)}, /* a8: 0111 0100 1010 1000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* a9: 0111 0100 1010 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* aa: 0111 0100 1010 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ab: 0111 0100 1010 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ac: 0111 0100 1010 1100                      */
	{op_DGT_EA_BC,     2,11, 8,(UPD_L0|UPD_L1)}, /* ad: 0111 0100 1010 1101                      */
	{op_DGT_EA_DE,     2,11, 8,(UPD_L0|UPD_L1)}, /* ae: 0111 0100 1010 1110                      */
	{op_DGT_EA_HL,     2,11, 8,(UPD_L0|UPD_L1)}, /* af: 0111 0100 1010 1111                      */

	{op_SUBNBW_wa,     3,14,11,(UPD_L0|UPD_L1)}, /* b0: 0111 0100 1011 0000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b1: 0111 0100 1011 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b2: 0111 0100 1011 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b3: 0111 0100 1011 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b4: 0111 0100 1011 0100                      */
	{op_DSUBNB_EA_BC,  2,11, 8,(UPD_L0|UPD_L1)}, /* b5: 0111 0100 1011 0101                      */
	{op_DSUBNB_EA_DE,  2,11, 8,(UPD_L0|UPD_L1)}, /* b6: 0111 0100 1011 0110                      */
	{op_DSUBNB_EA_HL,  2,11, 8,(UPD_L0|UPD_L1)}, /* b7: 0111 0100 1011 0111                      */
	{op_LTAW_wa,       3,14,11,(UPD_L0|UPD_L1)}, /* b8: 0111 0100 1011 1000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* b9: 0111 0100 1011 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ba: 0111 0100 1011 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* bb: 0111 0100 1011 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* bc: 0111 0100 1011 1100                      */
	{op_DLT_EA_BC,     2,11, 8,(UPD_L0|UPD_L1)}, /* bd: 0111 0100 1011 1101                      */
	{op_DLT_EA_DE,     2,11, 8,(UPD_L0|UPD_L1)}, /* be: 0111 0100 1011 1110                      */
	{op_DLT_EA_HL,     2,11, 8,(UPD_L0|UPD_L1)}, /* bf: 0111 0100 1011 1111                      */

	{op_ADDW_wa,       3,14,11,(UPD_L0|UPD_L1)}, /* c0: 0111 0100 1100 0000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c1: 0111 0100 1100 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c2: 0111 0100 1100 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c3: 0111 0100 1100 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c4: 0111 0100 1100 0100                      */
	{op_DADD_EA_BC,    2,11, 8,(UPD_L0|UPD_L1)}, /* c5: 0111 0100 1100 0101                      */
	{op_DADD_EA_DE,    2,11, 8,(UPD_L0|UPD_L1)}, /* c6: 0111 0100 1100 0110                      */
	{op_DADD_EA_HL,    2,11, 8,(UPD_L0|UPD_L1)}, /* c7: 0111 0100 1100 0111                      */
	{op_ONAW_wa,       3,14,11,(UPD_L0|UPD_L1)}, /* c8: 0111 0100 1100 1000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* c9: 0111 0100 1100 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ca: 0111 0100 1100 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* cb: 0111 0100 1100 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* cc: 0111 0100 1100 1100                      */
	{op_DON_EA_BC,     2,11, 8,(UPD_L0|UPD_L1)}, /* cd: 0111 0100 1100 1101                      */
	{op_DON_EA_DE,     2,11, 8,(UPD_L0|UPD_L1)}, /* ce: 0111 0100 1100 1110                      */
	{op_DON_EA_HL,     2,11, 8,(UPD_L0|UPD_L1)}, /* cf: 0111 0100 1100 1111                      */

	{op_ADCW_wa,       3,14,11,(UPD_L0|UPD_L1)}, /* d0: 0111 0100 1101 0000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d1: 0111 0100 1101 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d2: 0111 0100 1101 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d3: 0111 0100 1101 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d4: 0111 0100 1101 0100                      */
	{op_DADC_EA_BC,    2,11, 8,(UPD_L0|UPD_L1)}, /* d5: 0111 0100 1101 0101                      */
	{op_DADC_EA_DE,    2,11, 8,(UPD_L0|UPD_L1)}, /* d6: 0111 0100 1101 0110                      */
	{op_DADC_EA_HL,    2,11, 8,(UPD_L0|UPD_L1)}, /* d7: 0111 0100 1101 0111                      */
	{op_OFFAW_wa,      3,14,11,(UPD_L0|UPD_L1)}, /* d8: 0111 0100 1101 1000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* d9: 0111 0100 1101 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* da: 0111 0100 1101 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* db: 0111 0100 1101 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* dc: 0111 0100 1101 1100                      */
	{op_DOFF_EA_BC,    2,11, 8,(UPD_L0|UPD_L1)}, /* dd: 0111 0100 1101 1101                      */
	{op_DOFF_EA_DE,    2,11, 8,(UPD_L0|UPD_L1)}, /* de: 0111 0100 1101 1110                      */
	{op_DOFF_EA_HL,    2,11, 8,(UPD_L0|UPD_L1)}, /* df: 0111 0100 1101 1111                      */

	{op_SUBW_wa,       3,14,11,(UPD_L0|UPD_L1)}, /* e0: 0111 0100 1110 0000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e1: 0111 0100 1110 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e2: 0111 0100 1110 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e3: 0111 0100 1110 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e4: 0111 0100 1110 0100                      */
	{op_DSUB_EA_BC,    2,11, 8,(UPD_L0|UPD_L1)}, /* e5: 0111 0100 1110 0101                      */
	{op_DSUB_EA_DE,    2,11, 8,(UPD_L0|UPD_L1)}, /* e6: 0111 0100 1110 0110                      */
	{op_DSUB_EA_HL,    2,11, 8,(UPD_L0|UPD_L1)}, /* e7: 0111 0100 1110 0111                      */
	{op_NEAW_wa,       3,14,11,(UPD_L0|UPD_L1)}, /* e8: 0111 0100 1110 1000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* e9: 0111 0100 1110 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ea: 0111 0100 1110 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* eb: 0111 0100 1110 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* ec: 0111 0100 1110 1100                      */
	{op_DNE_EA_BC,     2,11, 8,(UPD_L0|UPD_L1)}, /* ed: 0111 0100 1110 1101                      */
	{op_DNE_EA_DE,     2,11, 8,(UPD_L0|UPD_L1)}, /* ee: 0111 0100 1110 1110                      */
	{op_DNE_EA_HL,     2,11, 8,(UPD_L0|UPD_L1)}, /* ef: 0111 0100 1110 1111                      */

	{op_SBBW_wa,       3,14,11,(UPD_L0|UPD_L1)}, /* f0: 0111 0100 1111 0000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f1: 0111 0100 1111 0001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f2: 0111 0100 1111 0010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f3: 0111 0100 1111 0011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f4: 0111 0100 1111 0100                      */
	{op_DSBB_EA_BC,    2,11, 8,(UPD_L0|UPD_L1)}, /* f5: 0111 0100 1111 0101                      */
	{op_DSBB_EA_DE,    2,11, 8,(UPD_L0|UPD_L1)}, /* f6: 0111 0100 1111 0110                      */
	{op_DSBB_EA_HL,    2,11, 8,(UPD_L0|UPD_L1)}, /* f7: 0111 0100 1111 0111                      */
	{op_EQAW_wa,       3,14,11,(UPD_L0|UPD_L1)}, /* f8: 0111 0100 1111 1000 oooo oooo            */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* f9: 0111 0100 1111 1001                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fa: 0111 0100 1111 1010                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fb: 0111 0100 1111 1011                      */
	{op_illegal2,      2, 8, 8,(UPD_L0|UPD_L1)}, /* fc: 0111 0100 1111 1100                      */
	{op_DEQ_EA_BC,     2,11, 8,(UPD_L0|UPD_L1)}, /* fd: 0111 0100 1111 1101                      */
	{op_DEQ_EA_DE,     2,11, 8,(UPD_L0|UPD_L1)}, /* fe: 0111 0100 1111 1110                      */
	{op_DEQ_EA_HL,     2,11, 8,(UPD_L0|UPD_L1)}  /* ff: 0111 0100 1111 1111                      */
};

const upd_opcode_t g_opXX_7810[256] = {
	{op_NOP,           1, 4, 4,(UPD_L0|UPD_L1)}, /* 00: 0000 0000                                */
	{op_LDAW_wa,       2,10, 7,(UPD_L0|UPD_L1)}, /* 01: 0000 0001 oooo oooo                      */
	{op_INX_SP,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 02: 0000 0010                                */
	{op_DCX_SP,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 03: 0000 0011                                */
	{op_LXI_S_w,       3,10,10,(UPD_L0|UPD_L1)}, /* 04: 0000 0100 llll llll hhhh hhhh            */
	{op_ANIW_wa_xx,    3,19,10,(UPD_L0|UPD_L1)}, /* 05: 0000 0101 oooo oooo xxxx xxxx            */
	{op_illegal,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 06:                                          */
	{op_ANI_A_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 07: 0000 0111 xxxx xxxx                      */
	{op_MOV_A_EAH,     1, 4, 4,(UPD_L0|UPD_L1)}, /* 08: 0000 1000                                */
	{op_MOV_A_EAL,     1, 4, 4,(UPD_L0|UPD_L1)}, /* 09: 0000 1001                                */
	{op_MOV_A_B,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 0a: 0000 1010                                */
	{op_MOV_A_C,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 0b: 0000 1011                                */
	{op_MOV_A_D,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 0c: 0000 1100                                */
	{op_MOV_A_E,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 0d: 0000 1101                                */
	{op_MOV_A_H,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 0e: 0000 1110                                */
	{op_MOV_A_L,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 0f: 0000 1111                                */

	{op_EXA,           1, 4, 4,(UPD_L0|UPD_L1)}, /* 10: 0001 0000                                */
	{op_EXX,           1, 4, 4,(UPD_L0|UPD_L1)}, /* 11: 0001 0001                                */
	{op_INX_BC,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 12: 0001 0010                                */
	{op_DCX_BC,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 13: 0001 0011                                */
	{op_LXI_B_w,       3,10,10,(UPD_L0|UPD_L1)}, /* 14: 0001 0100 llll llll hhhh hhhh            */
	{op_ORIW_wa_xx,    3,19,10,(UPD_L0|UPD_L1)}, /* 15: 0001 0101 oooo oooo xxxx xxxx            */
	{op_XRI_A_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 16: 0001 0110 xxxx xxxx                      */
	{op_ORI_A_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 17: 0001 0111 xxxx xxxx                      */
	{op_MOV_EAH_A,     1, 4, 4,(UPD_L0|UPD_L1)}, /* 18: 0001 1000                                */
	{op_MOV_EAL_A,     1, 4, 4,(UPD_L0|UPD_L1)}, /* 19: 0001 1001                                */
	{op_MOV_B_A,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 1a: 0001 1010                                */
	{op_MOV_C_A,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 1b: 0001 1011                                */
	{op_MOV_D_A,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 1c: 0001 1100                                */
	{op_MOV_E_A,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 1d: 0001 1101                                */
	{op_MOV_H_A,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 1e: 0001 1110                                */
	{op_MOV_L_A,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 1f: 0001 1111                                */

	{op_INRW_wa,       2,16, 7,(UPD_L0|UPD_L1)}, /* 20: 0010 0000 oooo oooo                      */
	{op_JB,            1, 4, 4,(UPD_L0|UPD_L1)}, /* 21: 0010 0001                                */
	{op_INX_DE,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 22: 0010 0010                                */
	{op_DCX_DE,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 23: 0010 0011                                */
	{op_LXI_D_w,       3,10,10,(UPD_L0|UPD_L1)}, /* 24: 0010 0100 llll llll hhhh hhhh            */
	{op_GTIW_wa_xx,    3,13,10,(UPD_L0|UPD_L1)}, /* 25: 0010 0101 oooo oooo xxxx xxxx            */
	{op_ADINC_A_xx,    2, 7, 7,(UPD_L0|UPD_L1)}, /* 26: 0010 0110 xxxx xxxx                      */
	{op_GTI_A_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 27: 0010 0111 xxxx xxxx                      */
	{op_illegal,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 28:                                          */
	{op_LDAX_B,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 29: 0010 1001                                */
	{op_LDAX_D,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 2a: 0010 1010                                */
	{op_LDAX_H,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 2b: 0010 1011                                */
	{op_LDAX_Dp,       1, 7, 4,(UPD_L0|UPD_L1)}, /* 2c: 0010 1100                                */
	{op_LDAX_Hp,       1, 7, 4,(UPD_L0|UPD_L1)}, /* 2d: 0010 1101                                */
	{op_LDAX_Dm,       1, 7, 4,(UPD_L0|UPD_L1)}, /* 2e: 0010 1110                                */
	{op_LDAX_Hm,       1, 7, 4,(UPD_L0|UPD_L1)}, /* 2f: 0010 1111                                */

	{op_DCRW_wa,       2,16, 7,(UPD_L0|UPD_L1)}, /* 30: 0011 0000 oooo oooo                      */
	{op_BLOCK,         1,13, 4,(UPD_L0|UPD_L1)}, /* 31: 0011 0001                                */  /* 78(c)10; timing is variable: 13*(C+1) cycles */
	{op_INX_HL,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 32: 0011 0010                                */
	{op_DCX_HL,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 33: 0011 0011                                */
	{op_LXI_H_w,       3,10,10,   UPD_L1}, /* 34: 0011 0100 llll llll hhhh hhhh            */
	{op_LTIW_wa_xx,    3,13,10,(UPD_L0|UPD_L1)}, /* 35: 0011 0101 oooo oooo xxxx xxxx            */
	{op_SUINB_A_xx,    2, 7, 7,(UPD_L0|UPD_L1)}, /* 36: 0011 0110 xxxx xxxx                      */
	{op_LTI_A_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 37: 0011 0111 xxxx xxxx                      */
	{op_illegal,       1, 4, 4,(UPD_L0|UPD_L1)}, /* 38:                                          */
	{op_STAX_B,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 39: 0011 1001                                */
	{op_STAX_D,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 3a: 0011 1010                                */
	{op_STAX_H,        1, 7, 4,(UPD_L0|UPD_L1)}, /* 3b: 0011 1011                                */
	{op_STAX_Dp,       1, 7, 4,(UPD_L0|UPD_L1)}, /* 3c: 0011 1100                                */
	{op_STAX_Hp,       1, 7, 4,(UPD_L0|UPD_L1)}, /* 3d: 0011 1101                                */
	{op_STAX_Dm,       1, 7, 4,(UPD_L0|UPD_L1)}, /* 3e: 0011 1110                                */
	{op_STAX_Hm,       1, 7, 4,(UPD_L0|UPD_L1)}, /* 3f: 0011 1111                                */

	{op_CALL_w,        3,16,10,(UPD_L0|UPD_L1)}, /* 40: 0100 0000 llll llll hhhh hhhh            */
	{op_INR_A,         1, 4, 4,(UPD_L0|UPD_L1)}, /* 41: 0100 0001                                */
	{op_INR_B,         1, 4, 4,(UPD_L0|UPD_L1)}, /* 42: 0100 0010                                */
	{op_INR_C,         1, 4, 4,(UPD_L0|UPD_L1)}, /* 43: 0100 0011                                */
	{op_LXI_EA_s,      3,10,10,(UPD_L0|UPD_L1)}, /* 44: 0100 0100 llll llll hhhh hhhh            */
	{op_ONIW_wa_xx,    3,13,10,(UPD_L0|UPD_L1)}, /* 45: 0100 0101 oooo oooo xxxx xxxx            */
	{op_ADI_A_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 46: 0100 0110 xxxx xxxx                      */
	{op_ONI_A_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 47: 0100 0111 xxxx xxxx                      */
	{op_PRE_48,        1, 0, 0,(UPD_L0|UPD_L1)}, /* 48: prefix                                   */
	{op_MVIX_BC_xx,    2,10, 7,(UPD_L0|UPD_L1)}, /* 49: 0100 1001 xxxx xxxx                      */
	{op_MVIX_DE_xx,    2,10, 7,(UPD_L0|UPD_L1)}, /* 4a: 0100 1010 xxxx xxxx                      */
	{op_MVIX_HL_xx,    2,10, 7,(UPD_L0|UPD_L1)}, /* 4b: 0100 1011 xxxx xxxx                      */
	{op_PRE_4C,        1, 0, 0,(UPD_L0|UPD_L1)}, /* 4c: prefix                                   */
	{op_PRE_4D,        1, 0, 0,(UPD_L0|UPD_L1)}, /* 4d: prefix                                   */
	{op_JRE,           2,10, 7,(UPD_L0|UPD_L1)}, /* 4e: 0100 111d dddd dddd                      */
	{op_JRE,           2,10, 7,(UPD_L0|UPD_L1)}, /* 4f: 0100 111d dddd dddd                      */

	{op_EXH,           1, 4, 4,(UPD_L0|UPD_L1)}, /* 50: 0101 0000                                */  /* 7810 */
	{op_DCR_A,         1, 4, 4,(UPD_L0|UPD_L1)}, /* 51: 0101 0001                                */
	{op_DCR_B,         1, 4, 4,(UPD_L0|UPD_L1)}, /* 52: 0101 0010                                */
	{op_DCR_C,         1, 4, 4,(UPD_L0|UPD_L1)}, /* 53: 0101 0011                                */
	{op_JMP_w,         3,10,10,(UPD_L0|UPD_L1)}, /* 54: 0101 0100 llll llll hhhh hhhh            */
	{op_OFFIW_wa_xx,   3,13,10,(UPD_L0|UPD_L1)}, /* 55: 0101 0101 oooo oooo xxxx xxxx            */
	{op_ACI_A_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 56: 0101 0110 xxxx xxxx                      */
	{op_OFFI_A_xx,     2, 7, 7,(UPD_L0|UPD_L1)}, /* 57: 0101 0111 xxxx xxxx                      */
	{op_BIT_0_wa,      2,10, 7,(UPD_L0|UPD_L1)}, /* 58: 0101 1000 oooo oooo                      */  /* 7810 */
	{op_BIT_1_wa,      2,10, 7,(UPD_L0|UPD_L1)}, /* 59: 0101 1001 oooo oooo                      */  /* 7810 */
	{op_BIT_2_wa,      2,10, 7,(UPD_L0|UPD_L1)}, /* 5a: 0101 1010 oooo oooo                      */  /* 7810 */
	{op_BIT_3_wa,      2,10, 7,(UPD_L0|UPD_L1)}, /* 5b: 0101 1011 oooo oooo                      */  /* 7810 */
	{op_BIT_4_wa,      2,10, 7,(UPD_L0|UPD_L1)}, /* 5c: 0101 1100 oooo oooo                      */  /* 7810 */
	{op_BIT_5_wa,      2,10, 7,(UPD_L0|UPD_L1)}, /* 5d: 0101 1101 oooo oooo                      */  /* 7810 */
	{op_BIT_6_wa,      2,10, 7,(UPD_L0|UPD_L1)}, /* 5e: 0101 1110 oooo oooo                      */  /* 7810 */
	{op_BIT_7_wa,      2,10, 7,(UPD_L0|UPD_L1)}, /* 5f: 0101 1111 oooo oooo                      */  /* 7810 */

	{op_PRE_60,        1, 0, 0,(UPD_L0|UPD_L1)}, /* 60: prefix                                   */
	{op_DAA,           1, 4, 4,(UPD_L0|UPD_L1)}, /* 61: 0110 0001                                */
	{op_RETI,          1,13, 4,(UPD_L0|UPD_L1)}, /* 62: 0110 0010                                */
	{op_STAW_wa,       2,10, 7,(UPD_L0|UPD_L1)}, /* 63: 0110 0011 oooo oooo                      */
	{op_PRE_64,        1, 0, 0,(UPD_L0|UPD_L1)}, /* 64: prefix                                   */
	{op_NEIW_wa_xx,    3,13,10,(UPD_L0|UPD_L1)}, /* 65: 0110 0101 oooo oooo xxxx xxxx            */
	{op_SUI_A_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 66: 0110 0110 xxxx xxxx                      */
	{op_NEI_A_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 67: 0110 0111 xxxx xxxx                      */
	{op_MVI_V_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 68: 0110 1000 xxxx xxxx                      */
	{op_MVI_A_xx,      2, 7, 7,UPD_L0   }, /* 69: 0110 1001 xxxx xxxx                      */
	{op_MVI_B_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 6a: 0110 1010 xxxx xxxx                      */
	{op_MVI_C_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 6b: 0110 1011 xxxx xxxx                      */
	{op_MVI_D_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 6c: 0110 1100 xxxx xxxx                      */
	{op_MVI_E_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 6d: 0110 1101 xxxx xxxx                      */
	{op_MVI_H_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 6e: 0110 1110 xxxx xxxx                      */
	{op_MVI_L_xx,      2, 7, 7,   UPD_L1}, /* 6f: 0110 1111 xxxx xxxx                      */

	{op_PRE_70,        1, 0, 0,(UPD_L0|UPD_L1)}, /* 70: prefix                                   */
	{op_MVIW_wa_xx,    3,13,10,(UPD_L0|UPD_L1)}, /* 71: 0111 0001 oooo oooo xxxx xxxx            */
	{op_SOFTI,         1,16, 4,(UPD_L0|UPD_L1)}, /* 72: 0111 0010                                */
	{op_illegal,       1, 0, 0,(UPD_L0|UPD_L1)}, /* 73:                                          */
	{op_PRE_74,        1, 0, 0,(UPD_L0|UPD_L1)}, /* 74: prefix                                   */
	{op_EQIW_wa_xx,    3,13,10,(UPD_L0|UPD_L1)}, /* 75: 0111 0101 oooo oooo xxxx xxxx            */
	{op_SBI_A_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 76: 0111 0110 xxxx xxxx                      */
	{op_EQI_A_xx,      2, 7, 7,(UPD_L0|UPD_L1)}, /* 77: 0111 0111 xxxx xxxx                      */
	{op_CALF,          2,13, 7,(UPD_L0|UPD_L1)}, /* 78: 0111 1xxx xxxx xxxx                      */
	{op_CALF,          2,13, 7,(UPD_L0|UPD_L1)}, /* 79: 0111 1xxx xxxx xxxx                      */
	{op_CALF,          2,13, 7,(UPD_L0|UPD_L1)}, /* 7a: 0111 1xxx xxxx xxxx                      */
	{op_CALF,          2,13, 7,(UPD_L0|UPD_L1)}, /* 7b: 0111 1xxx xxxx xxxx                      */
	{op_CALF,          2,13, 7,(UPD_L0|UPD_L1)}, /* 7c: 0111 1xxx xxxx xxxx                      */
	{op_CALF,          2,13, 7,(UPD_L0|UPD_L1)}, /* 7d: 0111 1xxx xxxx xxxx                      */
	{op_CALF,          2,13, 7,(UPD_L0|UPD_L1)}, /* 7e: 0111 1xxx xxxx xxxx                      */
	{op_CALF,          2,13, 7,(UPD_L0|UPD_L1)}, /* 7f: 0111 1xxx xxxx xxxx                      */

	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 80: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 81: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 82: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 83: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 84: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 85: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 86: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 87: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 88: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 89: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 8a: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 8b: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 8c: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 8d: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 8e: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 8f: 100x xxxx                                */

	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 90: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 91: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 92: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 93: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 94: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 95: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 96: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 97: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 98: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 99: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 9a: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 9b: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 9c: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 9d: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 9e: 100x xxxx                                */
	{op_CALT,          1,16, 4,(UPD_L0|UPD_L1)}, /* 9f: 100x xxxx                                */

	{op_POP_VA,        1,10, 4,(UPD_L0|UPD_L1)}, /* a0: 1010 0000                                */
	{op_POP_BC,        1,10, 4,(UPD_L0|UPD_L1)}, /* a1: 1010 0001                                */
	{op_POP_DE,        1,10, 4,(UPD_L0|UPD_L1)}, /* a2: 1010 0010                                */
	{op_POP_HL,        1,10, 4,(UPD_L0|UPD_L1)}, /* a3: 1010 0011                                */
	{op_POP_EA,        1,10, 4,(UPD_L0|UPD_L1)}, /* a4: 1010 0100                                */
	{op_DMOV_EA_BC,    1, 4, 4,(UPD_L0|UPD_L1)}, /* a5: 1010 0101                                */
	{op_DMOV_EA_DE,    1, 4, 4,(UPD_L0|UPD_L1)}, /* a6: 1010 0110                                */
	{op_DMOV_EA_HL,    1, 4, 4,(UPD_L0|UPD_L1)}, /* a7: 1010 0111                                */
	{op_INX_EA,        1, 7, 4,(UPD_L0|UPD_L1)}, /* a8: 1010 1000                                */
	{op_DCX_EA,        1, 7, 4,(UPD_L0|UPD_L1)}, /* a9: 1010 1001                                */
	{op_EI,            1, 4, 4,(UPD_L0|UPD_L1)}, /* aa: 1010 1010                                */
	{op_LDAX_D_xx,     2,13, 7,(UPD_L0|UPD_L1)}, /* ab: 1010 1011 dddd dddd                      */
	{op_LDAX_H_A,      1,13, 7,(UPD_L0|UPD_L1)}, /* ac: 1010 1100                                */
	{op_LDAX_H_B,      1,13, 7,(UPD_L0|UPD_L1)}, /* ad: 1010 1101                                */
	{op_LDAX_H_EA,     1,13, 7,(UPD_L0|UPD_L1)}, /* ae: 1010 1110                                */
	{op_LDAX_H_xx,     2,13, 7,(UPD_L0|UPD_L1)}, /* af: 1010 1111 dddd dddd                      */

	{op_PUSH_VA,       1,13, 4,(UPD_L0|UPD_L1)}, /* b0: 1011 0000                                */
	{op_PUSH_BC,       1,13, 4,(UPD_L0|UPD_L1)}, /* b1: 1011 0001                                */
	{op_PUSH_DE,       1,13, 4,(UPD_L0|UPD_L1)}, /* b2: 1011 0010                                */
	{op_PUSH_HL,       1,13, 4,(UPD_L0|UPD_L1)}, /* b3: 1011 0011                                */
	{op_PUSH_EA,       1,13, 4,(UPD_L0|UPD_L1)}, /* b4: 1011 0100                                */
	{op_DMOV_BC_EA,    1, 4, 4,(UPD_L0|UPD_L1)}, /* b5: 1011 0101                                */
	{op_DMOV_DE_EA,    1, 4, 4,(UPD_L0|UPD_L1)}, /* b6: 1011 0110                                */
	{op_DMOV_HL_EA,    1, 4, 4,(UPD_L0|UPD_L1)}, /* b7: 1011 0111                                */
	{op_RET,           1,10, 4,(UPD_L0|UPD_L1)}, /* b8: 1011 1000                                */
	{op_RETS,          1,10, 4,(UPD_L0|UPD_L1)}, /* b9: 1011 1001                                */
	{op_DI,            1, 4, 4,(UPD_L0|UPD_L1)}, /* ba: 1011 1010                                */
	{op_STAX_D_xx,     2,13, 7,(UPD_L0|UPD_L1)}, /* bb: 1011 1011 dddd dddd                      */
	{op_STAX_H_A,      1,13, 7,(UPD_L0|UPD_L1)}, /* bc: 1011 1100                                */
	{op_STAX_H_B,      1,13, 7,(UPD_L0|UPD_L1)}, /* bd: 1011 1101                                */
	{op_STAX_H_EA,     1,13, 7,(UPD_L0|UPD_L1)}, /* be: 1011 1110                                */
	{op_STAX_H_xx,     2,13, 7,(UPD_L0|UPD_L1)}, /* bf: 1011 1111 dddd dddd                      */

	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* c0: 1100 0000                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* c1: 1100 0001                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* c2: 1100 0010                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* c3: 1100 0011                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* c4: 1100 0100                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* c5: 1100 0101                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* c6: 1100 0110                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* c7: 1100 0111                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* c8: 1100 1000                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* c9: 1100 1001                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* ca: 1100 1010                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* cb: 1100 1011                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* cc: 1100 1100                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* cd: 1100 1101                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* ce: 1100 1110                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* cf: 1100 1111                                */

	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* d0: 1101 0000                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* d1: 1101 0001                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* d2: 1101 0010                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* d3: 1101 0011                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* d4: 1101 0100                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* d5: 1101 0101                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* d6: 1101 0110                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* d7: 1101 0111                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* d8: 1101 1000                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* d9: 1101 1001                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* da: 1101 1010                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* db: 1101 1011                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* dc: 1101 1100                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* dd: 1101 1101                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* de: 1101 1110                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* df: 1101 1111                                */

	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* e0: 1110 0000                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* e1: 1110 0001                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* e2: 1110 0010                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* e3: 1110 0011                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* e4: 1110 0100                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* e5: 1110 0101                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* e6: 1110 0110                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* e7: 1110 0111                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* e8: 1110 1000                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* e9: 1110 1001                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* ea: 1110 1010                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* eb: 1110 1011                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* ec: 1110 1100                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* ed: 1110 1101                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* ee: 1110 1110                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* ef: 1110 1111                                */

	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* f0: 1111 0000                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* f1: 1111 0001                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* f2: 1111 0010                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* f3: 1111 0011                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* f4: 1111 0100                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* f5: 1111 0101                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* f6: 1111 0110                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* f7: 1111 0111                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* f8: 1111 1000                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* f9: 1111 1001                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* fa: 1111 1010                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* fb: 1111 1011                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* fc: 1111 1100                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* fd: 1111 1101                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}, /* fe: 1111 1110                                */
	{op_JR,            1,10, 4,(UPD_L0|UPD_L1)}  /* ff: 1111 1111                                */
};

