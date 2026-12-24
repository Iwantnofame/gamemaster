// license:BSD-3-Clause
// copyright-holders:Juergen Buchmueller
/*****************************************************************************
 *
 *   Portable uPD7810/11, 7810H/11H, 78C10/C11/C14 emulator V0.2
 *
 *   7810ops.inc  - opcode functions
 *
 *****************************************************************************/

#include "upd78c11_internal.h"
#include "upd78c11_ops.h"





void op_illegal(upd78c11_t *cpu)
{
    /* Unimplemented opcode: NOP */
}

void op_illegal2(upd78c11_t *cpu)
{
    /* Unimplemented 2-byte opcode: NOP */
}

/* prefix 48 */

/* 48 01: 0100 1000 0000 0001 */
void op_SLRC_A(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | (A & CY);
	A >>= 1;
	SKIP_CY;
}

/* 48 02: 0100 1000 0000 0010 */
void op_SLRC_B(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | (B & CY);
	B >>= 1;
	SKIP_CY;
}

/* 48 03: 0100 1000 0000 0011 */
void op_SLRC_C(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | (C & CY);
	C >>= 1;
	SKIP_CY;
}


/* 48 05: 0100 1000 0000 0101 */
void op_SLLC_A(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | ((A >> 7) & CY);
	A <<= 1;
	SKIP_CY;
}

/* 48 06: 0100 1000 0000 0110 */
void op_SLLC_B(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | ((B >> 7) & CY);
	B <<= 1;
	SKIP_CY;
}

/* 48 07: 0100 1000 0000 0111 */
void op_SLLC_C(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | ((C >> 7) & CY);
	C <<= 1;
	SKIP_CY;
}

/* 48 08: 0100 1000 0000 1000 */
void op_SK_NV(upd78c11_t *cpu)
{
	/* 48 skip never */
}

/* 48 0a: 0100 1000 0000 1010 */
void op_SK_CY(upd78c11_t *cpu)
{
	if (CY == (PSW & CY))
		PSW |= SK;
}

/* 48 0b: 0100 1000 0000 1011 */
void op_SK_HC(upd78c11_t *cpu)
{
	if (HC == (PSW & HC))
		PSW |= SK;
}

/* 48 0c: 0100 1000 0000 1100 */
void op_SK_Z(upd78c11_t *cpu)
{
	if (Z == (PSW & Z))
		PSW |= SK;
}

/* 48 18: 0100 1000 0001 1000 */
void op_SKN_NV(upd78c11_t *cpu)
{
	/* skip not never -> skip always ;-) */
	PSW |= SK;
}

/* 48 1a: 0100 1000 0001 1010 */
void op_SKN_CY(upd78c11_t *cpu)
{
	if (0 == (PSW & CY))
		PSW |= SK;
}

/* 48 1b: 0100 1000 0001 1011 */
void op_SKN_HC(upd78c11_t *cpu)
{
	if (0 == (PSW & HC))
		PSW |= SK;
}

/* 48 1c: 0100 1000 0001 1100 */
void op_SKN_Z(upd78c11_t *cpu)
{
	if (0 == (PSW & Z))
		PSW |= SK;
}

/* 48 21: 0100 1000 0010 0001 */
void op_SLR_A(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | (A & CY);
	A >>= 1;
}

/* 48 22: 0100 1000 0010 0010 */
void op_SLR_B(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | (B & CY);
	B >>= 1;
}

/* 48 23: 0100 1000 0010 0011 */
void op_SLR_C(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | (C & CY);
	C >>= 1;
}

/* 48 25: 0100 1000 0010 0101 */
void op_SLL_A(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | ((A >> 7) & CY);
	A <<= 1;
}

/* 48 26: 0100 1000 0010 0110 */
void op_SLL_B(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | ((B >> 7) & CY);
	B <<= 1;
}

/* 48 27: 0100 1000 0010 0111 */
void op_SLL_C(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | ((C >> 7) & CY);
	C <<= 1;
}

/* 48 28: 0100 1000 0010 1000 */
void op_JEA(upd78c11_t *cpu)
{
	PC = EA;
}

/* 48 29: 0100 1000 0010 1001 */
void op_CALB(upd78c11_t *cpu)
{
	SP--;
	WM( SPD, PCH );
	SP--;
	WM( SPD, PCL );

	PC = BC;
}

/* 48 2a: 0100 1000 0010 1010 */
void op_CLC(upd78c11_t *cpu)
{
	PSW &= ~CY;
}

/* 48 2b: 0100 1000 0010 1011 */
void op_STC(upd78c11_t *cpu)
{
	PSW |= CY;
}

/* 48 2d: 0100 1000 0010 1101 */
void op_MUL_A(upd78c11_t *cpu)
{
	EA = A * A;
}

/* 48 2e: 0100 1000 0010 1110 */
void op_MUL_B(upd78c11_t *cpu)
{
	EA = A * B;
}

/* 48 2f: 0100 1000 0010 1111 */
void op_MUL_C(upd78c11_t *cpu)
{
	EA = A * C;
}

/* 48 31: 0100 1000 0011 0001 */
void op_RLR_A(upd78c11_t *cpu)
{
	uint8_t carry=(PSW&CY)<<7;
	PSW = (PSW & ~CY) | (A & CY);
	A = (A >> 1) | carry;
}

/* 48 32: 0100 1000 0011 0010 */
void op_RLR_B(upd78c11_t *cpu)
{
	uint8_t carry=(PSW&CY)<<7;
	PSW = (PSW & ~CY) | (B & CY);
	B = (B >> 1) | carry;
}

/* 48 33: 0100 1000 0011 0011 */
void op_RLR_C(upd78c11_t *cpu)
{
	uint8_t carry=(PSW&CY)<<7;
	PSW = (PSW & ~CY) | (C & CY);
	C = (C >> 1) | carry;
}

/* 48 35: 0100 1000 0011 0101 */
void op_RLL_A(upd78c11_t *cpu)
{
	uint8_t carry=PSW&CY;
	PSW = (PSW & ~CY) | ((A >> 7) & CY);
	A = (A << 1) | carry;
}

/* 48 36: 0100 1000 0011 0110 */
void op_RLL_B(upd78c11_t *cpu)
{
	uint8_t carry=PSW&CY;
	PSW = (PSW & ~CY) | ((B >> 7) & CY);
	B = (B << 1) | carry;
}

/* 48 37: 0100 1000 0011 0111 */
void op_RLL_C(upd78c11_t *cpu)
{
	uint8_t carry=PSW&CY;
	PSW = (PSW & ~CY) | ((C >> 7) & CY);
	C = (C << 1) | carry;
}

/* 48 38: 0100 1000 0011 1000 */
void op_RLD(upd78c11_t *cpu)
{
	uint8_t m = RM( HL ), tmp;
	tmp = (m << 4) | (A & 0x0f);
	A = (A & 0xf0) | (m >> 4);
	WM( HL, tmp );
}

/* 48 39: 0100 1000 0011 1001 */
void op_RRD(upd78c11_t *cpu)
{
	uint8_t m = RM( HL ), tmp;
	tmp = (A << 4) | (m >> 4);
	A = (A & 0xf0) | (m & 0x0f);
	WM( HL, tmp );
}

/* 48 3a: 0100 1000 0011 1010 */
void op_NEGA(upd78c11_t *cpu)
{
	A = ~A + 1;
}

/* 48 3b: 0100 1000 0011 1011 */
void op_HLT(upd78c11_t *cpu)
{
	cpu->halt = 1;
}

/* 48 3d: 0100 1000 0011 1101 */
void op_DIV_A(upd78c11_t *cpu)
{
	if (A)
	{
		uint8_t remainder;
		remainder = EA % A;
		EA /= A;
		A = remainder;
	}
	else
	{
		A = EAL;
		EA = 0xffff;
	}
}

/* 48 3e: 0100 1000 0011 1110 */
void op_DIV_B(upd78c11_t *cpu)
{
	if (B)
	{
		uint8_t remainder;
		remainder = EA % B;
		EA /= B;
		B = remainder;
	}
	else
	{
		B = EAL;
		EA = 0xffff;
	}
}

/* 48 3f: 0100 1000 0011 1111 */
void op_DIV_C(upd78c11_t *cpu)
{
	if (C)
	{
		uint8_t remainder;
		remainder = EA % C;
		EA /= C;
		C = remainder;
	}
	else
	{
		C = EAL;
		EA = 0xffff;
	}
}

/* 48 40: 0100 1000 0100 0000 */
void op_SKIT_NMI(upd78c11_t *cpu)
{
	if (m_nmi == CLEAR_LINE) // 1 pin level
		PSW |= SK;
	// INTFNMI is not tested or changed
}

/* 48 41: 0100 1000 0100 0001 */
void op_SKIT_FT0(upd78c11_t *cpu)
{
	if (IRR & INTFT0)
		PSW |= SK;
	IRR &= ~INTFT0;
}

/* 48 42: 0100 1000 0100 0010 */
void op_SKIT_FT1(upd78c11_t *cpu)
{
	if (IRR & INTFT1)
		PSW |= SK;
	IRR &= ~INTFT1;
}

/* 48 43: 0100 1000 0100 0011 */
void op_SKIT_F1(upd78c11_t *cpu)
{
	if (IRR & INTF1)
		PSW |= SK;
	IRR &= ~INTF1;
}

/* 48 44: 0100 1000 0100 0100 */
void op_SKIT_F2(upd78c11_t *cpu)
{
	if (IRR & INTF2)
		PSW |= SK;
	IRR &= ~INTF2;
}

/* 48 45: 0100 1000 0100 0101 */
void op_SKIT_FE0(upd78c11_t *cpu)
{
	if (IRR & INTFE0)
		PSW |= SK;
	IRR &= ~INTFE0;
}

/* 48 46: 0100 1000 0100 0110 */
void op_SKIT_FE1(upd78c11_t *cpu)
{
	if (IRR & INTFE1)
		PSW |= SK;
	IRR &= ~INTFE1;
}

/* 48 47: 0100 1000 0100 0111 */
void op_SKIT_FEIN(upd78c11_t *cpu)
{
	if (IRR & INTFEIN)
		PSW |= SK;
	IRR &= ~INTFEIN;
}

/* 48 48: 0100 1000 0100 1000 */
void op_SKIT_FAD(upd78c11_t *cpu)
{
	if (IRR & INTFAD)
		PSW |= SK;
	IRR &= ~INTFAD;
}

/* 48 49: 0100 1000 0100 1001 */
void op_SKIT_FSR(upd78c11_t *cpu)
{
	if (IRR & INTFSR)
		PSW |= SK;
	IRR &= ~INTFSR;
}

/* 48 4a: 0100 1000 0100 1010 */
void op_SKIT_FST(upd78c11_t *cpu)
{
	if (IRR & INTFST)
		PSW |= SK;
	IRR &= ~INTFST;
}

/* 48 4b: 0100 1000 0100 1011 */
void op_SKIT_ER(upd78c11_t *cpu)
{
	if (IRR & INTER)
		PSW |= SK;
	IRR &= ~INTER;
}

/* 48 4c: 0100 1000 0100 1100 */
void op_SKIT_OV(upd78c11_t *cpu)
{
	if (IRR & INTOV)
		PSW |= SK;
	IRR &= ~INTOV;
}

/* 48 50: 0100 1000 0101 0000 */
void op_SKIT_AN4(upd78c11_t *cpu)
{
	if (ITF & INTAN4)
		PSW |= SK;
	ITF &= ~INTAN4;
}

/* 48 51: 0100 1000 0101 0001 */
void op_SKIT_AN5(upd78c11_t *cpu)
{
	if (ITF & INTAN5)
		PSW |= SK;
	ITF &= ~INTAN5;
}

/* 48 52: 0100 1000 0101 0010 */
void op_SKIT_AN6(upd78c11_t *cpu)
{
	if (ITF & INTAN6)
		PSW |= SK;
	ITF &= ~INTAN6;
}

/* 48 53: 0100 1000 0101 0011 */
void op_SKIT_AN7(upd78c11_t *cpu)
{
	if (ITF & INTAN7)
		PSW |= SK;
	ITF &= ~INTAN7;
}

/* 48 54: 0100 1000 0101 0100 */
void op_SKIT_SB(upd78c11_t *cpu)
{
	if (ITF & INTSB)
		PSW |= SK;
	ITF &= ~INTSB;
}

/* 48 60: 0100 1000 0110 0000 */
void op_SKNIT_NMI(upd78c11_t *cpu)
{
	if (m_nmi == ASSERT_LINE) // 0 pin level
		PSW |= SK;
	// INTFNMI is not tested or changed
}

/* 48 61: 0100 1000 0110 0001 */
void op_SKNIT_FT0(upd78c11_t *cpu)
{
	if (0 == (IRR & INTFT0))
		PSW |= SK;
	IRR &= ~INTFT0;
}

/* 48 62: 0100 1000 0110 0010 */
void op_SKNIT_FT1(upd78c11_t *cpu)
{
	if (0 == (IRR & INTFT1))
		PSW |= SK;
	IRR &= ~INTFT1;
}

/* 48 63: 0100 1000 0110 0011 */
void op_SKNIT_F1(upd78c11_t *cpu)
{
	if (0 == (IRR & INTF1))
		PSW |= SK;
	IRR &= ~INTF1;
}

/* 48 64: 0100 1000 0110 0100 */
void op_SKNIT_F2(upd78c11_t *cpu)
{
	if (0 == (IRR & INTF2))
		PSW |= SK;
	IRR &= ~INTF2;
}

/* 48 65: 0100 1000 0110 0101 */
void op_SKNIT_FE0(upd78c11_t *cpu)
{
	if (0 == (IRR & INTFE0))
		PSW |= SK;
	IRR &= ~INTFE0;
}

/* 48 66: 0100 1000 0110 0110 */
void op_SKNIT_FE1(upd78c11_t *cpu)
{
	if (0 == (IRR & INTFE1))
		PSW |= SK;
	IRR &= ~INTFE1;
}

/* 48 67: 0100 1000 0110 0111 */
void op_SKNIT_FEIN(upd78c11_t *cpu)
{
	if (0 == (IRR & INTFEIN))
		PSW |= SK;
	IRR &= ~INTFEIN;
}

/* 48 68: 0100 1000 0110 1000 */
void op_SKNIT_FAD(upd78c11_t *cpu)
{
	if (0 == (IRR & INTFAD))
		PSW |= SK;
	IRR &= ~INTFAD;
}

/* 48 69: 0100 1000 0110 1001 */
void op_SKNIT_FSR(upd78c11_t *cpu)
{
	if (0 == (IRR & INTFSR))
		PSW |= SK;
	IRR &= ~INTFSR;
}

/* 48 6a: 0100 1000 0110 1010 */
void op_SKNIT_FST(upd78c11_t *cpu)
{
	if (0 == (IRR & INTFST))
		PSW |= SK;
	IRR &= ~INTFST;
}

/* 48 6b: 0100 1000 0110 1011 */
void op_SKNIT_ER(upd78c11_t *cpu)
{
	if (0 == (IRR & INTER))
		PSW |= SK;
	IRR &= ~INTER;
}

/* 48 6c: 0100 1000 0110 1100 */
void op_SKNIT_OV(upd78c11_t *cpu)
{
	if (0 == (IRR & INTOV))
		PSW |= SK;
	IRR &= ~INTOV;
}

/* 48 70: 0100 1000 0111 0000 */
void op_SKNIT_AN4(upd78c11_t *cpu)
{
	if (0 == (ITF & INTAN4))
		PSW |= SK;
	ITF &= ~INTAN4;
}

/* 48 71: 0100 1000 0111 0001 */
void op_SKNIT_AN5(upd78c11_t *cpu)
{
	if (0 == (ITF & INTAN5))
		PSW |= SK;
	ITF &= ~INTAN5;
}

/* 48 72: 0100 1000 0111 0010 */
void op_SKNIT_AN6(upd78c11_t *cpu)
{
	if (0 == (ITF & INTAN6))
		PSW |= SK;
	ITF &= ~INTAN6;
}

/* 48 73: 0100 1000 0111 0011 */
void op_SKNIT_AN7(upd78c11_t *cpu)
{
	if (0 == (ITF & INTAN7))
		PSW |= SK;
	ITF &= ~INTAN7;
}

/* 48 74: 0100 1000 0111 0100 */
void op_SKNIT_SB(upd78c11_t *cpu)
{
	if (0 == (ITF & INTSB))
		PSW |= SK;
	ITF &= ~INTSB;
}

/* 48 82: 0100 1000 1000 0010 */
void op_LDEAX_D(upd78c11_t *cpu)
{
	EAL = RM( DE );
	EAH = RM( DE + 1 );
}

/* 48 83: 0100 1000 1000 0011 */
void op_LDEAX_H(upd78c11_t *cpu)
{
	EAL = RM( HL );
	EAH = RM( HL + 1 );
}

/* 48 84: 0100 1000 1000 0100 */
void op_LDEAX_Dp(upd78c11_t *cpu)
{
	EAL = RM( DE );
	EAH = RM( DE + 1 );
	DE += 2;
}

/* 48 85: 0100 1000 1000 0101 */
void op_LDEAX_Hp(upd78c11_t *cpu)
{
	EAL = RM( HL );
	EAH = RM( HL + 1 );
	HL += 2;
}

/* 48 8b: 0100 1000 1000 1011 xxxx xxxx */
void op_LDEAX_D_xx(upd78c11_t *cpu)
{
	uint16_t ea;
	RDOPARG( ea );
	ea += DE;
	EAL = RM( ea );
	EAH = RM( ea + 1 );
}

/* 48 8c: 0100 1000 1000 1100 */
void op_LDEAX_H_A(upd78c11_t *cpu)
{
	uint16_t ea = HL + A;
	EAL = RM( ea );
	EAH = RM( ea + 1 );
}

/* 48 8d: 0100 1000 1000 1101 */
void op_LDEAX_H_B(upd78c11_t *cpu)
{
	uint16_t ea = HL + B;
	EAL = RM( ea );
	EAH = RM( ea + 1 );
}

/* 48 8e: 0100 1000 1000 1110 */
void op_LDEAX_H_EA(upd78c11_t *cpu)
{
	uint16_t ea = HL + EA;
	EAL = RM( ea );
	EAH = RM( ea + 1 );
}

/* 48 8f: 0100 1000 1000 1111 xxxx xxxx */
void op_LDEAX_H_xx(upd78c11_t *cpu)
{
	uint16_t ea;
	RDOPARG( ea );
	ea += HL;
	EAL = RM( ea );
	EAH = RM( ea + 1 );
}

/* 48 92: 0100 1000 1000 0010 */
void op_STEAX_D(upd78c11_t *cpu)
{
	WM( DE, EAL );
	WM( DE + 1, EAH );
}

/* 48 93: 0100 1000 1000 0011 */
void op_STEAX_H(upd78c11_t *cpu)
{
	WM( HL, EAL );
	WM( HL + 1, EAH );
}

/* 48 94: 0100 1000 1000 0100 */
void op_STEAX_Dp(upd78c11_t *cpu)
{
	WM( DE, EAL );
	WM( DE + 1, EAH );
	DE += 2;
}

/* 48 95: 0100 1000 1000 0101 */
void op_STEAX_Hp(upd78c11_t *cpu)
{
	WM( HL, EAL );
	WM( HL + 1, EAH );
	HL += 2;
}

/* 48 9b: 0100 1000 1000 1011 xxxx xxxx */
void op_STEAX_D_xx(upd78c11_t *cpu)
{
	uint16_t ea;
	RDOPARG( ea );
	ea += DE;
	WM( ea, EAL );
	WM( ea + 1, EAH );
}

/* 48 9c: 0100 1000 1000 1100 */
void op_STEAX_H_A(upd78c11_t *cpu)
{
	uint16_t ea = HL + A;
	WM( ea, EAL );
	WM( ea + 1, EAH );
}

/* 48 9d: 0100 1000 1000 1101 */
void op_STEAX_H_B(upd78c11_t *cpu)
{
	uint16_t ea = HL + B;
	WM( ea, EAL );
	WM( ea + 1, EAH );
}

/* 48 9e: 0100 1000 1000 1110 */
void op_STEAX_H_EA(upd78c11_t *cpu)
{
	uint16_t ea = HL + EA;
	WM( ea, EAL );
	WM( ea + 1, EAH );
}

/* 48 9f: 0100 1000 1000 1111 xxxx xxxx */
void op_STEAX_H_xx(upd78c11_t *cpu)
{
	uint16_t ea;
	RDOPARG( ea );
	ea += HL;
	WM( ea, EAL );
	WM( ea + 1, EAH );
}

/* 48 a0: 0100 1000 1010 0000 */
void op_DSLR_EA(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | (EA & CY);
	EA >>= 1;
}

/* 48 a4: 0100 1000 1010 0100 */
void op_DSLL_EA(upd78c11_t *cpu)
{
	PSW = (PSW & ~CY) | ((EA >> 15) & CY);
	EA <<= 1;
}

/* 48 a8: 0100 1000 1010 1000 */
void op_TABLE(upd78c11_t *cpu)
{
	uint16_t ea = PC + A + 1;
	C = RM( ea );
	B = RM( ea + 1 );
}

/* 48 b0: 0100 1000 1011 0000 */
void op_DRLR_EA(upd78c11_t *cpu)
{
	uint8_t carry=PSW&CY;
	PSW = (PSW & ~CY) | (EA & CY);
	EA = (EA >> 1) | (carry << 15);
}

/* 48 b4: 0100 1000 1011 0100 */
void op_DRLL_EA(upd78c11_t *cpu)
{
	uint8_t carry=PSW&CY;
	PSW = (PSW & ~CY) | ((EA >> 15) & CY);
	EA = (EA << 1) | carry;
}

/* 48 bb: 0100 1000 1011 1011 */
void op_STOP(upd78c11_t *cpu)
{
	int cycles = (cpu->icount / 4) * 4;
	cpu->icount -= cycles;
	upd78c11_handle_timers(cpu, cycles);
	PC -= 2;
}

/* 48 c0: 0100 1000 1100 0000 */
void op_DMOV_EA_ECNT(upd78c11_t *cpu)
{
	EA = ECNT;
}

/* 48 c1: 0100 1000 1100 0001 */
void op_DMOV_EA_ECPT(upd78c11_t *cpu)
{
	EA = ECPT;
}

/* 48 d2: 0100 1000 1101 0010 */
void op_DMOV_ETM0_EA(upd78c11_t *cpu)
{
	ETM0 = EA;
}

/* 48 d3: 0100 1000 1101 0011 */
void op_DMOV_ETM1_EA(upd78c11_t *cpu)
{
	ETM1 = EA;
}

/* prefix 4C */
/* 4c c0: 0100 1100 1100 0000 */
void op_MOV_A_PA(upd78c11_t *cpu)
{
	A = RP( UPD7810_PORTA );
}

/* 4c c1: 0100 1100 1100 0001 */
void op_MOV_A_PB(upd78c11_t *cpu)
{
	A = RP( UPD7810_PORTB );
}

/* 4c c2: 0100 1100 1100 0010 */
void op_MOV_A_PC(upd78c11_t *cpu)
{
	A = RP( UPD7810_PORTC );
}

/* 4c c3: 0100 1100 1100 0011 */
void op_MOV_A_PD(upd78c11_t *cpu)
{
	A = RP( UPD7810_PORTD );
}

/* 4c c5: 0100 1100 1100 0101 */
void op_MOV_A_PF(upd78c11_t *cpu)
{
	A = RP( UPD7810_PORTF );
}

/* 4c c6: 0100 1100 1100 0110 */
void op_MOV_A_MKH(upd78c11_t *cpu)
{
	A = MKH;
}

/* 4c c7: 0100 1100 1100 0111 */
void op_MOV_A_MKL(upd78c11_t *cpu)
{
	A = MKL;
}

/* 4c c8: 0100 1100 1100 1000 */
void op_MOV_A_ANM(upd78c11_t *cpu)
{
	A = ANM;
}

/* 4c c9: 0100 1100 1100 1001 */
void op_MOV_A_SMH(upd78c11_t *cpu)
{
	A = SMH;
}

/* 4c cb: 0100 1100 1100 1011 */
void op_MOV_A_EOM(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	A = eom;
}

/* 4c cd: 0100 1100 1100 1101 */
void op_MOV_A_TMM(upd78c11_t *cpu)
{
	A = TMM;
}

/* 4c ce: 0100 1100 1110 0000 (7807 only) */
void op_MOV_A_PT(upd78c11_t *cpu)
{
	A = RP( UPD7807_PORTT );
}

/* 4c d9: 0100 1100 1101 1001 */
void op_MOV_A_RXB(upd78c11_t *cpu)
{
	A = RXB;
}

/* 4c e0: 0100 1100 1110 0000 */
void op_MOV_A_CR0(upd78c11_t *cpu)
{
	A = CR[0];
}

/* 4c e1: 0100 1100 1110 0001 */
void op_MOV_A_CR1(upd78c11_t *cpu)
{
	A = CR[1];
}

/* 4c e2: 0100 1100 1110 0010 */
void op_MOV_A_CR2(upd78c11_t *cpu)
{
	A = CR[2];
}

/* 4c e3: 0100 1100 1110 0011 */
void op_MOV_A_CR3(upd78c11_t *cpu)
{
	A = CR[3];
}

/* prefix 4D */
/* 4d c0: 0100 1101 1100 0000 */
void op_MOV_PA_A(upd78c11_t *cpu)
{
	WP( UPD7810_PORTA, A );
}

/* 4d c1: 0100 1101 1100 0001 */
void op_MOV_PB_A(upd78c11_t *cpu)
{
	WP( UPD7810_PORTB, A );
}

/* 4d c2: 0100 1101 1100 0010 */
void op_MOV_PC_A(upd78c11_t *cpu)
{
	WP( UPD7810_PORTC, A );
}

/* 4d c3: 0100 1101 1100 0011 */
void op_MOV_PD_A(upd78c11_t *cpu)
{
	WP( UPD7810_PORTD, A );
}

/* 4d c5: 0100 1101 1100 0101 */
void op_MOV_PF_A(upd78c11_t *cpu)
{
	WP( UPD7810_PORTF, A );
}

/* 4d c6: 0100 1101 1100 0110 */
void op_MOV_MKH_A(upd78c11_t *cpu)
{
	MKH = A;
}

/* 4d c7: 0100 1101 1100 0111 */
void op_MOV_MKL_A(upd78c11_t *cpu)
{
	MKL = A;
}

/* 4d c8: 0100 1101 1100 1000 */
void op_MOV_ANM_A(upd78c11_t *cpu)
{
	ANM = A;
}

/* 4d c9: 0100 1101 1100 1001 */
void op_MOV_SMH_A(upd78c11_t *cpu)
{
	write_smh(A);
}

/* 4d ca: 0100 1101 1100 1010 */
void op_MOV_SML_A(upd78c11_t *cpu)
{
	SML = A;
}

/* 4d cb: 0100 1101 1100 1011 */
void op_MOV_EOM_A(upd78c11_t *cpu)
{
	EOM = A;
	upd7810_write_EOM();
}

/* 4d cc: 0100 1101 1100 1100 */
void op_MOV_ETMM_A(upd78c11_t *cpu)
{
	ETMM = A;
}

/* 4d cd: 0100 1101 1100 1101 */
void op_MOV_TMM_A(upd78c11_t *cpu)
{
	TMM = A;
}

/* 4d d0: 0100 1101 1101 0000 */
void op_MOV_MM_A(upd78c11_t *cpu)
{
	MM = A;

	if (BIT(A, 3))
		((void)0);
	else
		((void)0);
}

/* 4d d1: 0100 1101 1101 0001 */
void op_MOV_MCC_A(upd78c11_t *cpu)
{
	if (MCC == A)
		return;
	MCC = A;
	WP(UPD7810_PORTC, m_pc_out);
}

/* 4d d2: 0100 1101 1101 0010 */
void op_MOV_MA_A(upd78c11_t *cpu)
{
	if (MA == A)
		return;
	MA = A;
	WP(UPD7810_PORTA, m_pa_out);
}

/* 4d d3: 0100 1101 1101 0011 */
void op_MOV_MB_A(upd78c11_t *cpu)
{
	if (MB == A)
		return;
	MB = A;
	WP(UPD7810_PORTB, m_pb_out);
}

/* 4d d4: 0100 1101 1101 0100 */
void op_MOV_MC_A(upd78c11_t *cpu)
{
	if (MC == A)
		return;
	MC = A;
	WP(UPD7810_PORTC, m_pc_out);
}

/* 4d d7: 0100 1101 1101 0111 */
void op_MOV_MF_A(upd78c11_t *cpu)
{
	if (MF == A)
		return;
	MF = A;
	WP(UPD7810_PORTF, m_pf_out);
}

/* 4d d8: 0100 1101 1101 1000 */
void op_MOV_TXB_A(upd78c11_t *cpu)
{
	TXB = A;
	upd7810_write_TXB();
}

/* 4d da: 0100 1101 1101 1010 */
void op_MOV_TM0_A(upd78c11_t *cpu)
{
	TM0 = A;
}

/* 4d db: 0100 1101 1101 1011 */
void op_MOV_TM1_A(upd78c11_t *cpu)
{
	TM1 = A;
}

/* 4d e5: 0100 1101 1110 0101 (7807 only) */
void op_MOV_MT_A(upd78c11_t *cpu)
{
	MT = A;
}

/* 4d e8: 0100 1101 1110 1000 */
void op_MOV_ZCM_A(upd78c11_t *cpu)
{
	ZCM = A;
}

/* prefix 60 */
/* 60 08: 0110 0000 0000 1000 */
void op_ANA_V_A(upd78c11_t *cpu)
{
	V &= A;
	SET_Z(V);
}

/* 60 09: 0110 0000 0000 1001 */
void op_ANA_A_A(upd78c11_t *cpu)
{
	A &= A;
	SET_Z(A);
}

/* 60 0a: 0110 0000 0000 1010 */
void op_ANA_B_A(upd78c11_t *cpu)
{
	B &= A;
	SET_Z(B);
}

/* 60 0b: 0110 0000 0000 1011 */
void op_ANA_C_A(upd78c11_t *cpu)
{
	C &= A;
	SET_Z(C);
}

/* 60 0c: 0110 0000 0000 1100 */
void op_ANA_D_A(upd78c11_t *cpu)
{
	D &= A;
	SET_Z(D);
}

/* 60 0d: 0110 0000 0000 1101 */
void op_ANA_E_A(upd78c11_t *cpu)
{
	E &= A;
	SET_Z(E);
}

/* 60 0e: 0110 0000 0000 1110 */
void op_ANA_H_A(upd78c11_t *cpu)
{
	H &= A;
	SET_Z(H);
}

/* 60 0f: 0110 0000 0000 1111 */
void op_ANA_L_A(upd78c11_t *cpu)
{
	L &= A;
	SET_Z(L);
}

/* 60 10: 0110 0000 0001 0000 */
void op_XRA_V_A(upd78c11_t *cpu)
{
	V ^= A;
	SET_Z(V);
}

/* 60 11: 0110 0000 0001 0001 */
void op_XRA_A_A(upd78c11_t *cpu)
{
	A ^= A;
	SET_Z(A);
}

/* 60 12: 0110 0000 0001 0010 */
void op_XRA_B_A(upd78c11_t *cpu)
{
	B ^= A;
	SET_Z(B);
}

/* 60 13: 0110 0000 0001 0011 */
void op_XRA_C_A(upd78c11_t *cpu)
{
	C ^= A;
	SET_Z(C);
}

/* 60 14: 0110 0000 0001 0100 */
void op_XRA_D_A(upd78c11_t *cpu)
{
	D ^= A;
	SET_Z(D);
}

/* 60 15: 0110 0000 0001 0101 */
void op_XRA_E_A(upd78c11_t *cpu)
{
	E ^= A;
	SET_Z(E);
}

/* 60 16: 0110 0000 0001 0110 */
void op_XRA_H_A(upd78c11_t *cpu)
{
	H ^= A;
	SET_Z(H);
}

/* 60 17: 0110 0000 0001 0111 */
void op_XRA_L_A(upd78c11_t *cpu)
{
	L ^= A;
	SET_Z(L);
}

/* 60 18: 0110 0000 0001 1000 */
void op_ORA_V_A(upd78c11_t *cpu)
{
	V |= A;
	SET_Z(V);
}

/* 60 19: 0110 0000 0001 1001 */
void op_ORA_A_A(upd78c11_t *cpu)
{
	A |= A;
	SET_Z(A);
}

/* 60 1a: 0110 0000 0001 1010 */
void op_ORA_B_A(upd78c11_t *cpu)
{
	B |= A;
	SET_Z(B);
}

/* 60 1b: 0110 0000 0001 1011 */
void op_ORA_C_A(upd78c11_t *cpu)
{
	C |= A;
	SET_Z(C);
}

/* 60 1c: 0110 0000 0001 1100 */
void op_ORA_D_A(upd78c11_t *cpu)
{
	D |= A;
	SET_Z(D);
}

/* 60 1d: 0110 0000 0001 1101 */
void op_ORA_E_A(upd78c11_t *cpu)
{
	E |= A;
	SET_Z(E);
}

/* 60 1e: 0110 0000 0001 1110 */
void op_ORA_H_A(upd78c11_t *cpu)
{
	H |= A;
	SET_Z(H);
}

/* 60 1f: 0110 0000 0001 1111 */
void op_ORA_L_A(upd78c11_t *cpu)
{
	L |= A;
	SET_Z(L);
}

/* 60 20: 0110 0000 0010 0000 */
void op_ADDNC_V_A(upd78c11_t *cpu)
{
	uint8_t tmp = V + A;
	ZHC_ADD( tmp, V, 0 );
	V = tmp;
	SKIP_NC;
}

/* 60 21: 0110 0000 0010 0001 */
void op_ADDNC_A_A(upd78c11_t *cpu)
{
	uint8_t tmp = A + A;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 22: 0110 0000 0010 0010 */
void op_ADDNC_B_A(upd78c11_t *cpu)
{
	uint8_t tmp = B + A;
	ZHC_ADD( tmp, B, 0 );
	B = tmp;
	SKIP_NC;
}

/* 60 23: 0110 0000 0010 0011 */
void op_ADDNC_C_A(upd78c11_t *cpu)
{
	uint8_t tmp = C + A;
	ZHC_ADD( tmp, C, 0 );
	C = tmp;
	SKIP_NC;
}

/* 60 24: 0110 0000 0010 0100 */
void op_ADDNC_D_A(upd78c11_t *cpu)
{
	uint8_t tmp = D + A;
	ZHC_ADD( tmp, D, 0 );
	D = tmp;
	SKIP_NC;
}

/* 60 25: 0110 0000 0010 0101 */
void op_ADDNC_E_A(upd78c11_t *cpu)
{
	uint8_t tmp = E + A;
	ZHC_ADD( tmp, E, 0 );
	E = tmp;
	SKIP_NC;
}

/* 60 26: 0110 0000 0010 0110 */
void op_ADDNC_H_A(upd78c11_t *cpu)
{
	uint8_t tmp = H + A;
	ZHC_ADD( tmp, H, 0 );
	H = tmp;
	SKIP_NC;
}

/* 60 27: 0110 0000 0010 0111 */
void op_ADDNC_L_A(upd78c11_t *cpu)
{
	uint8_t tmp = L + A;
	ZHC_ADD( tmp, L, 0 );
	L = tmp;
	SKIP_NC;
}

/* 60 28: 0110 0000 0010 1000 */
void op_GTA_V_A(upd78c11_t *cpu)
{
	uint16_t tmp = V - A - 1;
	ZHC_SUB( tmp, V, 0 );
	SKIP_NC;
}

/* 60 29: 0110 0000 0010 1001 */
void op_GTA_A_A(upd78c11_t *cpu)
{
	uint16_t tmp = A - A - 1;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 60 2a: 0110 0000 0010 1010 */
void op_GTA_B_A(upd78c11_t *cpu)
{
	uint16_t tmp = B - A - 1;
	ZHC_SUB( tmp, B, 0 );
	SKIP_NC;
}

/* 60 2b: 0110 0000 0010 1011 */
void op_GTA_C_A(upd78c11_t *cpu)
{
	uint16_t tmp = C - A - 1;
	ZHC_SUB( tmp, C, 0 );
	SKIP_NC;
}

/* 60 2c: 0110 0000 0010 1100 */
void op_GTA_D_A(upd78c11_t *cpu)
{
	uint16_t tmp = D - A - 1;
	ZHC_SUB( tmp, D, 0 );
	SKIP_NC;
}

/* 60 2d: 0110 0000 0010 1101 */
void op_GTA_E_A(upd78c11_t *cpu)
{
	uint16_t tmp = E - A - 1;
	ZHC_SUB( tmp, E, 0 );
	SKIP_NC;
}

/* 60 2e: 0110 0000 0010 1110 */
void op_GTA_H_A(upd78c11_t *cpu)
{
	uint16_t tmp = H - A - 1;
	ZHC_SUB( tmp, H, 0 );
	SKIP_NC;
}

/* 60 2f: 0110 0000 0010 1111 */
void op_GTA_L_A(upd78c11_t *cpu)
{
	uint16_t tmp = L - A - 1;
	ZHC_SUB( tmp, L, 0 );
	SKIP_NC;
}

/* 60 30: 0110 0000 0011 0000 */
void op_SUBNB_V_A(upd78c11_t *cpu)
{
	uint8_t tmp = V - A;
	ZHC_SUB( tmp, V, 0 );
	V = tmp;
	SKIP_NC;
}

/* 60 31: 0110 0000 0011 0001 */
void op_SUBNB_A_A(upd78c11_t *cpu)
{
	uint8_t tmp = A - A;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 32: 0110 0000 0011 0010 */
void op_SUBNB_B_A(upd78c11_t *cpu)
{
	uint8_t tmp = B - A;
	ZHC_SUB( tmp, B, 0 );
	B = tmp;
	SKIP_NC;
}

/* 60 33: 0110 0000 0011 0011 */
void op_SUBNB_C_A(upd78c11_t *cpu)
{
	uint8_t tmp = C - A;
	ZHC_SUB( tmp, C, 0 );
	C = tmp;
	SKIP_NC;
}

/* 60 34: 0110 0000 0011 0100 */
void op_SUBNB_D_A(upd78c11_t *cpu)
{
	uint8_t tmp = D - A;
	ZHC_SUB( tmp, D, 0 );
	D = tmp;
	SKIP_NC;
}

/* 60 35: 0110 0000 0011 0101 */
void op_SUBNB_E_A(upd78c11_t *cpu)
{
	uint8_t tmp = E - A;
	ZHC_SUB( tmp, E, 0 );
	E = tmp;
	SKIP_NC;
}

/* 60 36: 0110 0000 0011 0110 */
void op_SUBNB_H_A(upd78c11_t *cpu)
{
	uint8_t tmp = H - A;
	ZHC_SUB( tmp, H, 0 );
	H = tmp;
	SKIP_NC;
}

/* 60 37: 0110 0000 0011 0111 */
void op_SUBNB_L_A(upd78c11_t *cpu)
{
	uint8_t tmp = L - A;
	ZHC_SUB( tmp, L, 0 );
	L = tmp;
	SKIP_NC;
}

/* 60 38: 0110 0000 0011 1000 */
void op_LTA_V_A(upd78c11_t *cpu)
{
	uint8_t tmp = V - A;
	ZHC_SUB( tmp, V, 0 );
	SKIP_CY;
}

/* 60 39: 0110 0000 0011 1001 */
void op_LTA_A_A(upd78c11_t *cpu)
{
	uint8_t tmp = A - A;
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 60 3a: 0110 0000 0011 1010 */
void op_LTA_B_A(upd78c11_t *cpu)
{
	uint8_t tmp = B - A;
	ZHC_SUB( tmp, B, 0 );
	SKIP_CY;
}

/* 60 3b: 0110 0000 0011 1011 */
void op_LTA_C_A(upd78c11_t *cpu)
{
	uint8_t tmp = C - A;
	ZHC_SUB( tmp, C, 0 );
	SKIP_CY;
}

/* 60 3c: 0110 0000 0011 1100 */
void op_LTA_D_A(upd78c11_t *cpu)
{
	uint8_t tmp = D - A;
	ZHC_SUB( tmp, D, 0 );
	SKIP_CY;
}

/* 60 3d: 0110 0000 0011 1101 */
void op_LTA_E_A(upd78c11_t *cpu)
{
	uint8_t tmp = E - A;
	ZHC_SUB( tmp, E, 0 );
	SKIP_CY;
}

/* 60 3e: 0110 0000 0011 1110 */
void op_LTA_H_A(upd78c11_t *cpu)
{
	uint8_t tmp = H - A;
	ZHC_SUB( tmp, H, 0 );
	SKIP_CY;
}

/* 60 3f: 0110 0000 0011 1111 */
void op_LTA_L_A(upd78c11_t *cpu)
{
	uint8_t tmp = L - A;
	ZHC_SUB( tmp, L, 0 );
	SKIP_CY;
}

/* 60 40: 0110 0000 0100 0000 */
void op_ADD_V_A(upd78c11_t *cpu)
{
	uint8_t tmp = V + A;
	ZHC_ADD( tmp, V, 0 );
	V = tmp;
}

/* 60 41: 0110 0000 0100 0001 */
void op_ADD_A_A(upd78c11_t *cpu)
{
	uint8_t tmp = A + A;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 60 42: 0110 0000 0100 0010 */
void op_ADD_B_A(upd78c11_t *cpu)
{
	uint8_t tmp = B + A;
	ZHC_ADD( tmp, B, 0 );
	B = tmp;
}

/* 60 43: 0110 0000 0100 0011 */
void op_ADD_C_A(upd78c11_t *cpu)
{
	uint8_t tmp = C + A;
	ZHC_ADD( tmp, C, 0 );
	C = tmp;
}

/* 60 44: 0110 0000 0100 0100 */
void op_ADD_D_A(upd78c11_t *cpu)
{
	uint8_t tmp = D + A;
	ZHC_ADD( tmp, D, 0 );
	D = tmp;
}

/* 60 45: 0110 0000 0100 0101 */
void op_ADD_E_A(upd78c11_t *cpu)
{
	uint8_t tmp = E + A;
	ZHC_ADD( tmp, E, 0 );
	E = tmp;
}

/* 60 46: 0110 0000 0100 0110 */
void op_ADD_H_A(upd78c11_t *cpu)
{
	uint8_t tmp = H + A;
	ZHC_ADD( tmp, H, 0 );
	H = tmp;
}

/* 60 47: 0110 0000 0100 0111 */
void op_ADD_L_A(upd78c11_t *cpu)
{
	uint8_t tmp = L + A;
	ZHC_ADD( tmp, L, 0 );
	L = tmp;
}

/* 60 50: 0110 0000 0101 0000 */
void op_ADC_V_A(upd78c11_t *cpu)
{
	uint8_t tmp = V + A + (PSW & CY);
	ZHC_ADD( tmp, V, (PSW & CY) );
	V = tmp;
}

/* 60 51: 0110 0000 0101 0001 */
void op_ADC_A_A(upd78c11_t *cpu)
{
	uint8_t tmp = A + A + (PSW & CY);
	ZHC_ADD( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 52: 0110 0000 0101 0010 */
void op_ADC_B_A(upd78c11_t *cpu)
{
	uint8_t tmp = B + A + (PSW & CY);
	ZHC_ADD( tmp, B, (PSW & CY) );
	B = tmp;
}

/* 60 53: 0110 0000 0101 0011 */
void op_ADC_C_A(upd78c11_t *cpu)
{
	uint8_t tmp = C + A + (PSW & CY);
	ZHC_ADD( tmp, C, (PSW & CY) );
	C = tmp;
}

/* 60 54: 0110 0000 0101 0100 */
void op_ADC_D_A(upd78c11_t *cpu)
{
	uint8_t tmp = D + A + (PSW & CY);
	ZHC_ADD( tmp, D, (PSW & CY) );
	D = tmp;
}

/* 60 55: 0110 0000 0101 0101 */
void op_ADC_E_A(upd78c11_t *cpu)
{
	uint8_t tmp = E + A + (PSW & CY);
	ZHC_ADD( tmp, E, (PSW & CY) );
	E = tmp;
}

/* 60 56: 0110 0000 0101 0110 */
void op_ADC_H_A(upd78c11_t *cpu)
{
	uint8_t tmp = H + A + (PSW & CY);
	ZHC_ADD( tmp, H, (PSW & CY) );
	H = tmp;
}

/* 60 57: 0110 0000 0101 0111 */
void op_ADC_L_A(upd78c11_t *cpu)
{
	uint8_t tmp = L + A + (PSW & CY);
	ZHC_ADD( tmp, L, (PSW & CY) );
	L = tmp;
}

/* 60 60: 0110 0000 0110 0000 */
void op_SUB_V_A(upd78c11_t *cpu)
{
	uint8_t tmp = V - A;
	ZHC_SUB( tmp, V, 0 );
	V = tmp;
}

/* 60 61: 0110 0000 0110 0001 */
void op_SUB_A_A(upd78c11_t *cpu)
{
	uint8_t tmp = A - A;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
}

/* 60 62: 0110 0000 0110 0010 */
void op_SUB_B_A(upd78c11_t *cpu)
{
	uint8_t tmp = B - A;
	ZHC_SUB( tmp, B, 0 );
	B = tmp;
}

/* 60 63: 0110 0000 0110 0011 */
void op_SUB_C_A(upd78c11_t *cpu)
{
	uint8_t tmp = C - A;
	ZHC_SUB( tmp, C, 0 );
	C = tmp;
}

/* 60 64: 0110 0000 0110 0100 */
void op_SUB_D_A(upd78c11_t *cpu)
{
	uint8_t tmp = D - A;
	ZHC_SUB( tmp, D, 0 );
	D = tmp;
}

/* 60 65: 0110 0000 0110 0101 */
void op_SUB_E_A(upd78c11_t *cpu)
{
	uint8_t tmp = E - A;
	ZHC_SUB( tmp, E, 0 );
	E = tmp;
}

/* 60 66: 0110 0000 0110 0110 */
void op_SUB_H_A(upd78c11_t *cpu)
{
	uint8_t tmp = H - A;
	ZHC_SUB( tmp, H, 0 );
	H = tmp;
}

/* 60 67: 0110 0000 0110 0111 */
void op_SUB_L_A(upd78c11_t *cpu)
{
	uint8_t tmp = L - A;
	ZHC_SUB( tmp, L, 0 );
	L = tmp;
}

/* 60 68: 0110 0000 0110 1000 */
void op_NEA_V_A(upd78c11_t *cpu)
{
	uint8_t tmp = V - A;
	ZHC_SUB( tmp, V, 0 );
	SKIP_NZ;
}

/* 60 69: 0110 0000 0110 1001 */
void op_NEA_A_A(upd78c11_t *cpu)
{
	uint8_t tmp = A - A;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 60 6a: 0110 0000 0110 1010 */
void op_NEA_B_A(upd78c11_t *cpu)
{
	uint8_t tmp = B - A;
	ZHC_SUB( tmp, B, 0 );
	SKIP_NZ;
}

/* 60 6b: 0110 0000 0110 1011 */
void op_NEA_C_A(upd78c11_t *cpu)
{
	uint8_t tmp = C - A;
	ZHC_SUB( tmp, C, 0 );
	SKIP_NZ;
}

/* 60 6c: 0110 0000 0110 1100 */
void op_NEA_D_A(upd78c11_t *cpu)
{
	uint8_t tmp = D - A;
	ZHC_SUB( tmp, D, 0 );
	SKIP_NZ;
}

/* 60 6d: 0110 0000 0110 1101 */
void op_NEA_E_A(upd78c11_t *cpu)
{
	uint8_t tmp = E - A;
	ZHC_SUB( tmp, E, 0 );
	SKIP_NZ;
}

/* 60 6e: 0110 0000 0110 1110 */
void op_NEA_H_A(upd78c11_t *cpu)
{
	uint8_t tmp = H - A;
	ZHC_SUB( tmp, H, 0 );
	SKIP_NZ;
}

/* 60 6f: 0110 0000 0110 1111 */
void op_NEA_L_A(upd78c11_t *cpu)
{
	uint8_t tmp = L - A;
	ZHC_SUB( tmp, L, 0 );
	SKIP_NZ;
}

/* 60 70: 0110 0000 0111 0000 */
void op_SBB_V_A(upd78c11_t *cpu)
{
	uint8_t tmp = V - A - (PSW & CY);
	ZHC_SUB( tmp, V, (PSW & CY) );
	V = tmp;
}

/* 60 71: 0110 0000 0111 0001 */
void op_SBB_A_A(upd78c11_t *cpu)
{
	uint8_t tmp = A - A - (PSW & CY);
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 72: 0110 0000 0111 0010 */
void op_SBB_B_A(upd78c11_t *cpu)
{
	uint8_t tmp = B - A - (PSW & CY);
	ZHC_SUB( tmp, B, (PSW & CY) );
	B = tmp;
}

/* 60 73: 0110 0000 0111 0011 */
void op_SBB_C_A(upd78c11_t *cpu)
{
	uint8_t tmp = C - A - (PSW & CY);
	ZHC_SUB( tmp, C, (PSW & CY) );
	C = tmp;
}

/* 60 74: 0110 0000 0111 0100 */
void op_SBB_D_A(upd78c11_t *cpu)
{
	uint8_t tmp = D - A - (PSW & CY);
	ZHC_SUB( tmp, D, (PSW & CY) );
	D = tmp;
}

/* 60 75: 0110 0000 0111 0101 */
void op_SBB_E_A(upd78c11_t *cpu)
{
	uint8_t tmp = E - A - (PSW & CY);
	ZHC_SUB( tmp, E, (PSW & CY) );
	E = tmp;
}

/* 60 76: 0110 0000 0111 0110 */
void op_SBB_H_A(upd78c11_t *cpu)
{
	uint8_t tmp = H - A - (PSW & CY);
	ZHC_SUB( tmp, H, (PSW & CY) );
	H = tmp;
}

/* 60 77: 0110 0000 0111 0111 */
void op_SBB_L_A(upd78c11_t *cpu)
{
	uint8_t tmp = L - A - (PSW & CY);
	ZHC_SUB( tmp, L, (PSW & CY) );
	L = tmp;
}

/* 60 78: 0110 0000 0111 1000 */
void op_EQA_V_A(upd78c11_t *cpu)
{
	uint8_t tmp = V - A;
	ZHC_SUB( tmp, V, 0 );
	SKIP_Z;
}

/* 60 79: 0110 0000 0111 1001 */
void op_EQA_A_A(upd78c11_t *cpu)
{
	uint8_t tmp = A - A;
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 60 7a: 0110 0000 0111 1010 */
void op_EQA_B_A(upd78c11_t *cpu)
{
	uint8_t tmp = B - A;
	ZHC_SUB( tmp, B, 0 );
	SKIP_Z;
}

/* 60 7b: 0110 0000 0111 1011 */
void op_EQA_C_A(upd78c11_t *cpu)
{
	uint8_t tmp = C - A;
	ZHC_SUB( tmp, C, 0 );
	SKIP_Z;
}

/* 60 7c: 0110 0000 0111 1100 */
void op_EQA_D_A(upd78c11_t *cpu)
{
	uint8_t tmp = D - A;
	ZHC_SUB( tmp, D, 0 );
	SKIP_Z;
}

/* 60 7d: 0110 0000 0111 1101 */
void op_EQA_E_A(upd78c11_t *cpu)
{
	uint8_t tmp = E - A;
	ZHC_SUB( tmp, E, 0 );
	SKIP_Z;
}

/* 60 7e: 0110 0000 0111 1110 */
void op_EQA_H_A(upd78c11_t *cpu)
{
	uint8_t tmp = H - A;
	ZHC_SUB( tmp, H, 0 );
	SKIP_Z;
}

/* 60 7f: 0110 0000 0111 1111 */
void op_EQA_L_A(upd78c11_t *cpu)
{
	uint8_t tmp = L - A;
	ZHC_SUB( tmp, L, 0 );
	SKIP_Z;
}

/* 60 88: 0110 0000 1000 1000 */
void op_ANA_A_V(upd78c11_t *cpu)
{
	A &= V;
	SET_Z(A);
}

/* 60 89: 0110 0000 1000 1001 */
/* ANA_A_A already defined */

/* 60 8a: 0110 0000 1000 1010 */
void op_ANA_A_B(upd78c11_t *cpu)
{
	A &= B;
	SET_Z(A);
}

/* 60 8b: 0110 0000 1000 1011 */
void op_ANA_A_C(upd78c11_t *cpu)
{
	A &= C;
	SET_Z(A);
}

/* 60 8c: 0110 0000 1000 1100 */
void op_ANA_A_D(upd78c11_t *cpu)
{
	A &= D;
	SET_Z(A);
}

/* 60 8d: 0110 0000 1000 1101 */
void op_ANA_A_E(upd78c11_t *cpu)
{
	A &= E;
	SET_Z(A);
}

/* 60 8e: 0110 0000 1000 1110 */
void op_ANA_A_H(upd78c11_t *cpu)
{
	A &= H;
	SET_Z(A);
}

/* 60 8f: 0110 0000 1000 1111 */
void op_ANA_A_L(upd78c11_t *cpu)
{
	A &= L;
	SET_Z(A);
}

/* 60 90: 0110 0000 1001 0000 */
void op_XRA_A_V(upd78c11_t *cpu)
{
	A ^= V;
	SET_Z(A);
}

/* 60 91: 0110 0000 1001 0001 */
/* XRA_A_A already defined */

/* 60 92: 0110 0000 1001 0010 */
void op_XRA_A_B(upd78c11_t *cpu)
{
	A ^= B;
	SET_Z(A);
}

/* 60 93: 0110 0000 1001 0011 */
void op_XRA_A_C(upd78c11_t *cpu)
{
	A ^= C;
	SET_Z(A);
}

/* 60 94: 0110 0000 1001 0100 */
void op_XRA_A_D(upd78c11_t *cpu)
{
	A ^= D;
	SET_Z(A);
}

/* 60 95: 0110 0000 1001 0101 */
void op_XRA_A_E(upd78c11_t *cpu)
{
	A ^= E;
	SET_Z(A);
}

/* 60 96: 0110 0000 1001 0110 */
void op_XRA_A_H(upd78c11_t *cpu)
{
	A ^= H;
	SET_Z(A);
}

/* 60 97: 0110 0000 1001 0111 */
void op_XRA_A_L(upd78c11_t *cpu)
{
	A ^= L;
	SET_Z(A);
}

/* 60 98: 0110 0000 1001 1000 */
void op_ORA_A_V(upd78c11_t *cpu)
{
	A |= V;
	SET_Z(A);
}

/* 60 99: 0110 0000 1001 1001 */
/* ORA_A_A already defined */

/* 60 9a: 0110 0000 1001 1010 */
void op_ORA_A_B(upd78c11_t *cpu)
{
	A |= B;
	SET_Z(A);
}

/* 60 9b: 0110 0000 1001 1011 */
void op_ORA_A_C(upd78c11_t *cpu)
{
	A |= C;
	SET_Z(A);
}

/* 60 9c: 0110 0000 1001 1100 */
void op_ORA_A_D(upd78c11_t *cpu)
{
	A |= D;
	SET_Z(A);
}

/* 60 9d: 0110 0000 1001 1101 */
void op_ORA_A_E(upd78c11_t *cpu)
{
	A |= E;
	SET_Z(A);
}

/* 60 9e: 0110 0000 1001 1110 */
void op_ORA_A_H(upd78c11_t *cpu)
{
	A |= H;
	SET_Z(A);
}

/* 60 9f: 0110 0000 1001 1111 */
void op_ORA_A_L(upd78c11_t *cpu)
{
	A |= L;
	SET_Z(A);
}

/* 60 a0: 0110 0000 1010 0000 */
void op_ADDNC_A_V(upd78c11_t *cpu)
{
	uint8_t tmp = A + V;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 a1: 0110 0000 1010 0001 */
/* ADDNC_A_A already defined */

/* 60 a2: 0110 0000 1010 0010 */
void op_ADDNC_A_B(upd78c11_t *cpu)
{
	uint8_t tmp = A + B;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 a3: 0110 0000 1010 0011 */
void op_ADDNC_A_C(upd78c11_t *cpu)
{
	uint8_t tmp = A + C;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 a4: 0110 0000 1010 0100 */
void op_ADDNC_A_D(upd78c11_t *cpu)
{
	uint8_t tmp = A + D;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 a5: 0110 0000 1010 0101 */
void op_ADDNC_A_E(upd78c11_t *cpu)
{
	uint8_t tmp = A + E;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 a6: 0110 0000 1010 0110 */
void op_ADDNC_A_H(upd78c11_t *cpu)
{
	uint8_t tmp = A + H;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 a7: 0110 0000 1010 0111 */
void op_ADDNC_A_L(upd78c11_t *cpu)
{
	uint8_t tmp = A + L;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 a8: 0110 0000 1010 1000 */
void op_GTA_A_V(upd78c11_t *cpu)
{
	uint16_t tmp = A - V - 1;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 60 a9: 0110 0000 1010 1001 */
/* GTA_A_A already defined */

/* 60 aa: 0110 0000 1010 1010 */
void op_GTA_A_B(upd78c11_t *cpu)
{
	uint16_t tmp = A - B - 1;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 60 ab: 0110 0000 1010 1011 */
void op_GTA_A_C(upd78c11_t *cpu)
{
	uint16_t tmp = A - C - 1;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 60 ac: 0110 0000 1010 1100 */
void op_GTA_A_D(upd78c11_t *cpu)
{
	uint16_t tmp = A - D - 1;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 60 ad: 0110 0000 1010 1101 */
void op_GTA_A_E(upd78c11_t *cpu)
{
	uint16_t tmp = A - E - 1;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 60 ae: 0110 0000 1010 1110 */
void op_GTA_A_H(upd78c11_t *cpu)
{
	uint16_t tmp = A - H - 1;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 60 af: 0110 0000 1010 1111 */
void op_GTA_A_L(upd78c11_t *cpu)
{
	uint16_t tmp = A - L - 1;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 60 b0: 0110 0000 1011 0000 */
void op_SUBNB_A_V(upd78c11_t *cpu)
{
	uint8_t tmp = A - V;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 b1: 0110 0000 1011 0001 */
/* SUBNB_A_A already defined */

/* 60 b2: 0110 0000 1011 0010 */
void op_SUBNB_A_B(upd78c11_t *cpu)
{
	uint8_t tmp = A - B;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 b3: 0110 0000 1011 0011 */
void op_SUBNB_A_C(upd78c11_t *cpu)
{
	uint8_t tmp = A - C;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 b4: 0110 0000 1011 0100 */
void op_SUBNB_A_D(upd78c11_t *cpu)
{
	uint8_t tmp = A - D;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 b5: 0110 0000 1011 0101 */
void op_SUBNB_A_E(upd78c11_t *cpu)
{
	uint8_t tmp = A - E;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 b6: 0110 0000 1011 0110 */
void op_SUBNB_A_H(upd78c11_t *cpu)
{
	uint8_t tmp = A - H;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 b7: 0110 0000 1011 0111 */
void op_SUBNB_A_L(upd78c11_t *cpu)
{
	uint8_t tmp = A - L;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 60 b8: 0110 0000 1011 1000 */
void op_LTA_A_V(upd78c11_t *cpu)
{
	uint8_t tmp = A - V;
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 60 b9: 0110 0000 1011 1001 */
/* LTA_A_A already defined */

/* 60 ba: 0110 0000 1011 1010 */
void op_LTA_A_B(upd78c11_t *cpu)
{
	uint8_t tmp = A - B;
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 60 bb: 0110 0000 1011 1011 */
void op_LTA_A_C(upd78c11_t *cpu)
{
	uint8_t tmp = A - C;
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 60 bc: 0110 0000 1011 1100 */
void op_LTA_A_D(upd78c11_t *cpu)
{
	uint8_t tmp = A - D;
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 60 bd: 0110 0000 1011 1101 */
void op_LTA_A_E(upd78c11_t *cpu)
{
	uint8_t tmp = A - E;
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 60 be: 0110 0000 1011 1110 */
void op_LTA_A_H(upd78c11_t *cpu)
{
	uint8_t tmp = A - H;
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 60 bf: 0110 0000 1011 1111 */
void op_LTA_A_L(upd78c11_t *cpu)
{
	uint8_t tmp = A - L;
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 60 c0: 0110 0000 1100 0000 */
void op_ADD_A_V(upd78c11_t *cpu)
{
	uint8_t tmp = A + V;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 60 c1: 0110 0000 1100 0001 */
/* ADD_A_A already defined */

/* 60 c2: 0110 0000 1100 0010 */
void op_ADD_A_B(upd78c11_t *cpu)
{
	uint8_t tmp = A + B;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 60 c3: 0110 0000 1100 0011 */
void op_ADD_A_C(upd78c11_t *cpu)
{
	uint8_t tmp = A + C;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 60 c4: 0110 0000 1100 0100 */
void op_ADD_A_D(upd78c11_t *cpu)
{
	uint8_t tmp = A + D;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 60 c5: 0110 0000 1100 0101 */
void op_ADD_A_E(upd78c11_t *cpu)
{
	uint8_t tmp = A + E;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 60 c6: 0110 0000 1100 0110 */
void op_ADD_A_H(upd78c11_t *cpu)
{
	uint8_t tmp = A + H;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 60 c7: 0110 0000 1100 0111 */
void op_ADD_A_L(upd78c11_t *cpu)
{
	uint8_t tmp = A + L;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 60 c8: 0110 0000 1100 1000 */
void op_ONA_A_V(upd78c11_t *cpu)
{
	if (A & V)
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 60 c9: 0110 0000 1100 1001 */
void op_ONA_A_A(upd78c11_t *cpu)
{
	if (A & A)
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 60 ca: 0110 0000 1100 1010 */
void op_ONA_A_B(upd78c11_t *cpu)
{
	if (A & B)
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 60 cb: 0110 0000 1100 1011 */
void op_ONA_A_C(upd78c11_t *cpu)
{
	if (A & C)
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 60 cc: 0110 0000 1100 1100 */
void op_ONA_A_D(upd78c11_t *cpu)
{
	if (A & D)
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 60 cd: 0110 0000 1100 1101 */
void op_ONA_A_E(upd78c11_t *cpu)
{
	if (A & E)
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 60 ce: 0110 0000 1100 1110 */
void op_ONA_A_H(upd78c11_t *cpu)
{
	if (A & H)
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 60 cf: 0110 0000 1100 1111 */
void op_ONA_A_L(upd78c11_t *cpu)
{
	if (A & L)
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 60 d0: 0110 0000 1101 0000 */
void op_ADC_A_V(upd78c11_t *cpu)
{
	uint8_t tmp = A + V + (PSW & CY);
	ZHC_ADD( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 d1: 0110 0000 1101 0001 */
/* ADC_A_A already defined */

/* 60 d2: 0110 0000 1101 0010 */
void op_ADC_A_B(upd78c11_t *cpu)
{
	uint8_t tmp = A + B + (PSW & CY);
	ZHC_ADD( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 d3: 0110 0000 1101 0011 */
void op_ADC_A_C(upd78c11_t *cpu)
{
	uint8_t tmp = A + C + (PSW & CY);
	ZHC_ADD( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 d4: 0110 0000 1101 0100 */
void op_ADC_A_D(upd78c11_t *cpu)
{
	uint8_t tmp = A + D + (PSW & CY);
	ZHC_ADD( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 d5: 0110 0000 1101 0101 */
void op_ADC_A_E(upd78c11_t *cpu)
{
	uint8_t tmp = A + E + (PSW & CY);
	ZHC_ADD( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 d6: 0110 0000 1101 0110 */
void op_ADC_A_H(upd78c11_t *cpu)
{
	uint8_t tmp = A + H + (PSW & CY);
	ZHC_ADD( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 d7: 0110 0000 1101 0111 */
void op_ADC_A_L(upd78c11_t *cpu)
{
	uint8_t tmp = A + L + (PSW & CY);
	ZHC_ADD( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 d8: 0110 0000 1101 1000 */
void op_OFFA_A_V(upd78c11_t *cpu)
{
	if ( A & V )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 60 d9: 0110 0000 1101 1001 */
void op_OFFA_A_A(upd78c11_t *cpu)
{
	if ( A & A )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 60 da: 0110 0000 1101 1010 */
void op_OFFA_A_B(upd78c11_t *cpu)
{
	if ( A & B )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 60 db: 0110 0000 1101 1011 */
void op_OFFA_A_C(upd78c11_t *cpu)
{
	if ( A & C )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 60 dc: 0110 0000 1101 1100 */
void op_OFFA_A_D(upd78c11_t *cpu)
{
	if ( A & D )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 60 dd: 0110 0000 1101 1101 */
void op_OFFA_A_E(upd78c11_t *cpu)
{
	if ( A & E )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 60 de: 0110 0000 1101 1110 */
void op_OFFA_A_H(upd78c11_t *cpu)
{
	if ( A & H )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 60 df: 0110 0000 1101 1111 */
void op_OFFA_A_L(upd78c11_t *cpu)
{
	if ( A & L )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 60 e0: 0110 0000 1110 0000 */
void op_SUB_A_V(upd78c11_t *cpu)
{
	uint8_t tmp = A - V;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
}

/* 60 e1: 0110 0000 1110 0001 */
/* SUB_A_A already defined */

/* 60 e2: 0110 0000 1110 0010 */
void op_SUB_A_B(upd78c11_t *cpu)
{
	uint8_t tmp = A - B;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
}

/* 60 e3: 0110 0000 1110 0011 */
void op_SUB_A_C(upd78c11_t *cpu)
{
	uint8_t tmp = A - C;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
}

/* 60 e4: 0110 0000 1110 0100 */
void op_SUB_A_D(upd78c11_t *cpu)
{
	uint8_t tmp = A - D;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
}

/* 60 e5: 0110 0000 1110 0101 */
void op_SUB_A_E(upd78c11_t *cpu)
{
	uint8_t tmp = A - E;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
}

/* 60 e6: 0110 0000 1110 0110 */
void op_SUB_A_H(upd78c11_t *cpu)
{
	uint8_t tmp = A - H;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
}

/* 60 e7: 0110 0000 1110 0111 */
void op_SUB_A_L(upd78c11_t *cpu)
{
	uint8_t tmp = A - L;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
}

/* 60 e8: 0110 0000 1110 1000 */
void op_NEA_A_V(upd78c11_t *cpu)
{
	uint8_t tmp = A - V;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 60 e9: 0110 0000 1110 1001 */
/* NEA_A_A already defined */

/* 60 ea: 0110 0000 1110 1010 */
void op_NEA_A_B(upd78c11_t *cpu)
{
	uint8_t tmp = A - B;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 60 eb: 0110 0000 1110 1011 */
void op_NEA_A_C(upd78c11_t *cpu)
{
	uint8_t tmp = A - C;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 60 ec: 0110 0000 1110 1100 */
void op_NEA_A_D(upd78c11_t *cpu)
{
	uint8_t tmp = A - D;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 60 ed: 0110 0000 1110 1101 */
void op_NEA_A_E(upd78c11_t *cpu)
{
	uint8_t tmp = A - E;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 60 ee: 0110 0000 1110 1110 */
void op_NEA_A_H(upd78c11_t *cpu)
{
	uint8_t tmp = A - H;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 60 ef: 0110 0000 1110 1111 */
void op_NEA_A_L(upd78c11_t *cpu)
{
	uint8_t tmp = A - L;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 60 f0: 0110 0000 1111 0000 */
void op_SBB_A_V(upd78c11_t *cpu)
{
	uint8_t tmp = A - V - (PSW & CY);
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 f1: 0110 0000 1111 0001 */
/* SBB_A_A already defined */

/* 60 f2: 0110 0000 1111 0010 */
void op_SBB_A_B(upd78c11_t *cpu)
{
	uint8_t tmp = A - B - (PSW & CY);
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 f3: 0110 0000 1111 0011 */
void op_SBB_A_C(upd78c11_t *cpu)
{
	uint8_t tmp = A - C - (PSW & CY);
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 f4: 0110 0000 1111 0100 */
void op_SBB_A_D(upd78c11_t *cpu)
{
	uint8_t tmp = A - D - (PSW & CY);
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 f5: 0110 0000 1111 0101 */
void op_SBB_A_E(upd78c11_t *cpu)
{
	uint8_t tmp = A - E - (PSW & CY);
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 f6: 0110 0000 1111 0110 */
void op_SBB_A_H(upd78c11_t *cpu)
{
	uint8_t tmp = A - H - (PSW & CY);
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 f7: 0110 0000 1111 0111 */
void op_SBB_A_L(upd78c11_t *cpu)
{
	uint8_t tmp = A - L - (PSW & CY);
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 60 f8: 0110 0000 1111 1000 */
void op_EQA_A_V(upd78c11_t *cpu)
{
	uint8_t tmp = A - V;
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 60 f9: 0110 0000 1111 1001 */
/* EQA_A_A already defined */

/* 60 fa: 0110 0000 1111 1010 */
void op_EQA_A_B(upd78c11_t *cpu)
{
	uint8_t tmp = A - B;
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 60 fb: 0110 0000 1111 1011 */
void op_EQA_A_C(upd78c11_t *cpu)
{
	uint8_t tmp = A - C;
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 60 fc: 0110 0000 1111 1100 */
void op_EQA_A_D(upd78c11_t *cpu)
{
	uint8_t tmp = A - D;
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 60 fd: 0110 0000 1111 1101 */
void op_EQA_A_E(upd78c11_t *cpu)
{
	uint8_t tmp = A - E;
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 60 fe: 0110 0000 1111 1110 */
void op_EQA_A_H(upd78c11_t *cpu)
{
	uint8_t tmp = A - H;
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 60 ff: 0110 0000 1111 1111 */
void op_EQA_A_L(upd78c11_t *cpu)
{
	uint8_t tmp = A - L;
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* prefix 64 */
/* 64 00: 0110 0100 0000 0000 xxxx xxxx */
void op_MVI_PA_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	WP( UPD7810_PORTA, imm );
}

/* 64 01: 0110 0100 0000 0001 xxxx xxxx */
void op_MVI_PB_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	WP( UPD7810_PORTB, imm );
}

/* 64 02: 0110 0100 0000 0010 xxxx xxxx */
void op_MVI_PC_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	WP( UPD7810_PORTC, imm );
}

/* 64 03: 0110 0100 0000 0011 xxxx xxxx */
void op_MVI_PD_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	WP( UPD7810_PORTD, imm );
}

/* 64 05: 0110 0100 0000 0101 xxxx xxxx */
void op_MVI_PF_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	WP( UPD7810_PORTF, imm );
}

/* 64 06: 0110 0100 0000 0110 xxxx xxxx */
void op_MVI_MKH_xx(upd78c11_t *cpu)
{
	RDOPARG( MKH );
}

/* 64 07: 0110 0100 0000 0111 xxxx xxxx */
void op_MVI_MKL_xx(upd78c11_t *cpu)
{
	RDOPARG( MKL );
}

/* 64 08: 0110 0100 0000 1000 xxxx xxxx */
void op_ANI_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA), imm;
	RDOPARG( imm );
	pa &= imm;
	WP( UPD7810_PORTA, pa );
	SET_Z(pa);
}

/* 64 09: 0110 0100 0000 1001 xxxx xxxx */
void op_ANI_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB), imm;
	RDOPARG( imm );
	pb &= imm;
	WP( UPD7810_PORTB, pb );
	SET_Z(pb);
}

/* 64 0a: 0110 0100 0000 1010 xxxx xxxx */
void op_ANI_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC), imm;
	RDOPARG( imm );
	pc &= imm;
	WP( UPD7810_PORTC, pc );
	SET_Z(pc);
}

/* 64 0b: 0110 0100 0000 1011 xxxx xxxx */
void op_ANI_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), imm;
	RDOPARG( imm );
	pd &= imm;
	WP( UPD7810_PORTD, pd );
	SET_Z(pd);
}

/* 64 0d: 0110 0100 0000 1101 xxxx xxxx */
void op_ANI_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), imm;
	RDOPARG( imm );
	pf &= imm;
	WP( UPD7810_PORTF, pf );
	SET_Z(pf);
}

/* 64 0e: 0110 0100 0000 1110 xxxx xxxx */
void op_ANI_MKH_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	MKH &= imm;
	SET_Z(MKH);
}

/* 64 0f: 0110 0100 0000 1111 xxxx xxxx */
void op_ANI_MKL_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	MKL &= imm;
	SET_Z(MKL);
}

/* 64 10: 0110 0100 0001 0000 xxxx xxxx */
void op_XRI_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA ), imm;
	RDOPARG( imm );
	pa ^= imm;
	WP( UPD7810_PORTA, pa );
	SET_Z(pa);
}

/* 64 11: 0110 0100 0001 0001 xxxx xxxx */
void op_XRI_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB ), imm;
	RDOPARG( imm );
	pb ^= imm;
	WP( UPD7810_PORTB, pb );
	SET_Z(pb);
}

/* 64 12: 0110 0100 0001 0010 xxxx xxxx */
void op_XRI_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC ), imm;
	RDOPARG( imm );
	pc ^= imm;
	WP( UPD7810_PORTC, pc );
	SET_Z(pc);
}

/* 64 13: 0110 0100 0001 0011 xxxx xxxx */
void op_XRI_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), imm;
	RDOPARG( imm );
	pd ^= imm;
	WP( UPD7810_PORTD, pd );
	SET_Z(pd);
}

/* 64 15: 0110 0100 0001 0101 xxxx xxxx */
void op_XRI_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), imm;
	RDOPARG( imm );
	pf ^= imm;
	WP( UPD7810_PORTF, pf );
	SET_Z(pf);
}

/* 64 16: 0110 0100 0001 0110 xxxx xxxx */
void op_XRI_MKH_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	MKH ^= imm;
	SET_Z(MKH);
}

/* 64 17: 0110 0100 0001 0111 xxxx xxxx */
void op_XRI_MKL_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	MKL ^= imm;
	SET_Z(MKL);
}

/* 64 18: 0110 0100 0001 1000 xxxx xxxx */
void op_ORI_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA ), imm;
	RDOPARG( imm );
	pa |= imm;
	WP( UPD7810_PORTA, pa );
	SET_Z(pa);
}

/* 64 19: 0110 0100 0001 1001 xxxx xxxx */
void op_ORI_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB ), imm;
	RDOPARG( imm );
	pb |= imm;
	WP( UPD7810_PORTB, pb );
	SET_Z(pb);
}

/* 64 1a: 0110 0100 0001 1010 xxxx xxxx */
void op_ORI_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC ), imm;
	RDOPARG( imm );
	pc |= imm;
	WP( UPD7810_PORTC, pc );
	SET_Z(pc);
}

/* 64 1b: 0110 0100 0001 1011 xxxx xxxx */
void op_ORI_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), imm;
	RDOPARG( imm );
	pd |= imm;
	WP( UPD7810_PORTD, pd );
	SET_Z(pd);
}

/* 64 1d: 0110 0100 0001 1101 xxxx xxxx */
void op_ORI_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), imm;
	RDOPARG( imm );
	pf |= imm;
	WP( UPD7810_PORTF, pf );
	SET_Z(pf);
}

/* 64 1e: 0110 0100 0001 1110 xxxx xxxx */
void op_ORI_MKH_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	MKH |= imm;
	SET_Z(MKH);
}

/* 64 1f: 0110 0100 0001 1111 xxxx xxxx */
void op_ORI_MKL_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	MKL |= imm;
	SET_Z(MKL);
}

/* 64 20: 0110 0100 0010 0000 xxxx xxxx */
void op_ADINC_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA );
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = pa + imm;

	ZHC_ADD( tmp, pa, 0 );
	WP( UPD7810_PORTA , tmp );
	SKIP_NC;
}

/* 64 21: 0110 0100 0010 0001 xxxx xxxx */
void op_ADINC_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB );
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = pb + imm;

	ZHC_ADD( tmp, pb, 0 );
	WP( UPD7810_PORTB, tmp );
	SKIP_NC;
}

/* 64 22: 0110 0100 0010 0010 xxxx xxxx */
void op_ADINC_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC );
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = pc + imm;

	ZHC_ADD( tmp, pc, 0 );
	WP( UPD7810_PORTC, tmp );
	SKIP_NC;
}

/* 64 23: 0110 0100 0010 0011 xxxx xxxx */
void op_ADINC_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD );
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = pd + imm;

	ZHC_ADD( tmp, pd, 0 );
	WP( UPD7810_PORTD, tmp );
	SKIP_NC;
}

/* 64 25: 0110 0100 0010 0101 xxxx xxxx */
void op_ADINC_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF );
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = pf + imm;

	ZHC_ADD( tmp, pf, 0 );
	WP( UPD7810_PORTF, tmp );
	SKIP_NC;
}

/* 64 26: 0110 0100 0010 0110 xxxx xxxx */
void op_ADINC_MKH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKH + imm;

	ZHC_ADD( tmp, MKH, 0 );
	MKH = tmp;
	SKIP_NC;
}

/* 64 27: 0110 0100 0010 0111 xxxx xxxx */
void op_ADINC_MKL_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKL + imm;

	ZHC_ADD( tmp, MKL, 0 );
	MKL = tmp;
	SKIP_NC;
}

/* 64 28: 0110 0100 0010 1000 xxxx xxxx */
void op_GTI_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA ), imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = pa - imm - 1;
	ZHC_SUB( tmp, pa, 0 );

	SKIP_NC;
}

/* 64 29: 0110 0100 0010 1001 xxxx xxxx */
void op_GTI_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB ), imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = pb - imm - 1;
	ZHC_SUB( tmp, pb, 0 );

	SKIP_NC;
}

/* 64 2a: 0110 0100 0010 1010 xxxx xxxx */
void op_GTI_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC ), imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = pc - imm - 1;
	ZHC_SUB( tmp, pc, 0 );

	SKIP_NC;
}

/* 64 2b: 0110 0100 0010 1011 xxxx xxxx */
void op_GTI_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = pd - imm - 1;
	ZHC_SUB( tmp, pd, 0 );

	SKIP_NC;
}

/* 64 2d: 0110 0100 0010 1101 xxxx xxxx */
void op_GTI_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = pf - imm - 1;
	ZHC_SUB( tmp, pf, 0 );

	SKIP_NC;
}

/* 64 2e: 0110 0100 0010 1110 xxxx xxxx */
void op_GTI_MKH_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = MKH - imm - 1;
	ZHC_SUB( tmp, MKH, 0 );

	SKIP_NC;
}

/* 64 2f: 0110 0100 0010 1111 xxxx xxxx */
void op_GTI_MKL_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = MKL - imm - 1;
	ZHC_SUB( tmp, MKL, 0 );

	SKIP_NC;
}

/* 64 30: 0110 0100 0011 0000 xxxx xxxx */
void op_SUINB_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA ), tmp, imm;

	RDOPARG( imm );
	tmp = pa - imm;
	ZHC_SUB( tmp, pa, 0 );
	pa = tmp;
	WP( UPD7810_PORTA, pa );
	SKIP_NC;
}

/* 64 31: 0110 0100 0011 0001 xxxx xxxx */
void op_SUINB_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB ), tmp, imm;

	RDOPARG( imm );
	tmp = pb - imm;
	ZHC_SUB( tmp, pb, 0 );
	pb = tmp;
	WP( UPD7810_PORTB, pb );
	SKIP_NC;
}

/* 64 32: 0110 0100 0011 0010 xxxx xxxx */
void op_SUINB_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC ), tmp, imm;

	RDOPARG( imm );
	tmp = pc - imm;
	ZHC_SUB( tmp, pc, 0 );
	pc = tmp;
	WP( UPD7810_PORTC, pc );
	SKIP_NC;
}

/* 64 33: 0110 0100 0011 0011 xxxx xxxx */
void op_SUINB_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), tmp, imm;

	RDOPARG( imm );
	tmp = pd - imm;
	ZHC_SUB( tmp, pd, 0 );
	pd = tmp;
	WP( UPD7810_PORTD, pd );
	SKIP_NC;
}

/* 64 35: 0110 0100 0011 0101 xxxx xxxx */
void op_SUINB_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), tmp, imm;

	RDOPARG( imm );
	tmp = pf - imm;
	ZHC_SUB( tmp, pf, 0 );
	pf = tmp;
	WP( UPD7810_PORTF, pf );
	SKIP_NC;
}

/* 64 36: 0110 0100 0011 0110 xxxx xxxx */
void op_SUINB_MKH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKH - imm;
	ZHC_SUB( tmp, MKH, 0 );
	MKH = tmp;
	SKIP_NC;
}

/* 64 37: 0110 0100 0011 0111 xxxx xxxx */
void op_SUINB_MKL_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKL - imm;
	ZHC_SUB( tmp, MKL, 0 );
	MKL = tmp;
	SKIP_NC;
}

/* 64 38: 0110 0100 0011 1000 xxxx xxxx */
void op_LTI_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA ), tmp, imm;
	RDOPARG( imm );
	tmp = pa - imm;
	ZHC_SUB( tmp, pa, 0 );
	SKIP_CY;
}

/* 64 39: 0110 0100 0011 1001 xxxx xxxx */
void op_LTI_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB ), tmp, imm;
	RDOPARG( imm );
	tmp = pb - imm;
	ZHC_SUB( tmp, pb, 0 );
	SKIP_CY;
}

/* 64 3a: 0110 0100 0011 1010 xxxx xxxx */
void op_LTI_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC ), tmp, imm;
	RDOPARG( imm );
	tmp = pc - imm;
	ZHC_SUB( tmp, pc, 0 );
	SKIP_CY;
}

/* 64 3b: 0110 0100 0011 1011 xxxx xxxx */
void op_LTI_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), tmp, imm;
	RDOPARG( imm );
	tmp = pd - imm;
	ZHC_SUB( tmp, pd, 0 );
	SKIP_CY;
}

/* 64 3d: 0110 0100 0011 1101 xxxx xxxx */
void op_LTI_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), tmp, imm;
	RDOPARG( imm );
	tmp = pf - imm;
	ZHC_SUB( tmp, pf, 0 );
	SKIP_CY;
}

/* 64 3e: 0110 0100 0011 1110 xxxx xxxx */
void op_LTI_MKH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKH - imm;
	ZHC_SUB( tmp, MKH, 0 );
	SKIP_CY;
}

/* 64 3f: 0110 0100 0011 1111 xxxx xxxx */
void op_LTI_MKL_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKL - imm;
	ZHC_SUB( tmp, MKL, 0 );
	SKIP_CY;
}

/* 64 40: 0110 0100 0100 0000 xxxx xxxx */
void op_ADI_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA ), tmp, imm;

	RDOPARG( imm );
	tmp = pa + imm;
	ZHC_ADD( tmp, pa, 0 );
	pa = tmp;
	WP( UPD7810_PORTA, pa );
}

/* 64 41: 0110 0100 0100 0001 xxxx xxxx */
void op_ADI_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB ), tmp, imm;

	RDOPARG( imm );
	tmp = pb + imm;
	ZHC_ADD( tmp, pb, 0 );
	pb = tmp;
	WP( UPD7810_PORTB, pb );
}

/* 64 42: 0110 0100 0100 0010 xxxx xxxx */
void op_ADI_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC ), tmp, imm;

	RDOPARG( imm );
	tmp = pc + imm;
	ZHC_ADD( tmp, pc, 0 );
	pc = tmp;
	WP( UPD7810_PORTC, pc );
}

/* 64 43: 0110 0100 0100 0011 xxxx xxxx */
void op_ADI_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), tmp, imm;

	RDOPARG( imm );
	tmp = pd + imm;
	ZHC_ADD( tmp, pd, 0 );
	pd = tmp;
	WP( UPD7810_PORTD, pd );
}

/* 64 45: 0110 0100 0100 0101 xxxx xxxx */
void op_ADI_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), tmp, imm;

	RDOPARG( imm );
	tmp = pf + imm;
	ZHC_ADD( tmp, pf, 0 );
	pf = tmp;
	WP( UPD7810_PORTF, pf );
}

/* 64 46: 0110 0100 0100 0110 xxxx xxxx */
void op_ADI_MKH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKH + imm;
	ZHC_ADD( tmp, MKH, 0 );
	MKH = tmp;
}

/* 64 47: 0110 0100 0100 0111 xxxx xxxx */
void op_ADI_MKL_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKL + imm;
	ZHC_ADD( tmp, MKL, 0 );
	MKL = tmp;
}

/* 64 48: 0110 0100 0100 1000 xxxx xxxx */
void op_ONI_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA ), imm;

	RDOPARG( imm );
	SET_Z( pa & imm );
	SKIP_NZ;
}

/* 64 49: 0110 0100 0100 1001 xxxx xxxx */
void op_ONI_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB ), imm;

	RDOPARG( imm );
	SET_Z( pb & imm );
	SKIP_NZ;
}

/* 64 4a: 0110 0100 0100 1010 xxxx xxxx */
void op_ONI_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC ), imm;

	RDOPARG( imm );
	SET_Z( pc & imm );
	SKIP_NZ;
}

/* 64 4b: 0110 0100 0100 1011 xxxx xxxx */
void op_ONI_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), imm;

	RDOPARG( imm );
	SET_Z( pd & imm );
	SKIP_NZ;
}

/* 64 4d: 0110 0100 0100 1101 xxxx xxxx */
void op_ONI_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), imm;

	RDOPARG( imm );
	SET_Z( pf & imm );
	SKIP_NZ;
}

/* 64 4e: 0110 0100 0100 1110 xxxx xxxx */
void op_ONI_MKH_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( MKH & imm );
	SKIP_NZ;
}

/* 64 4f: 0110 0100 0100 1111 xxxx xxxx */
void op_ONI_MKL_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( MKL & imm );
	SKIP_NZ;
}

/* 64 50: 0110 0100 0101 0000 xxxx xxxx */
void op_ACI_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA ), tmp, imm;

	RDOPARG( imm );
	tmp = pa + imm + (PSW & CY);
	ZHC_ADD( tmp, pa, (PSW & CY) );
	pa = tmp;
	WP( UPD7810_PORTA, pa );
}

/* 64 51: 0110 0100 0101 0001 xxxx xxxx */
void op_ACI_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB ), tmp, imm;

	RDOPARG( imm );
	tmp = pb + imm + (PSW & CY);
	ZHC_ADD( tmp, pb, (PSW & CY) );
	pb = tmp;
	WP( UPD7810_PORTB, pb );
}

/* 64 52: 0110 0100 0101 0010 xxxx xxxx */
void op_ACI_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC ), tmp, imm;

	RDOPARG( imm );
	tmp = pc + imm + (PSW & CY);
	ZHC_ADD( tmp, pc, (PSW & CY) );
	pc = tmp;
	WP( UPD7810_PORTC, pc );
}

/* 64 53: 0110 0100 0101 0011 xxxx xxxx */
void op_ACI_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), tmp, imm;

	RDOPARG( imm );
	tmp = pd + imm + (PSW & CY);
	ZHC_ADD( tmp, pd, (PSW & CY) );
	pd = tmp;
	WP( UPD7810_PORTD, pd );
}

/* 64 55: 0110 0100 0101 0101 xxxx xxxx */
void op_ACI_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), tmp, imm;

	RDOPARG( imm );
	tmp = pf + imm + (PSW & CY);
	ZHC_ADD( tmp, pf, (PSW & CY) );
	pf = tmp;
	WP( UPD7810_PORTF, pf );
}

/* 64 56: 0110 0100 0101 0110 xxxx xxxx */
void op_ACI_MKH_xx(upd78c11_t *cpu)
{
	uint8_t imm, tmp;

	RDOPARG( imm );
	tmp = MKH + imm + (PSW & CY);
	ZHC_ADD( tmp, MKH, (PSW & CY) );
	MKH = tmp;
}

/* 64 57: 0110 0100 0101 0111 xxxx xxxx */
void op_ACI_MKL_xx(upd78c11_t *cpu)
{
	uint8_t imm, tmp;

	RDOPARG( imm );
	tmp = MKL + imm + (PSW & CY);
	ZHC_ADD( tmp, MKL, (PSW & CY) );
	MKL = tmp;
}

/* 64 58: 0110 0100 0101 1000 xxxx xxxx */
void op_OFFI_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA ), imm;

	RDOPARG( imm );
	SET_Z( pa & imm );
	SKIP_Z;
}

/* 64 59: 0110 0100 0101 1001 xxxx xxxx */
void op_OFFI_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB ), imm;

	RDOPARG( imm );
	SET_Z( pb & imm );
	SKIP_Z;
}

/* 64 5a: 0110 0100 0101 1010 xxxx xxxx */
void op_OFFI_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC ), imm;

	RDOPARG( imm );
	SET_Z( pc & imm );
	SKIP_Z;
}

/* 64 5b: 0110 0100 0101 1011 xxxx xxxx */
void op_OFFI_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), imm;

	RDOPARG( imm );
	SET_Z( pd & imm );
	SKIP_Z;
}

/* 64 5d: 0110 0100 0101 1101 xxxx xxxx */
void op_OFFI_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), imm;

	RDOPARG( imm );
	SET_Z( pf & imm );
	SKIP_Z;
}

/* 64 5e: 0110 0100 0101 1110 xxxx xxxx */
void op_OFFI_MKH_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( MKH & imm );
	SKIP_Z;
}

/* 64 5f: 0110 0100 0101 1111 xxxx xxxx */
void op_OFFI_MKL_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( MKL & imm );
	SKIP_Z;
}

/* 64 60: 0110 0100 0110 0000 xxxx xxxx */
void op_SUI_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA ), tmp, imm;

	RDOPARG( imm );
	tmp = pa - imm;
	ZHC_SUB( tmp, pa, 0 );
	pa = tmp;
	WP( UPD7810_PORTA, pa );
}

/* 64 61: 0110 0100 0110 0001 xxxx xxxx */
void op_SUI_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB ), tmp, imm;

	RDOPARG( imm );
	tmp = pb - imm;
	ZHC_SUB( tmp, pb, 0 );
	pb = tmp;
	WP( UPD7810_PORTB, pb );
}

/* 64 62: 0110 0100 0110 0010 xxxx xxxx */
void op_SUI_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC ), tmp, imm;

	RDOPARG( imm );
	tmp = pc - imm;
	ZHC_SUB( tmp, pc, 0 );
	pc = tmp;
	WP( UPD7810_PORTC, pc );
}

/* 64 63: 0110 0100 0110 0011 xxxx xxxx */
void op_SUI_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), tmp, imm;

	RDOPARG( imm );
	tmp = pd - imm;
	ZHC_SUB( tmp, pd, 0 );
	pd = tmp;
	WP( UPD7810_PORTD, pd );
}

/* 64 65: 0110 0100 0110 0101 xxxx xxxx */
void op_SUI_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), tmp, imm;

	RDOPARG( imm );
	tmp = pf - imm;
	ZHC_SUB( tmp, pf, 0 );
	pf = tmp;
	WP( UPD7810_PORTF, pf );
}

/* 64 66: 0110 0100 0110 0110 xxxx xxxx */
void op_SUI_MKH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKH - imm;
	ZHC_SUB( tmp, MKH, 0 );
	MKH = tmp;
}

/* 64 67: 0110 0100 0110 0111 xxxx xxxx */
void op_SUI_MKL_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKL - imm;
	ZHC_SUB( tmp, MKL, 0 );
	MKL = tmp;
}

/* 64 68: 0110 0100 0110 1000 xxxx xxxx */
void op_NEI_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA ), tmp, imm;

	RDOPARG( imm );
	tmp = pa - imm;
	ZHC_SUB( tmp, pa, 0 );
	SKIP_NZ;
}

/* 64 69: 0110 0100 0110 1001 xxxx xxxx */
void op_NEI_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB ), tmp, imm;

	RDOPARG( imm );
	tmp = pb - imm;
	ZHC_SUB( tmp, pb, 0 );
	SKIP_NZ;
}

/* 64 6a: 0110 0100 0110 1010 xxxx xxxx */
void op_NEI_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC ), tmp, imm;

	RDOPARG( imm );
	tmp = pc - imm;
	ZHC_SUB( tmp, pc, 0 );
	SKIP_NZ;
}

/* 64 6b: 0110 0100 0110 1011 xxxx xxxx */
void op_NEI_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), tmp, imm;

	RDOPARG( imm );
	tmp = pd - imm;
	ZHC_SUB( tmp, pd, 0 );
	SKIP_NZ;
}

/* 64 6d: 0110 0100 0110 1101 xxxx xxxx */
void op_NEI_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), tmp, imm;

	RDOPARG( imm );
	tmp = pf - imm;
	ZHC_SUB( tmp, pf, 0 );
	SKIP_NZ;
}

/* 64 6e: 0110 0100 0110 1110 xxxx xxxx */
void op_NEI_MKH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKH - imm;
	ZHC_SUB( tmp, MKH, 0 );
	SKIP_NZ;
}

/* 64 6f: 0110 0100 0110 1111 xxxx xxxx */
void op_NEI_MKL_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKL - imm;
	ZHC_SUB( tmp, MKL, 0 );
	SKIP_NZ;
}

/* 64 70: 0110 0100 0111 0000 xxxx xxxx */
void op_SBI_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA ), tmp, imm;

	RDOPARG( imm );
	tmp = pa - imm - (PSW & CY);
	ZHC_SUB( tmp, pa, (PSW & CY) );
	pa = tmp;
	WP( UPD7810_PORTA, pa );
}

/* 64 71: 0110 0100 0111 0001 xxxx xxxx */
void op_SBI_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB ), tmp, imm;

	RDOPARG( imm );
	tmp = pb - imm - (PSW & CY);
	ZHC_SUB( tmp, pb, (PSW & CY) );
	pb = tmp;
	WP( UPD7810_PORTB, pb );
}

/* 64 72: 0110 0100 0111 0010 xxxx xxxx */
void op_SBI_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC ), tmp, imm;

	RDOPARG( imm );
	tmp = pc - imm - (PSW & CY);
	ZHC_SUB( tmp, pc, (PSW & CY) );
	pc = tmp;
	WP( UPD7810_PORTC, pc );
}

/* 64 73: 0110 0100 0111 0011 xxxx xxxx */
void op_SBI_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), tmp, imm;

	RDOPARG( imm );
	tmp = pd - imm - (PSW & CY);
	ZHC_SUB( tmp, pd, (PSW & CY) );
	pd = tmp;
	WP( UPD7810_PORTD, pd );
}

/* 64 75: 0110 0100 0111 0101 xxxx xxxx */
void op_SBI_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), tmp, imm;

	RDOPARG( imm );
	tmp = pf - imm - (PSW & CY);
	ZHC_SUB( tmp, pf, (PSW & CY) );
	pf = tmp;
	WP( UPD7810_PORTF, pf );
}

/* 64 76: 0110 0100 0111 0110 xxxx xxxx */
void op_SBI_MKH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKH - imm - (PSW & CY);
	ZHC_SUB( tmp, MKH, (PSW & CY) );
	MKH = tmp;
}

/* 64 77: 0110 0100 0111 0111 xxxx xxxx */
void op_SBI_MKL_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKL - imm - (PSW & CY);
	ZHC_SUB( tmp, MKL, (PSW & CY) );
	MKL = tmp;
}

/* 64 78: 0110 0100 0111 1000 xxxx xxxx */
void op_EQI_PA_xx(upd78c11_t *cpu)
{
	uint8_t pa = RP( UPD7810_PORTA ), tmp, imm;

	RDOPARG( imm );
	tmp = pa - imm;
	ZHC_SUB( tmp, pa, 0 );
	SKIP_Z;
}

/* 64 79: 0110 0100 0111 1001 xxxx xxxx */
void op_EQI_PB_xx(upd78c11_t *cpu)
{
	uint8_t pb = RP( UPD7810_PORTB ), tmp, imm;

	RDOPARG( imm );
	tmp = pb - imm;
	ZHC_SUB( tmp, pb, 0 );
	SKIP_Z;
}

/* 64 7a: 0110 0100 0111 1010 xxxx xxxx */
void op_EQI_PC_xx(upd78c11_t *cpu)
{
	uint8_t pc = RP( UPD7810_PORTC ), tmp, imm;

	RDOPARG( imm );
	tmp = pc - imm;
	ZHC_SUB( tmp, pc, 0 );
	SKIP_Z;
}

/* 64 7b: 0110 0100 0111 1011 xxxx xxxx */
void op_EQI_PD_xx(upd78c11_t *cpu)
{
	uint8_t pd = RP( UPD7810_PORTD ), tmp, imm;

	RDOPARG( imm );
	tmp = pd - imm;
	ZHC_SUB( tmp, pd, 0 );
	SKIP_Z;
}

/* 64 7d: 0110 0100 0111 1101 xxxx xxxx */
void op_EQI_PF_xx(upd78c11_t *cpu)
{
	uint8_t pf = RP( UPD7810_PORTF ), tmp, imm;

	RDOPARG( imm );
	tmp = pf - imm;
	ZHC_SUB( tmp, pf, 0 );
	SKIP_Z;
}

/* 64 7e: 0110 0100 0111 1110 xxxx xxxx */
void op_EQI_MKH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKH - imm;
	ZHC_SUB( tmp, MKH, 0 );
	SKIP_Z;
}

/* 64 7f: 0110 0100 0111 1111 xxxx xxxx */
void op_EQI_MKL_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = MKL - imm;
	ZHC_SUB( tmp, MKL, 0 );
	SKIP_Z;
}

/* 64 80: 0110 0100 1000 0000 xxxx xxxx */
void op_MVI_ANM_xx(upd78c11_t *cpu)
{
	RDOPARG( ANM );
}

/* 64 81: 0110 0100 1000 0001 xxxx xxxx */
void op_MVI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	write_smh(imm);
}

/* 64 83: 0110 0100 1000 0011 xxxx xxxx */
void op_MVI_EOM_xx(upd78c11_t *cpu)
{
	RDOPARG( EOM );
	upd7810_write_EOM();
}

/* 64 85: 0110 0100 1000 0101 xxxx xxxx */
void op_MVI_TMM_xx(upd78c11_t *cpu)
{
	RDOPARG( TMM );
}

/* 64 88: 0110 0100 1000 1000 xxxx xxxx */
void op_ANI_ANM_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	ANM &= imm;
	SET_Z(ANM);
}

/* 64 89: 0110 0100 1000 1001 xxxx xxxx */
void op_ANI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	write_smh(SMH & imm);
	SET_Z(SMH);
}

/* 64 8b: 0110 0100 1000 1011 xxxx xxxx */
void op_ANI_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t imm;

	RDOPARG( imm );
	/* only bits #1 and #5 can be read */
	EOM = eom & imm;
	SET_Z(EOM);
	upd7810_write_EOM();
}

/* 64 8d: 0110 0100 1000 1101 xxxx xxxx */
void op_ANI_TMM_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	TMM &= imm;
	SET_Z(TMM);
}

/* 64 90: 0110 0100 1001 0000 xxxx xxxx */
void op_XRI_ANM_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	ANM ^= imm;
	SET_Z(ANM);
}

/* 64 91: 0110 0100 1001 0001 xxxx xxxx */
void op_XRI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	write_smh(SMH ^ imm);
	SET_Z(SMH);
}

/* 64 93: 0110 0100 1001 0011 xxxx xxxx */
void op_XRI_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t imm;

	RDOPARG( imm );
	/* only bits #1 and #5 can be read */
	EOM = eom ^ imm;
	SET_Z(EOM);
	upd7810_write_EOM();
}

/* 64 95: 0110 0100 1001 0101 xxxx xxxx */
void op_XRI_TMM_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	TMM ^= imm;
	SET_Z(TMM);
}

/* 64 98: 0110 0100 1001 1000 xxxx xxxx */
void op_ORI_ANM_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	ANM |= imm;
	SET_Z(ANM);
}

/* 64 99: 0110 0100 1001 1001 xxxx xxxx */
void op_ORI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	write_smh(SMH | imm);
	SET_Z(SMH);
}

/* 64 9b: 0110 0100 1001 1011 xxxx xxxx */
void op_ORI_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t imm;

	RDOPARG( imm );
	/* only bits #1 and #5 can be read */
	EOM = eom | imm;
	SET_Z(EOM);
	upd7810_write_EOM();
}

/* 64 9d: 0110 0100 1001 1101 xxxx xxxx */
void op_ORI_TMM_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	TMM |= imm;
	SET_Z(TMM);
}

/* 64 a0: 0110 0100 1010 0000 xxxx xxxx */
void op_ADINC_ANM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = ANM + imm;

	ZHC_ADD( tmp, ANM, 0 );
	ANM = tmp;
	SKIP_NC;
}

/* 64 a1: 0110 0100 1010 0001 xxxx xxxx */
void op_ADINC_SMH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = SMH + imm;

	ZHC_ADD( tmp, SMH, 0 );
	write_smh(tmp);
	SKIP_NC;
}

/* 64 a3: 0110 0100 1010 0011 xxxx xxxx */
void op_ADINC_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t tmp, imm;

	RDOPARG( imm );
	/* only bits #1 and #5 can be read */
	tmp = eom + imm;

	ZHC_ADD( tmp, eom, 0 );
	EOM = tmp;
	SKIP_NC;
	upd7810_write_EOM();
}

/* 64 a5: 0110 0100 1010 0101 xxxx xxxx */
void op_ADINC_TMM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = TMM + imm;

	ZHC_ADD( tmp, TMM, 0 );
	TMM = tmp;
	SKIP_NC;
}

/* 64 a8: 0110 0100 1010 1000 xxxx xxxx */
void op_GTI_ANM_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = ANM - imm - 1;
	ZHC_SUB( tmp, ANM, 0 );

	SKIP_NC;
}

/* 64 a9: 0110 0100 1010 1001 xxxx xxxx */
void op_GTI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = SMH - imm - 1;
	ZHC_SUB( tmp, SMH, 0 );

	SKIP_NC;
}

/* 64 ab: 0110 0100 1010 1011 xxxx xxxx */
void op_GTI_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = eom - imm - 1;
	ZHC_SUB( tmp, eom, 0 );

	SKIP_NC;
}

/* 64 ad: 0110 0100 1010 1101 xxxx xxxx */
void op_GTI_TMM_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = TMM - imm - 1;
	ZHC_SUB( tmp, TMM, 0 );

	SKIP_NC;
}

/* 64 b0: 0110 0100 1011 0000 xxxx xxxx */
void op_SUINB_ANM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = ANM - imm;
	ZHC_SUB( tmp, ANM, 0 );
	ANM = tmp;
	SKIP_NC;
}

/* 64 b1: 0110 0100 1011 0001 xxxx xxxx */
void op_SUINB_SMH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = SMH - imm;
	ZHC_SUB( tmp, SMH, 0 );
	write_smh(tmp);
	SKIP_NC;
}

/* 64 b3: 0110 0100 1011 0011 xxxx xxxx */
void op_SUINB_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = eom - imm;
	ZHC_SUB( tmp, eom, 0 );
	EOM = tmp;
	SKIP_NC;
	upd7810_write_EOM();
}

/* 64 b5: 0110 0100 1011 0101 xxxx xxxx */
void op_SUINB_TMM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = TMM - imm;
	ZHC_SUB( tmp, TMM, 0 );
	TMM = tmp;
	SKIP_NC;
}

/* 64 b8: 0110 0100 1011 1000 xxxx xxxx */
void op_LTI_ANM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = ANM - imm;
	ZHC_SUB( tmp, ANM, 0 );
	SKIP_CY;
}

/* 64 b9: 0110 0100 1011 1001 xxxx xxxx */
void op_LTI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = SMH - imm;
	ZHC_SUB( tmp, SMH, 0 );
	SKIP_CY;
}

/* 64 bb: 0110 0100 1011 1011 xxxx xxxx */
void op_LTI_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = eom - imm;
	ZHC_SUB( tmp, eom, 0 );
	SKIP_CY;
}

/* 64 bd: 0110 0100 1011 1101 xxxx xxxx */
void op_LTI_TMM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = TMM - imm;
	ZHC_SUB( tmp, TMM, 0 );
	SKIP_CY;
}

/* 64 c0: 0110 0100 1100 0000 xxxx xxxx */
void op_ADI_ANM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = ANM + imm;

	ZHC_ADD( tmp, ANM, 0 );
	ANM = tmp;
}

/* 64 c1: 0110 0100 1100 0001 xxxx xxxx */
void op_ADI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = SMH + imm;

	ZHC_ADD( tmp, SMH, 0 );
	write_smh(tmp);
}

/* 64 c3: 0110 0100 1100 0011 xxxx xxxx */
void op_ADI_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = eom + imm;

	ZHC_ADD( tmp, eom, 0 );
	EOM = tmp;
	upd7810_write_EOM();
}

/* 64 c5: 0110 0100 1100 0101 xxxx xxxx */
void op_ADI_TMM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = TMM + imm;

	ZHC_ADD( tmp, TMM, 0 );
	TMM = tmp;
}

/* 64 c8: 0110 0100 1100 1000 xxxx xxxx */
void op_ONI_ANM_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( ANM & imm );
	SKIP_NZ;
}

/* 64 c9: 0110 0100 1100 1001 xxxx xxxx */
void op_ONI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( SMH & imm );
	SKIP_NZ;
}

/* 64 cb: 0110 0100 1100 1011 xxxx xxxx */
void op_ONI_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( eom & imm );
	SKIP_NZ;
}

/* 64 cd: 0110 0100 1100 1101 xxxx xxxx */
void op_ONI_TMM_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( TMM & imm );
	SKIP_NZ;
}

/* 64 d0: 0110 0100 1101 0000 xxxx xxxx */
void op_ACI_ANM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = ANM + imm + (PSW & CY);

	ZHC_ADD( tmp, ANM, (PSW & CY) );
	ANM = tmp;
}

/* 64 d1: 0110 0100 1101 0001 xxxx xxxx */
void op_ACI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = SMH + imm + (PSW & CY);

	ZHC_ADD( tmp, SMH, (PSW & CY) );
	write_smh(tmp);
}

/* 64 d3: 0110 0100 1101 0011 xxxx xxxx */
void op_ACI_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = eom + imm + (PSW & CY);

	ZHC_ADD( tmp, eom, (PSW & CY) );
	EOM = tmp;
	upd7810_write_EOM();
}

/* 64 d5: 0110 0100 1101 0101 xxxx xxxx */
void op_ACI_TMM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = TMM + imm + (PSW & CY);

	ZHC_ADD( tmp, TMM, (PSW & CY) );
	TMM = tmp;
}

/* 64 d8: 0110 0100 1101 1000 xxxx xxxx */
void op_OFFI_ANM_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( ANM & imm );
	SKIP_Z;
}

/* 64 d9: 0110 0100 1101 1001 xxxx xxxx */
void op_OFFI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( SMH & imm );
	SKIP_Z;
}

/* 64 db: 0110 0100 1101 1011 xxxx xxxx */
void op_OFFI_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( eom & imm );
	SKIP_Z;
}

/* 64 dd: 0110 0100 1101 1101 xxxx xxxx */
void op_OFFI_TMM_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( TMM & imm );
	SKIP_Z;
}

/* 64 e0: 0110 0100 1110 0000 xxxx xxxx */
void op_SUI_ANM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = ANM - imm;
	ZHC_SUB( tmp, ANM, 0 );
	ANM = tmp;
}

/* 64 e1: 0110 0100 1110 0001 xxxx xxxx */
void op_SUI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = SMH - imm;
	ZHC_SUB( tmp, SMH, 0 );
	write_smh(tmp);
}

/* 64 e3: 0110 0100 1110 0011 xxxx xxxx */
void op_SUI_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = eom - imm;
	ZHC_SUB( tmp, eom, 0 );
	EOM = tmp;
	upd7810_write_EOM();
}

/* 64 e5: 0110 0100 1110 0101 xxxx xxxx */
void op_SUI_TMM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = TMM - imm;
	ZHC_SUB( tmp, TMM, 0 );
	TMM = tmp;
}

/* 64 e8: 0110 0100 1110 1000 xxxx xxxx */
void op_NEI_ANM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = ANM - imm;
	ZHC_SUB( tmp, ANM, 0 );
	SKIP_NZ;
}

/* 64 e9: 0110 0100 1110 1001 xxxx xxxx */
void op_NEI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = SMH - imm;
	ZHC_SUB( tmp, SMH, 0 );
	SKIP_NZ;
}

/* 64 eb: 0110 0100 1110 1011 xxxx xxxx */
void op_NEI_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = eom - imm;
	ZHC_SUB( tmp, eom, 0 );
	SKIP_NZ;
}

/* 64 ed: 0110 0100 1110 1101 xxxx xxxx */
void op_NEI_TMM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = TMM - imm;
	ZHC_SUB( tmp, TMM, 0 );
	SKIP_NZ;
}

/* 64 f0: 0110 0100 1111 0000 xxxx xxxx */
void op_SBI_ANM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = ANM - imm - (PSW & CY);
	ZHC_SUB( tmp, ANM, (PSW & CY) );
	ANM = tmp;
}

/* 64 f1: 0110 0100 1111 0001 xxxx xxxx */
void op_SBI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = SMH - imm - (PSW & CY);
	ZHC_SUB( tmp, SMH, (PSW & CY) );
	write_smh(tmp);
}

/* 64 f3: 0110 0100 1111 0011 xxxx xxxx */
void op_SBI_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = eom - imm - (PSW & CY);
	ZHC_SUB( tmp, eom, (PSW & CY) );
	EOM = tmp;
	upd7810_write_EOM();
}

/* 64 f5: 0110 0100 1111 0101 xxxx xxxx */
void op_SBI_TMM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = TMM - imm - (PSW & CY);
	ZHC_SUB( tmp, TMM, (PSW & CY) );
	TMM = tmp;
}

/* 64 f8: 0110 0100 1111 1000 xxxx xxxx */
void op_EQI_ANM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = ANM - imm;
	ZHC_SUB( tmp, ANM, 0 );
	SKIP_Z;
}

/* 64 f9: 0110 0100 1111 1001 xxxx xxxx */
void op_EQI_SMH_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = SMH - imm;
	ZHC_SUB( tmp, SMH, 0 );
	SKIP_Z;
}

/* 64 fb: 0110 0100 1111 1011 xxxx xxxx */
void op_EQI_EOM_xx(upd78c11_t *cpu)
{
	/* only bits #1 and #5 can be read */
	uint8_t eom = EOM & 0x22;
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = eom - imm;
	ZHC_SUB( tmp, eom, 0 );
	SKIP_Z;
}

/* 64 fd: 0110 0100 1111 1101 xxxx xxxx */
void op_EQI_TMM_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = TMM - imm;
	ZHC_SUB( tmp, TMM, 0 );
	SKIP_Z;
}

/* prefix 70 */
/* 70 0e: 0111 0000 0000 1110 llll llll hhhh hhhh */
void op_SSPD_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	WM( ea.d, SPL );
	WM( ea.d + 1, SPH );
}

/* 70 0f: 0111 0000 0000 1111 llll llll hhhh hhhh */
void op_LSPD_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	SPL = RM( ea.d );
	SPH = RM( ea.d + 1 );
}

/* 70 1e: 0111 0000 0001 1110 llll llll hhhh hhhh */
void op_SBCD_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	WM( ea.d, C );
	WM( ea.d + 1, B );
}

/* 70 1f: 0111 0000 0001 1111 llll llll hhhh hhhh */
void op_LBCD_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	C = RM( ea.d );
	B = RM( ea.d + 1 );
}

/* 70 2e: 0111 0000 0010 1110 llll llll hhhh hhhh */
void op_SDED_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	WM( ea.d, E );
	WM( ea.d + 1, D );
}

/* 70 2f: 0111 0000 0010 1111 llll llll hhhh hhhh */
void op_LDED_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	E = RM( ea.d );
	D = RM( ea.d + 1 );
}

/* 70 3e: 0111 0000 0011 1110 llll llll hhhh hhhh */
void op_SHLD_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	WM( ea.d, L );
	WM( ea.d + 1, H );
}

/* 70 3f: 0111 0000 0011 1111 llll llll hhhh hhhh */
void op_LHLD_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	L = RM( ea.d );
	H = RM( ea.d + 1 );
}

/* 70 41: 0111 0000 0100 0001 */
void op_EADD_EA_A(upd78c11_t *cpu)
{
	uint16_t tmp;
	tmp = EA + A;
	ZHC_ADD( tmp, EA, 0 );
	EA = tmp;
}

/* 70 42: 0111 0000 0100 0010 */
void op_EADD_EA_B(upd78c11_t *cpu)
{
	uint16_t tmp;
	tmp = EA + B;
	ZHC_ADD( tmp, EA, 0 );
	EA = tmp;
}

/* 70 43: 0111 0000 0100 0011 */
void op_EADD_EA_C(upd78c11_t *cpu)
{
	uint16_t tmp;
	tmp = EA + C;
	ZHC_ADD( tmp, EA, 0 );
	EA = tmp;
}

/* 70 61: 0111 0000 0110 0001 */
void op_ESUB_EA_A(upd78c11_t *cpu)
{
	uint16_t tmp;
	tmp = EA - A;
	ZHC_SUB( tmp, EA, 0 );
	EA = tmp;
}

/* 70 62: 0111 0000 0110 0010 */
void op_ESUB_EA_B(upd78c11_t *cpu)
{
	uint16_t tmp;
	tmp = EA - B;
	ZHC_SUB( tmp, EA, 0 );
	EA = tmp;
}

/* 70 63: 0111 0000 0110 0011 */
void op_ESUB_EA_C(upd78c11_t *cpu)
{
	uint16_t tmp;
	tmp = EA - C;
	ZHC_SUB( tmp, EA, 0 );
	EA = tmp;
}

/* 70 68: 0111 0000 0110 1000 llll llll hhhh hhhh */
void op_MOV_V_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	V = RM( ea.d );
}

/* 70 69: 0111 0000 0110 1001 llll llll hhhh hhhh */
void op_MOV_A_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	A = RM( ea.d );
}

/* 70 6a: 0111 0000 0110 1010 llll llll hhhh hhhh */
void op_MOV_B_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	B = RM( ea.d );
}

/* 70 6b: 0111 0000 0110 1011 llll llll hhhh hhhh */
void op_MOV_C_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	C = RM( ea.d );
}

/* 70 6c: 0111 0000 0110 1100 llll llll hhhh hhhh */
void op_MOV_D_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	D = RM( ea.d );
}

/* 70 6d: 0111 0000 0110 1101 llll llll hhhh hhhh */
void op_MOV_E_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	E = RM( ea.d );
}

/* 70 6e: 0111 0000 0110 1110 llll llll hhhh hhhh */
void op_MOV_H_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	H = RM( ea.d );
}

/* 70 6f: 0111 0000 0110 1111 llll llll hhhh hhhh */
void op_MOV_L_w(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	L = RM( ea.d );
}

/* 70 78: 0111 0000 0111 1000 llll llll hhhh hhhh */
void op_MOV_w_V(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	WM( ea.d, V );
}

/* 70 79: 0111 0000 0111 1001 llll llll hhhh hhhh */
void op_MOV_w_A(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	WM( ea.d, A );
}

/* 70 7a: 0111 0000 0111 1010 llll llll hhhh hhhh */
void op_MOV_w_B(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	WM( ea.d, B );
}

/* 70 7b: 0111 0000 0111 1011 llll llll hhhh hhhh */
void op_MOV_w_C(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	WM( ea.d, C );
}

/* 70 7c: 0111 0000 0111 1100 llll llll hhhh hhhh */
void op_MOV_w_D(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	WM( ea.d, D );
}

/* 70 7d: 0111 0000 0111 1101 llll llll hhhh hhhh */
void op_MOV_w_E(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	WM( ea.d, E );
}

/* 70 7e: 0111 0000 0111 1110 llll llll hhhh hhhh */
void op_MOV_w_H(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	WM( ea.d, H );
}

/* 70 7f: 0111 0000 0111 1111 llll llll hhhh hhhh */
void op_MOV_w_L(upd78c11_t *cpu)
{
	PAIR ea;
	ea.d = 0;

	RDOPARG( ea.b.l );
	RDOPARG( ea.b.h );
	WM( ea.d, L );
}

/* 70 89: 0111 0000 1000 1001 */
void op_ANAX_B(upd78c11_t *cpu)
{
	A &= RM( BC );
	SET_Z(A);
}

/* 70 8a: 0111 0000 1000 1010 */
void op_ANAX_D(upd78c11_t *cpu)
{
	A &= RM( DE );
	SET_Z(A);
}

/* 70 8b: 0111 0000 1000 1011 */
void op_ANAX_H(upd78c11_t *cpu)
{
	A &= RM( HL );
	SET_Z(A);
}

/* 70 8c: 0111 0000 1000 1100 */
void op_ANAX_Dp(upd78c11_t *cpu)
{
	A &= RM( DE );
	DE++;
	SET_Z(A);
}

/* 70 8d: 0111 0000 1000 1101 */
void op_ANAX_Hp(upd78c11_t *cpu)
{
	A &= RM( HL );
	HL++;
	SET_Z(A);
}

/* 70 8e: 0111 0000 1000 1110 */
void op_ANAX_Dm(upd78c11_t *cpu)
{
	A &= RM( DE );
	DE--;
	SET_Z(A);
}

/* 70 8f: 0111 0000 1000 1111 */
void op_ANAX_Hm(upd78c11_t *cpu)
{
	A &= RM( HL );
	HL--;
	SET_Z(A);
}

/* 70 91: 0111 0000 1001 0001 */
void op_XRAX_B(upd78c11_t *cpu)
{
	A ^= RM( BC );
	SET_Z(A);
}

/* 70 92: 0111 0000 1001 0010 */
void op_XRAX_D(upd78c11_t *cpu)
{
	A ^= RM( DE );
	SET_Z(A);
}

/* 70 93: 0111 0000 1001 0011 */
void op_XRAX_H(upd78c11_t *cpu)
{
	A ^= RM( HL );
	SET_Z(A);
}

/* 70 94: 0111 0000 1001 0100 */
void op_XRAX_Dp(upd78c11_t *cpu)
{
	A ^= RM( DE );
	DE++;
	SET_Z(A);
}

/* 70 95: 0111 0000 1001 0101 */
void op_XRAX_Hp(upd78c11_t *cpu)
{
	A ^= RM( HL );
	HL++;
	SET_Z(A);
}

/* 70 96: 0111 0000 1001 0110 */
void op_XRAX_Dm(upd78c11_t *cpu)
{
	A ^= RM( DE );
	DE--;
	SET_Z(A);
}

/* 70 97: 0111 0000 1001 0111 */
void op_XRAX_Hm(upd78c11_t *cpu)
{
	A ^= RM( HL );
	HL--;
	SET_Z(A);
}

/* 70 99: 0111 0000 1001 1001 */
void op_ORAX_B(upd78c11_t *cpu)
{
	A |= RM( BC );
	SET_Z(A);
}

/* 70 9a: 0111 0000 1001 1010 */
void op_ORAX_D(upd78c11_t *cpu)
{
	A |= RM( DE );
	SET_Z(A);
}

/* 70 9b: 0111 0000 1001 1011 */
void op_ORAX_H(upd78c11_t *cpu)
{
	A |= RM( HL );
	SET_Z(A);
}

/* 70 9c: 0111 0000 1001 0100 */
void op_ORAX_Dp(upd78c11_t *cpu)
{
	A |= RM( DE );
	DE++;
	SET_Z(A);
}

/* 70 9d: 0111 0000 1001 1101 */
void op_ORAX_Hp(upd78c11_t *cpu)
{
	A |= RM( HL );
	HL++;
	SET_Z(A);
}

/* 70 9e: 0111 0000 1001 1110 */
void op_ORAX_Dm(upd78c11_t *cpu)
{
	A |= RM( DE );
	DE--;
	SET_Z(A);
}

/* 70 9f: 0111 0000 1001 1111 */
void op_ORAX_Hm(upd78c11_t *cpu)
{
	A |= RM( HL );
	HL--;
	SET_Z(A);
}

/* 70 a1: 0111 0000 1010 0001 */
void op_ADDNCX_B(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( BC );
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 a2: 0111 0000 1010 0010 */
void op_ADDNCX_D(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( DE );
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 a3: 0111 0000 1010 0011 */
void op_ADDNCX_H(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( HL );
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 a4: 0111 0000 1010 0100 */
void op_ADDNCX_Dp(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( DE );
	DE++;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 a5: 0111 0000 1010 0101 */
void op_ADDNCX_Hp(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( HL );
	HL++;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 a6: 0111 0000 1010 0110 */
void op_ADDNCX_Dm(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( DE );
	DE--;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 a7: 0111 0000 1010 0111 */
void op_ADDNCX_Hm(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( HL );
	HL--;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 a9: 0111 0000 1010 1001 */
void op_GTAX_B(upd78c11_t *cpu)
{
	uint16_t tmp = A - RM( BC ) - 1;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 70 aa: 0111 0000 1010 1010 */
void op_GTAX_D(upd78c11_t *cpu)
{
	uint16_t tmp = A - RM( DE ) - 1;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 70 ab: 0111 0000 1010 1011 */
void op_GTAX_H(upd78c11_t *cpu)
{
	uint16_t tmp = A - RM( HL ) - 1;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 70 ac: 0111 0000 1010 1100 */
void op_GTAX_Dp(upd78c11_t *cpu)
{
	uint16_t tmp = A - RM( DE ) - 1;
	DE++;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 70 ad: 0111 0000 1010 1101 */
void op_GTAX_Hp(upd78c11_t *cpu)
{
	uint16_t tmp = A - RM( HL ) - 1;
	HL++;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 70 ae: 0111 0000 1010 1110 */
void op_GTAX_Dm(upd78c11_t *cpu)
{
	uint16_t tmp = A - RM( DE ) - 1;
	DE--;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 70 af: 0111 0000 1010 1111 */
void op_GTAX_Hm(upd78c11_t *cpu)
{
	uint16_t tmp = A - RM( HL ) - 1;
	HL--;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 70 b1: 0111 0000 1011 0001 */
void op_SUBNBX_B(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( BC );
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 b2: 0111 0000 1011 0010 */
void op_SUBNBX_D(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 b3: 0111 0000 1011 0011 */
void op_SUBNBX_H(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 b4: 0111 0000 1011 0100 */
void op_SUBNBX_Dp(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	DE++;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 b5: 0111 0000 1011 0101 */
void op_SUBNBX_Hp(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	HL++;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 b6: 0111 0000 1011 0110 */
void op_SUBNBX_Dm(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	DE--;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 b7: 0111 0000 1011 0111 */
void op_SUBNBX_Hm(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	HL--;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 70 b9: 0111 0000 1011 1001 */
void op_LTAX_B(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( BC );
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 70 ba: 0111 0000 1011 1010 */
void op_LTAX_D(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 70 bb: 0111 0000 1011 1011 */
void op_LTAX_H(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 70 bc: 0111 0000 1011 1100 */
void op_LTAX_Dp(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	DE++;
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 70 bd: 0111 0000 1011 1101 */
void op_LTAX_Hp(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	HL++;
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 70 be: 0111 0000 1011 1110 */
void op_LTAX_Dm(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	DE--;
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 70 bf: 0111 0000 1011 1111 */
void op_LTAX_Hm(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	HL--;
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 70 c1: 0111 0000 1100 0001 */
void op_ADDX_B(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( BC );
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 c2: 0111 0000 1100 0010 */
void op_ADDX_D(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( DE );
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 c3: 0111 0000 1100 0011 */
void op_ADDX_H(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( HL );
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 c4: 0111 0000 1100 0100 */
void op_ADDX_Dp(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( DE );
	DE++;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 c5: 0111 0000 1100 0101 */
void op_ADDX_Hp(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( HL );
	HL++;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 c6: 0111 0000 1100 0110 */
void op_ADDX_Dm(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( DE );
	DE--;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 c7: 0111 0000 1100 0111 */
void op_ADDX_Hm(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( HL );
	HL--;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 c9: 0111 0000 1100 1001 */
void op_ONAX_B(upd78c11_t *cpu)
{
	if (A & RM( BC ))
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 70 ca: 0111 0000 1100 1010 */
void op_ONAX_D(upd78c11_t *cpu)
{
	if (A & RM( DE ))
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 70 cb: 0111 0000 1100 1011 */
void op_ONAX_H(upd78c11_t *cpu)
{
	if (A & RM( HL ))
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 70 cc: 0111 0000 1100 1100 */
void op_ONAX_Dp(upd78c11_t *cpu)
{
	if (A & RM( DE ))
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
	DE++;
}

/* 70 cd: 0111 0000 1100 1101 */
void op_ONAX_Hp(upd78c11_t *cpu)
{
	if (A & RM( HL ))
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
	HL++;
}

/* 70 ce: 0111 0000 1100 1110 */
void op_ONAX_Dm(upd78c11_t *cpu)
{
	if (A & RM( DE ))
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
	DE--;
}

/* 70 cf: 0111 0000 1100 1111 */
void op_ONAX_Hm(upd78c11_t *cpu)
{
	if (A & RM( HL ))
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
	HL--;
}

/* 70 d1: 0111 0000 1101 0001 */
void op_ADCX_B(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( BC ) + (PSW & CY);
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 d2: 0111 0000 1101 0010 */
void op_ADCX_D(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( DE ) + (PSW & CY);
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 d3: 0111 0000 1101 0011 */
void op_ADCX_H(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( HL ) + (PSW & CY);
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 d4: 0111 0000 1101 0100 */
void op_ADCX_Dp(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( DE ) + (PSW & CY);
	DE++;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 d5: 0111 0000 1101 0101 */
void op_ADCX_Hp(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( HL ) + (PSW & CY);
	HL++;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 d6: 0111 0000 1101 0110 */
void op_ADCX_Dm(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( DE ) + (PSW & CY);
	DE--;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 d7: 0111 0000 1101 0111 */
void op_ADCX_Hm(upd78c11_t *cpu)
{
	uint8_t tmp = A + RM( HL ) + (PSW & CY);
	HL--;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 70 d9: 0111 0000 1101 1001 */
void op_OFFAX_B(upd78c11_t *cpu)
{
	if ( A & RM( BC ) )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 70 da: 0111 0000 1101 1010 */
void op_OFFAX_D(upd78c11_t *cpu)
{
	if ( A & RM( DE ) )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 70 db: 0111 0000 1101 1011 */
void op_OFFAX_H(upd78c11_t *cpu)
{
	if ( A & RM( HL ) )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 70 dc: 0111 0000 1101 1100 */
void op_OFFAX_Dp(upd78c11_t *cpu)
{
	if ( A & RM( DE ) )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
	DE++;
}

/* 70 dd: 0111 0000 1101 1101 */
void op_OFFAX_Hp(upd78c11_t *cpu)
{
	if ( A & RM( HL ) )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
	HL++;
}

/* 70 de: 0111 0000 1101 1110 */
void op_OFFAX_Dm(upd78c11_t *cpu)
{
	if ( A & RM( DE ) )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
	DE--;
}

/* 70 df: 0111 0000 1101 1111 */
void op_OFFAX_Hm(upd78c11_t *cpu)
{
	if ( A & RM( HL ) )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
	HL--;
}

/* 70 e1: 0111 0000 1110 0001 */
void op_SUBX_B(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( BC );
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
}

/* 70 e2: 0111 0000 1110 0010 */
void op_SUBX_D(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
}

/* 70 e3: 0111 0000 1110 0011 */
void op_SUBX_H(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
}

/* 70 e4: 0111 0000 1110 0100 */
void op_SUBX_Dp(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	DE++;
}

/* 70 e5: 0111 0000 1110 0101 */
void op_SUBX_Hp(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	HL++;
}

/* 70 e6: 0111 0000 1110 0110 */
void op_SUBX_Dm(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	DE--;
}

/* 70 e7: 0111 0000 1110 0111 */
void op_SUBX_Hm(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	HL--;
}

/* 70 e9: 0111 0000 1110 1001 */
void op_NEAX_B(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( BC );
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 70 ea: 0111 0000 1110 1010 */
void op_NEAX_D(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 70 eb: 0111 0000 1110 1011 */
void op_NEAX_H(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 70 ec: 0111 0000 1110 1100 */
void op_NEAX_Dp(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	DE++;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 70 ed: 0111 0000 1110 1101 */
void op_NEAX_Hp(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	HL++;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 70 ee: 0111 0000 1110 1110 */
void op_NEAX_Dm(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	DE--;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 70 ef: 0111 0000 1110 1111 */
void op_NEAX_Hm(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	HL--;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 70 f1: 0111 0000 1111 0001 */
void op_SBBX_B(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( BC ) - (PSW & CY);
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 70 f2: 0111 0000 1111 0010 */
void op_SBBX_D(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE ) - (PSW & CY);
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 70 f3: 0111 0000 1111 0011 */
void op_SBBX_H(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL ) - (PSW & CY);
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 70 f4: 0111 0000 1111 0100 */
void op_SBBX_Dp(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE ) - (PSW & CY);
	DE++;
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 70 f5: 0111 0000 1111 0101 */
void op_SBBX_Hp(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL ) - (PSW & CY);
	HL++;
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 70 f6: 0111 0000 1111 0110 */
void op_SBBX_Dm(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE ) - (PSW & CY);
	DE--;
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 70 f7: 0111 0000 1111 0111 */
void op_SBBX_Hm(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL ) - (PSW & CY);
	HL--;
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 70 f9: 0111 0000 1111 1001 */
void op_EQAX_B(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( BC );
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 70 fa: 0111 0000 1111 1010 */
void op_EQAX_D(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 70 fb: 0111 0000 1111 1011 */
void op_EQAX_H(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 70 fc: 0111 0000 1111 1100 */
void op_EQAX_Dp(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	DE++;
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 70 fd: 0111 0000 1111 1101 */
void op_EQAX_Hp(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	HL++;
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 70 fe: 0111 0000 1111 1110 */
void op_EQAX_Dm(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( DE );
	DE--;
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 70 ff: 0111 0000 1111 1111 */
void op_EQAX_Hm(upd78c11_t *cpu)
{
	uint8_t tmp = A - RM( HL );
	HL--;
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* prefix 74 */
/* 74 08: 0111 0100 0000 1000 xxxx xxxx */
void op_ANI_V_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	V &= imm;
	SET_Z(V);
}

/* 74 09: 0111 0100 0000 1001 xxxx xxxx */
void op_ANI_A_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	A &= imm;
	SET_Z(A);
}

/* 74 0a: 0111 0100 0000 1010 xxxx xxxx */
void op_ANI_B_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	B &= imm;
	SET_Z(B);
}

/* 74 0b: 0111 0100 0000 1011 xxxx xxxx */
void op_ANI_C_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	C &= imm;
	SET_Z(C);
}

/* 74 0c: 0111 0100 0000 1100 xxxx xxxx */
void op_ANI_D_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	D &= imm;
	SET_Z(D);
}

/* 74 0d: 0111 0100 0000 1101 xxxx xxxx */
void op_ANI_E_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	E &= imm;
	SET_Z(E);
}

/* 74 0e: 0111 0100 0000 1110 xxxx xxxx */
void op_ANI_H_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	H &= imm;
	SET_Z(H);
}

/* 74 0f: 0111 0100 0000 1111 xxxx xxxx */
void op_ANI_L_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	L &= imm;
	SET_Z(L);
}

/* 74 10: 0111 0100 0001 0000 xxxx xxxx */
void op_XRI_V_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	V ^= imm;
	SET_Z(V);
}

/* 74 11: 0111 0100 0001 0001 xxxx xxxx */
void op_XRI_A_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	A ^= imm;
	SET_Z(A);
}

/* 74 12: 0111 0100 0001 0010 xxxx xxxx */
void op_XRI_B_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	B ^= imm;
	SET_Z(B);
}

/* 74 13: 0111 0100 0001 0011 xxxx xxxx */
void op_XRI_C_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	C ^= imm;
	SET_Z(C);
}

/* 74 14: 0111 0100 0001 0100 xxxx xxxx */
void op_XRI_D_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	D ^= imm;
	SET_Z(D);
}

/* 74 15: 0111 0100 0001 0101 xxxx xxxx */
void op_XRI_E_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	E ^= imm;
	SET_Z(E);
}

/* 74 16: 0111 0100 0001 0110 xxxx xxxx */
void op_XRI_H_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	H ^= imm;
	SET_Z(H);
}

/* 74 17: 0111 0100 0001 0111 xxxx xxxx */
void op_XRI_L_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	L ^= imm;
	SET_Z(L);
}

/* 74 18: 0111 0100 0001 1000 xxxx xxxx */
void op_ORI_V_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	V |= imm;
	SET_Z(V);
}

/* 74 19: 0111 0100 0001 1001 xxxx xxxx */
void op_ORI_A_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	A |= imm;
	SET_Z(A);
}

/* 74 1a: 0111 0100 0001 1010 xxxx xxxx */
void op_ORI_B_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	B |= imm;
	SET_Z(B);
}

/* 74 1b: 0111 0100 0001 1011 xxxx xxxx */
void op_ORI_C_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	C |= imm;
	SET_Z(C);
}

/* 74 1c: 0111 0100 0001 1100 xxxx xxxx */
void op_ORI_D_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	D |= imm;
	SET_Z(D);
}

/* 74 1d: 0111 0100 0001 1101 xxxx xxxx */
void op_ORI_E_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	E |= imm;
	SET_Z(E);
}

/* 74 1e: 0111 0100 0001 1110 xxxx xxxx */
void op_ORI_H_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	H |= imm;
	SET_Z(H);
}

/* 74 1f: 0111 0100 0001 1111 xxxx xxxx */
void op_ORI_L_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	L |= imm;
	SET_Z(L);
}

/* 74 20: 0111 0100 0010 0000 xxxx xxxx */
void op_ADINC_V_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = V + imm;

	ZHC_ADD( tmp, V, 0 );
	V = tmp;
	SKIP_NC;
}

/* 74 21: 0111 0100 0010 0001 xxxx xxxx */
void op_ADINC_A_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = A + imm;

	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 74 22: 0111 0100 0010 0010 xxxx xxxx */
void op_ADINC_B_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = B + imm;

	ZHC_ADD( tmp, B, 0 );
	B = tmp;
	SKIP_NC;
}

/* 74 23: 0111 0100 0010 0011 xxxx xxxx */
void op_ADINC_C_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = C + imm;

	ZHC_ADD( tmp, C, 0 );
	C = tmp;
	SKIP_NC;
}

/* 74 24: 0111 0100 0010 0100 xxxx xxxx */
void op_ADINC_D_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = D + imm;

	ZHC_ADD( tmp, D, 0 );
	D = tmp;
	SKIP_NC;
}

/* 74 25: 0111 0100 0010 0101 xxxx xxxx */
void op_ADINC_E_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = E + imm;

	ZHC_ADD( tmp, E, 0 );
	E = tmp;
	SKIP_NC;
}

/* 74 26: 0111 0100 0010 0110 xxxx xxxx */
void op_ADINC_H_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = H + imm;

	ZHC_ADD( tmp, H, 0 );
	H = tmp;
	SKIP_NC;
}

/* 74 27: 0111 0100 0010 0111 xxxx xxxx */
void op_ADINC_L_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = L + imm;

	ZHC_ADD( tmp, L, 0 );
	L = tmp;
	SKIP_NC;
}

/* 74 28: 0111 0100 0010 1000 xxxx xxxx */
void op_GTI_V_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = V - imm - 1;
	ZHC_SUB( tmp, V, 0 );

	SKIP_NC;
}

/* 74 29: 0111 0100 0010 1001 xxxx xxxx */
void op_GTI_A_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = A - imm - 1;
	ZHC_SUB( tmp, A, 0 );

	SKIP_NC;
}

/* 74 2a: 0111 0100 0010 1010 xxxx xxxx */
void op_GTI_B_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = B - imm - 1;
	ZHC_SUB( tmp, B, 0 );

	SKIP_NC;
}

/* 74 2b: 0111 0100 0010 1011 xxxx xxxx */
void op_GTI_C_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = C - imm - 1;
	ZHC_SUB( tmp, C, 0 );

	SKIP_NC;
}

/* 74 2c: 0111 0100 0010 1100 xxxx xxxx */
void op_GTI_D_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = D - imm - 1;
	ZHC_SUB( tmp, D, 0 );

	SKIP_NC;
}

/* 74 2d: 0111 0100 0010 1101 xxxx xxxx */
void op_GTI_E_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = E - imm - 1;
	ZHC_SUB( tmp, E, 0 );

	SKIP_NC;
}

/* 74 2e: 0111 0100 0010 1110 xxxx xxxx */
void op_GTI_H_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = H - imm - 1;
	ZHC_SUB( tmp, H, 0 );

	SKIP_NC;
}

/* 74 2f: 0111 0100 0010 1111 xxxx xxxx */
void op_GTI_L_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	uint16_t tmp;

	RDOPARG( imm );
	tmp = L - imm - 1;
	ZHC_SUB( tmp, L, 0 );

	SKIP_NC;
}

/* 74 30: 0111 0100 0011 0000 xxxx xxxx */
void op_SUINB_V_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = V - imm;
	ZHC_SUB( tmp, V, 0 );
	V = tmp;
	SKIP_NC;
}

/* 74 31: 0111 0100 0011 0001 xxxx xxxx */
void op_SUINB_A_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = A - imm;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 74 32: 0111 0100 0011 0010 xxxx xxxx */
void op_SUINB_B_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = B - imm;
	ZHC_SUB( tmp, B, 0 );
	B = tmp;
	SKIP_NC;
}

/* 74 33: 0111 0100 0011 0011 xxxx xxxx */
void op_SUINB_C_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = C - imm;
	ZHC_SUB( tmp, C, 0 );
	C = tmp;
	SKIP_NC;
}

/* 74 34: 0111 0100 0011 0100 xxxx xxxx */
void op_SUINB_D_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = D - imm;
	ZHC_SUB( tmp, D, 0 );
	D = tmp;
	SKIP_NC;
}

/* 74 35: 0111 0100 0011 0101 xxxx xxxx */
void op_SUINB_E_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = E - imm;
	ZHC_SUB( tmp, E, 0 );
	E = tmp;
	SKIP_NC;
}

/* 74 36: 0111 0100 0011 0110 xxxx xxxx */
void op_SUINB_H_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = H - imm;
	ZHC_SUB( tmp, H, 0 );
	H = tmp;
	SKIP_NC;
}

/* 74 37: 0111 0100 0011 0111 xxxx xxxx */
void op_SUINB_L_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = L - imm;
	ZHC_SUB( tmp, L, 0 );
	L = tmp;
	SKIP_NC;
}

/* 74 38: 0111 0100 0011 1000 xxxx xxxx */
void op_LTI_V_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = V - imm;
	ZHC_SUB( tmp, V, 0 );
	SKIP_CY;
}

/* 74 39: 0111 0100 0011 1001 xxxx xxxx */
void op_LTI_A_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = A - imm;
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 74 3a: 0111 0100 0011 1010 xxxx xxxx */
void op_LTI_B_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = B - imm;
	ZHC_SUB( tmp, B, 0 );
	SKIP_CY;
}

/* 74 3b: 0111 0100 0011 1011 xxxx xxxx */
void op_LTI_C_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = C - imm;
	ZHC_SUB( tmp, C, 0 );
	SKIP_CY;
}

/* 74 3c: 0111 0100 0011 1100 xxxx xxxx */
void op_LTI_D_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = D - imm;
	ZHC_SUB( tmp, D, 0 );
	SKIP_CY;
}

/* 74 3d: 0111 0100 0011 1101 xxxx xxxx */
void op_LTI_E_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = E - imm;
	ZHC_SUB( tmp, E, 0 );
	SKIP_CY;
}

/* 74 3e: 0111 0100 0011 1110 xxxx xxxx */
void op_LTI_H_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = H - imm;
	ZHC_SUB( tmp, H, 0 );
	SKIP_CY;
}

/* 74 3f: 0111 0100 0011 1111 xxxx xxxx */
void op_LTI_L_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = L - imm;
	ZHC_SUB( tmp, L, 0 );
	SKIP_CY;
}

/* 74 40: 0111 0100 0100 0000 xxxx xxxx */
void op_ADI_V_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = V + imm;

	ZHC_ADD( tmp, V, 0 );
	V = tmp;
}

/* 74 41: 0111 0100 0100 0001 xxxx xxxx */
void op_ADI_A_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = A + imm;

	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 74 42: 0111 0100 0100 0010 xxxx xxxx */
void op_ADI_B_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = B + imm;

	ZHC_ADD( tmp, B, 0 );
	B = tmp;
}

/* 74 43: 0111 0100 0100 0011 xxxx xxxx */
void op_ADI_C_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = C + imm;

	ZHC_ADD( tmp, C, 0 );
	C = tmp;
}

/* 74 44: 0111 0100 0100 0100 xxxx xxxx */
void op_ADI_D_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = D + imm;

	ZHC_ADD( tmp, D, 0 );
	D = tmp;
}

/* 74 45: 0111 0100 0100 0101 xxxx xxxx */
void op_ADI_E_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = E + imm;

	ZHC_ADD( tmp, E, 0 );
	E = tmp;
}

/* 74 46: 0111 0100 0100 0110 xxxx xxxx */
void op_ADI_H_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = H + imm;

	ZHC_ADD( tmp, H, 0 );
	H = tmp;
}

/* 74 47: 0111 0100 0100 0111 xxxx xxxx */
void op_ADI_L_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = L + imm;

	ZHC_ADD( tmp, L, 0 );
	L = tmp;
}

/* 74 48: 0111 0100 0100 1000 xxxx xxxx */
void op_ONI_V_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( V & imm );
	SKIP_NZ;
}

/* 74 49: 0111 0100 0100 1001 xxxx xxxx */
void op_ONI_A_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( A & imm );
	SKIP_NZ;
}

/* 74 4a: 0111 0100 0100 1010 xxxx xxxx */
void op_ONI_B_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( B & imm );
	SKIP_NZ;
}

/* 74 4b: 0111 0100 0100 1011 xxxx xxxx */
void op_ONI_C_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( C & imm );
	SKIP_NZ;
}

/* 74 4c: 0111 0100 0100 1100 xxxx xxxx */
void op_ONI_D_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( D & imm );
	SKIP_NZ;
}

/* 74 4d: 0111 0100 0100 1101 xxxx xxxx */
void op_ONI_E_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( E & imm );
	SKIP_NZ;
}

/* 74 4e: 0111 0100 0100 1110 xxxx xxxx */
void op_ONI_H_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( H & imm );
	SKIP_NZ;
}

/* 74 4f: 0111 0100 0100 1111 xxxx xxxx */
void op_ONI_L_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( L & imm );
	SKIP_NZ;
}

/* 74 50: 0111 0100 0101 0000 xxxx xxxx */
void op_ACI_V_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = V + imm + (PSW & CY);
	ZHC_ADD( tmp, V, (PSW & CY) );
	V = tmp;
}

/* 74 51: 0111 0100 0101 0001 xxxx xxxx */
void op_ACI_A_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = A + imm + (PSW & CY);
	ZHC_ADD( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 74 52: 0111 0100 0101 0010 xxxx xxxx */
void op_ACI_B_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = B + imm + (PSW & CY);
	ZHC_ADD( tmp, B, (PSW & CY) );
	B = tmp;
}

/* 74 53: 0111 0100 0101 0011 xxxx xxxx */
void op_ACI_C_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = C + imm + (PSW & CY);
	ZHC_ADD( tmp, C, (PSW & CY) );
	C = tmp;
}

/* 74 54: 0111 0100 0101 0100 xxxx xxxx */
void op_ACI_D_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = D + imm + (PSW & CY);
	ZHC_ADD( tmp, D, (PSW & CY) );
	D = tmp;
}

/* 74 55: 0111 0100 0101 0101 xxxx xxxx */
void op_ACI_E_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = E + imm + (PSW & CY);
	ZHC_ADD( tmp, E, (PSW & CY) );
	E = tmp;
}

/* 74 56: 0111 0100 0101 0110 xxxx xxxx */
void op_ACI_H_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = H + imm + (PSW & CY);
	ZHC_ADD( tmp, H, (PSW & CY) );
	H = tmp;
}

/* 74 57: 0111 0100 0101 0111 xxxx xxxx */
void op_ACI_L_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = L + imm + (PSW & CY);
	ZHC_ADD( tmp, L, (PSW & CY) );
	L = tmp;
}

/* 74 58: 0111 0100 0101 1000 xxxx xxxx */
void op_OFFI_V_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( V & imm );
	SKIP_Z;
}

/* 74 59: 0111 0100 0101 1001 xxxx xxxx */
void op_OFFI_A_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( A & imm );
	SKIP_Z;
}

/* 74 5a: 0111 0100 0101 1010 xxxx xxxx */
void op_OFFI_B_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( B & imm );
	SKIP_Z;
}

/* 74 5b: 0111 0100 0101 1011 xxxx xxxx */
void op_OFFI_C_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( C & imm );
	SKIP_Z;
}

/* 74 5c: 0111 0100 0101 1100 xxxx xxxx */
void op_OFFI_D_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( D & imm );
	SKIP_Z;
}

/* 74 5d: 0111 0100 0101 1101 xxxx xxxx */
void op_OFFI_E_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( E & imm );
	SKIP_Z;
}

/* 74 5e: 0111 0100 0101 1110 xxxx xxxx */
void op_OFFI_H_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( H & imm );
	SKIP_Z;
}

/* 74 5f: 0111 0100 0101 1111 xxxx xxxx */
void op_OFFI_L_xx(upd78c11_t *cpu)
{
	uint8_t imm;

	RDOPARG( imm );
	SET_Z( L & imm );
	SKIP_Z;
}

/* 74 60: 0111 0100 0110 0000 xxxx xxxx */
void op_SUI_V_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = V - imm;
	ZHC_SUB( tmp, V, 0 );
	V = tmp;
}

/* 74 61: 0111 0100 0110 0001 xxxx xxxx */
void op_SUI_A_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = A - imm;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
}

/* 74 62: 0111 0100 0110 0010 xxxx xxxx */
void op_SUI_B_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = B - imm;
	ZHC_SUB( tmp, B, 0 );
	B = tmp;
}

/* 74 63: 0111 0100 0110 0011 xxxx xxxx */
void op_SUI_C_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = C - imm;
	ZHC_SUB( tmp, C, 0 );
	C = tmp;
}

/* 74 64: 0111 0100 0110 0100 xxxx xxxx */
void op_SUI_D_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = D - imm;
	ZHC_SUB( tmp, D, 0 );
	D = tmp;
}

/* 74 65: 0111 0100 0110 0101 xxxx xxxx */
void op_SUI_E_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = E - imm;
	ZHC_SUB( tmp, E, 0 );
	E = tmp;
}

/* 74 66: 0111 0100 0110 0110 xxxx xxxx */
void op_SUI_H_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = H - imm;
	ZHC_SUB( tmp, H, 0 );
	H = tmp;
}

/* 74 67: 0111 0100 0110 0111 xxxx xxxx */
void op_SUI_L_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = L - imm;
	ZHC_SUB( tmp, L, 0 );
	L = tmp;
}

/* 74 68: 0111 0100 0110 1000 xxxx xxxx */
void op_NEI_V_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = V - imm;
	ZHC_SUB( tmp, V, 0 );
	SKIP_NZ;
}

/* 74 69: 0111 0100 0110 1001 xxxx xxxx */
void op_NEI_A_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = A - imm;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 74 6a: 0111 0100 0110 1010 xxxx xxxx */
void op_NEI_B_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = B - imm;
	ZHC_SUB( tmp, B, 0 );
	SKIP_NZ;
}

/* 74 6b: 0111 0100 0110 1011 xxxx xxxx */
void op_NEI_C_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = C - imm;
	ZHC_SUB( tmp, C, 0 );
	SKIP_NZ;
}

/* 74 6c: 0111 0100 0110 1100 xxxx xxxx */
void op_NEI_D_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = D - imm;
	ZHC_SUB( tmp, D, 0 );
	SKIP_NZ;
}

/* 74 6d: 0111 0100 0110 1101 xxxx xxxx */
void op_NEI_E_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = E - imm;
	ZHC_SUB( tmp, E, 0 );
	SKIP_NZ;
}

/* 74 6e: 0111 0100 0110 1110 xxxx xxxx */
void op_NEI_H_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = H - imm;
	ZHC_SUB( tmp, H, 0 );
	SKIP_NZ;
}

/* 74 6f: 0111 0100 0110 1111 xxxx xxxx */
void op_NEI_L_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = L - imm;
	ZHC_SUB( tmp, L, 0 );
	SKIP_NZ;
}

/* 74 70: 0111 0100 0111 0000 xxxx xxxx */
void op_SBI_V_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = V - imm - (PSW & CY);
	ZHC_SUB( tmp, V, (PSW & CY) );
	V = tmp;
}

/* 74 71: 0111 0100 0111 0001 xxxx xxxx */
void op_SBI_A_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = A - imm - (PSW & CY);
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 74 72: 0111 0100 0111 0010 xxxx xxxx */
void op_SBI_B_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = B - imm - (PSW & CY);
	ZHC_SUB( tmp, B, (PSW & CY) );
	B = tmp;
}

/* 74 73: 0111 0100 0111 0011 xxxx xxxx */
void op_SBI_C_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = C - imm - (PSW & CY);
	ZHC_SUB( tmp, C, (PSW & CY) );
	C = tmp;
}

/* 74 74: 0111 0100 0111 0100 xxxx xxxx */
void op_SBI_D_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = D - imm - (PSW & CY);
	ZHC_SUB( tmp, D, (PSW & CY) );
	D = tmp;
}

/* 74 75: 0111 0100 0111 0101 xxxx xxxx */
void op_SBI_E_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = E - imm - (PSW & CY);
	ZHC_SUB( tmp, E, (PSW & CY) );
	E = tmp;
}

/* 74 76: 0111 0100 0111 0110 xxxx xxxx */
void op_SBI_H_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = H - imm - (PSW & CY);
	ZHC_SUB( tmp, H, (PSW & CY) );
	H = tmp;
}

/* 74 77: 0111 0100 0111 0111 xxxx xxxx */
void op_SBI_L_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = L - imm - (PSW & CY);
	ZHC_SUB( tmp, L, (PSW & CY) );
	L = tmp;
}

/* 74 78: 0111 0100 0111 1000 xxxx xxxx */
void op_EQI_V_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = V - imm;
	ZHC_SUB( tmp, V, 0 );
	SKIP_Z;
}

/* 74 79: 0111 0100 0111 1001 xxxx xxxx */
void op_EQI_A_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = A - imm;
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 74 7a: 0111 0100 0111 1010 xxxx xxxx */
void op_EQI_B_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = B - imm;
	ZHC_SUB( tmp, B, 0 );
	SKIP_Z;
}

/* 74 7b: 0111 0100 0111 1011 xxxx xxxx */
void op_EQI_C_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = C - imm;
	ZHC_SUB( tmp, C, 0 );
	SKIP_Z;
}

/* 74 7c: 0111 0100 0111 1100 xxxx xxxx */
void op_EQI_D_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = D - imm;
	ZHC_SUB( tmp, D, 0 );
	SKIP_Z;
}

/* 74 7d: 0111 0100 0111 1101 xxxx xxxx */
void op_EQI_E_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = E - imm;
	ZHC_SUB( tmp, E, 0 );
	SKIP_Z;
}

/* 74 7e: 0111 0100 0111 1110 xxxx xxxx */
void op_EQI_H_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = H - imm;
	ZHC_SUB( tmp, H, 0 );
	SKIP_Z;
}

/* 74 7f: 0111 0100 0111 1111 xxxx xxxx */
void op_EQI_L_xx(upd78c11_t *cpu)
{
	uint8_t tmp, imm;

	RDOPARG( imm );
	tmp = L - imm;
	ZHC_SUB( tmp, L, 0 );
	SKIP_Z;
}

/* 74 88: 0111 0100 1000 1000 oooo oooo */
void op_ANAW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	RDOPARG( ea.b.l );

	A &= RM( ea.d );
	SET_Z(A);
}

/* 74 8d: 0111 0100 1000 1101 */
void op_DAN_EA_BC(upd78c11_t *cpu)
{
	EA &= BC;
	SET_Z(EA);
}

/* 74 8e: 0111 0100 1000 1110 */
void op_DAN_EA_DE(upd78c11_t *cpu)
{
	EA &= DE;
	SET_Z(EA);
}

/* 74 8f: 0111 0100 1000 1111 */
void op_DAN_EA_HL(upd78c11_t *cpu)
{
	EA &= HL;
	SET_Z(EA);
}

/* 74 90: 0111 0100 1001 0000 oooo oooo */
void op_XRAW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	RDOPARG( ea.b.l );

	A ^= RM( ea.d );
	SET_Z(A);
}

/* 74 95: 0111 0100 1001 0101 */
void op_DXR_EA_BC(upd78c11_t *cpu)
{
	EA ^= BC;
	SET_Z(EA);
}

/* 74 96: 0111 0100 1001 0110 */
void op_DXR_EA_DE(upd78c11_t *cpu)
{
	EA ^= DE;
	SET_Z(EA);
}

/* 74 97: 0111 0100 1001 0111 */
void op_DXR_EA_HL(upd78c11_t *cpu)
{
	EA ^= HL;
	SET_Z(EA);
}

/* 74 98: 0111 0100 1001 1000 oooo oooo */
void op_ORAW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	RDOPARG( ea.b.l );

	A |= RM( ea.d );
	SET_Z(A);
}

/* 74 9d: 0111 0100 1001 1101 */
void op_DOR_EA_BC(upd78c11_t *cpu)
{
	EA |= BC;
	SET_Z(EA);
}

/* 74 9e: 0111 0100 1001 1110 */
void op_DOR_EA_DE(upd78c11_t *cpu)
{
	EA |= DE;
	SET_Z(EA);
}

/* 74 9f: 0111 0100 1001 1111 */
void op_DOR_EA_HL(upd78c11_t *cpu)
{
	EA |= HL;
	SET_Z(EA);
}

/* 74 a0: 0111 0100 1010 0000 oooo oooo */
void op_ADDNCW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp;

	RDOPARG( ea.b.l );

	tmp = A + RM( ea.d );
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 74 a5: 0111 0100 1010 0101 */
void op_DADDNC_EA_BC(upd78c11_t *cpu)
{
	uint16_t tmp = EA + BC;

	ZHC_ADD( tmp, EA, 0 );
	EA = tmp;
	SKIP_NC;
}

/* 74 a6: 0111 0100 1010 0110 */
void op_DADDNC_EA_DE(upd78c11_t *cpu)
{
	uint16_t tmp = EA + DE;

	ZHC_ADD( tmp, EA, 0 );
	EA = tmp;
	SKIP_NC;
}

/* 74 a7: 0111 0100 1010 0111 */
void op_DADDNC_EA_HL(upd78c11_t *cpu)
{
	uint16_t tmp = EA + HL;

	ZHC_ADD( tmp, EA, 0 );
	EA = tmp;
	SKIP_NC;
}

/* 74 a8: 0111 0100 1010 1000 oooo oooo */
void op_GTAW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint16_t tmp;

	RDOPARG( ea.b.l );
	tmp = A - RM( ea.d ) - 1;
	ZHC_SUB( tmp, A, 0 );
	SKIP_NC;
}

/* 74 ad: 0111 0100 1010 1101 */
void op_DGT_EA_BC(upd78c11_t *cpu)
{
	uint32_t tmp = EA - BC - 1;
	ZHC_SUB( tmp, EA, 0 );
	SKIP_NC;
}

/* 74 ae: 0111 0100 1010 1110 */
void op_DGT_EA_DE(upd78c11_t *cpu)
{
	uint32_t tmp = EA - DE - 1;
	ZHC_SUB( tmp, EA, 0 );
	SKIP_NC;
}

/* 74 af: 0111 0100 1010 1111 */
void op_DGT_EA_HL(upd78c11_t *cpu)
{
	uint32_t tmp = EA - HL - 1;
	ZHC_SUB( tmp, EA, 0 );
	SKIP_NC;
}

/* 74 b0: 0111 0100 1011 0000 oooo oooo */
void op_SUBNBW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp;

	RDOPARG( ea.b.l );
	tmp = A - RM( ea.d );
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_NC;
}

/* 74 b5: 0111 0100 1011 0101 */
void op_DSUBNB_EA_BC(upd78c11_t *cpu)
{
	uint16_t tmp = EA - BC;
	ZHC_SUB( tmp, EA, 0 );
	EA = tmp;
	SKIP_NC;
}

/* 74 b6: 0111 0100 1011 0110 */
void op_DSUBNB_EA_DE(upd78c11_t *cpu)
{
	uint16_t tmp = EA - DE;
	ZHC_SUB( tmp, EA, 0 );
	EA = tmp;
	SKIP_NC;
}

/* 74 b7: 0111 0100 1011 0111 */
void op_DSUBNB_EA_HL(upd78c11_t *cpu)
{
	uint16_t tmp;

	tmp = EA - HL;
	ZHC_SUB( tmp, EA, 0 );
	EA = tmp;
	SKIP_NC;
}

/* 74 b8: 0111 0100 1011 1000 oooo oooo */
void op_LTAW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp;

	RDOPARG( ea.b.l );
	tmp = A - RM( ea.d );
	ZHC_SUB( tmp, A, 0 );
	SKIP_CY;
}

/* 74 bd: 0111 0100 1011 1101 */
void op_DLT_EA_BC(upd78c11_t *cpu)
{
	uint16_t tmp = EA - BC;
	ZHC_SUB( tmp, EA, 0 );
	SKIP_CY;
}

/* 74 be: 0111 0100 1011 1110 */
void op_DLT_EA_DE(upd78c11_t *cpu)
{
	uint16_t tmp = EA - DE;
	ZHC_SUB( tmp, EA, 0 );
	SKIP_CY;
}

/* 74 bf: 0111 0100 1011 1111 */
void op_DLT_EA_HL(upd78c11_t *cpu)
{
	uint16_t tmp = EA - HL;
	ZHC_SUB( tmp, EA, 0 );
	SKIP_CY;
}

/* 74 c0: 0111 0100 1100 0000 oooo oooo */
void op_ADDW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp;
	RDOPARG( ea.b.l );
	tmp = A + RM( ea.d );
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
}

/* 74 c5: 0111 0100 1100 0101 */
void op_DADD_EA_BC(upd78c11_t *cpu)
{
	uint16_t tmp = EA + BC;
	ZHC_ADD( tmp, EA, 0 );
	EA = tmp;
}

/* 74 c6: 0111 0100 1100 0110 */
void op_DADD_EA_DE(upd78c11_t *cpu)
{
	uint16_t tmp = EA + DE;
	ZHC_ADD( tmp, EA, 0 );
	EA = tmp;
}

/* 74 c7: 0111 0100 1100 0111 */
void op_DADD_EA_HL(upd78c11_t *cpu)
{
	uint16_t tmp = EA + HL;
	ZHC_ADD( tmp, EA, 0 );
	EA = tmp;
}

/* 74 c8: 0111 0100 1100 1000 oooo oooo */
void op_ONAW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	RDOPARG( ea.b.l );

	if (A & RM( ea.d ))
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 74 cd: 0111 0100 1100 1101 */
void op_DON_EA_BC(upd78c11_t *cpu)
{
	if (EA & BC)
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 74 ce: 0111 0100 1100 1110 */
void op_DON_EA_DE(upd78c11_t *cpu)
{
	if (EA & DE)
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 74 cf: 0111 0100 1100 1111 */
void op_DON_EA_HL(upd78c11_t *cpu)
{
	if (EA & HL)
		PSW = (PSW & ~Z) | SK;
	else
		PSW |= Z;
}

/* 74 d0: 0111 0100 1101 0000 oooo oooo */
void op_ADCW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp;

	RDOPARG( ea.b.l );
	tmp = A + RM( ea.d ) + (PSW & CY);
	ZHC_ADD( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 74 d5: 0111 0100 1101 0101 */
void op_DADC_EA_BC(upd78c11_t *cpu)
{
	uint16_t tmp = EA + BC + (PSW & CY);
	ZHC_ADD( tmp, EA, (PSW & CY) );
	EA = tmp;
}

/* 74 d6: 0111 0100 1101 0110 */
void op_DADC_EA_DE(upd78c11_t *cpu)
{
	uint16_t tmp = EA + DE + (PSW & CY);
	ZHC_ADD( tmp, EA, (PSW & CY) );
	EA = tmp;
}

/* 74 d7: 0111 0100 1101 0111 */
void op_DADC_EA_HL(upd78c11_t *cpu)
{
	uint16_t tmp = EA + HL + (PSW & CY);
	ZHC_ADD( tmp, EA, (PSW & CY) );
	EA = tmp;
}

/* 74 d8: 0111 0100 1101 1000 oooo oooo */
void op_OFFAW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	RDOPARG( ea.b.l );

	if ( A & RM( ea.d ) )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 74 dd: 0111 0100 1101 1101 */
void op_DOFF_EA_BC(upd78c11_t *cpu)
{
	if ( EA & BC )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 74 de: 0111 0100 1101 1110 */
void op_DOFF_EA_DE(upd78c11_t *cpu)
{
	if ( EA & DE )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 74 df: 0111 0100 1101 1111 */
void op_DOFF_EA_HL(upd78c11_t *cpu)
{
	if ( EA & HL )
		PSW &= ~Z;
	else
		PSW = PSW | Z | SK;
}

/* 74 e0: 0111 0100 1110 0000 oooo oooo */
void op_SUBW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp;

	RDOPARG( ea.b.l );
	tmp = A - RM( ea.d );
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
}

/* 74 e5: 0111 0100 1110 0101 */
void op_DSUB_EA_BC(upd78c11_t *cpu)
{
	uint16_t tmp = EA - BC;
	ZHC_SUB( tmp, EA, 0 );
	EA = tmp;
}

/* 74 e6: 0111 0100 1110 0110 */
void op_DSUB_EA_DE(upd78c11_t *cpu)
{
	uint16_t tmp = EA - DE;
	ZHC_SUB( tmp, EA, 0 );
	EA = tmp;
}

/* 74 e7: 0111 0100 1110 0111 */
void op_DSUB_EA_HL(upd78c11_t *cpu)
{
	uint16_t tmp = EA - HL;
	ZHC_SUB( tmp, EA, 0 );
	EA = tmp;
}

/* 74 e8: 0111 0100 1110 1000 oooo oooo */
void op_NEAW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp;

	RDOPARG( ea.b.l );
	tmp = A - RM( ea.d );
	ZHC_SUB( tmp, A, 0 );
	SKIP_NZ;
}

/* 74 ed: 0111 0100 1110 1101 */
void op_DNE_EA_BC(upd78c11_t *cpu)
{
	uint16_t tmp;

	tmp = EA - BC;
	ZHC_SUB( tmp, EA, 0 );
	SKIP_NZ;
}

/* 74 ee: 0111 0100 1110 1110 */
void op_DNE_EA_DE(upd78c11_t *cpu)
{
	uint16_t tmp;

	tmp = EA - DE;
	ZHC_SUB( tmp, EA, 0 );
	SKIP_NZ;
}

/* 74 ef: 0111 0100 1110 1111 */
void op_DNE_EA_HL(upd78c11_t *cpu)
{
	uint16_t tmp;

	tmp = EA - HL;
	ZHC_SUB( tmp, EA, 0 );
	SKIP_NZ;
}

/* 74 f0: 0111 0100 1111 0000 oooo oooo */
void op_SBBW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp;

	RDOPARG( ea.b.l );
	tmp = A - RM( ea.d ) - (PSW & CY);
	ZHC_SUB( tmp, A, (PSW & CY) );
	A = tmp;
}

/* 74 f5: 0111 0100 1111 0101 */
void op_DSBB_EA_BC(upd78c11_t *cpu)
{
	uint16_t tmp = EA - BC - (PSW & CY);
	ZHC_SUB( tmp, EA, (PSW & CY) );
	EA = tmp;
}

/* 74 f6: 0111 0100 1111 0110 */
void op_DSBB_EA_DE(upd78c11_t *cpu)
{
	uint16_t tmp = EA - DE - (PSW & CY);
	ZHC_SUB( tmp, EA, (PSW & CY) );
	EA = tmp;
}

/* 74 f7: 0111 0100 1111 0111 */
void op_DSBB_EA_HL(upd78c11_t *cpu)
{
	uint16_t tmp = EA - HL - (PSW & CY);
	ZHC_SUB( tmp, EA, (PSW & CY) );
	EA = tmp;
}

/* 74 f8: 0111 0100 1111 1000 oooo oooo */
void op_EQAW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp;

	RDOPARG( ea.b.l );
	tmp = A - RM( ea.d );
	ZHC_SUB( tmp, A, 0 );
	SKIP_Z;
}

/* 74 fd: 0111 0100 1111 1101 */
void op_DEQ_EA_BC(upd78c11_t *cpu)
{
	uint16_t tmp;

	tmp = EA - BC;
	ZHC_SUB( tmp, EA, 0 );
	SKIP_Z;
}

/* 74 fe: 0111 0100 1111 1110 */
void op_DEQ_EA_DE(upd78c11_t *cpu)
{
	uint16_t tmp;

	tmp = EA - DE;
	ZHC_SUB( tmp, EA, 0 );
	SKIP_Z;
}

/* 74 ff: 0111 0100 1111 1111 */
void op_DEQ_EA_HL(upd78c11_t *cpu)
{
	uint16_t tmp;

	tmp = EA - HL;
	ZHC_SUB( tmp, EA, 0 );
	SKIP_Z;
}

/************************************************
 * main opcodes
 ************************************************/

/* 00: 0000 0000 */
void op_NOP(upd78c11_t *cpu)
{
}

/* 01: 0000 0001 oooo oooo */
void op_LDAW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;

	RDOPARG( ea.b.l );

	A = RM( ea.d );
}

/* 02: 0000 0010 */
void op_INX_SP(upd78c11_t *cpu)
{
	SP++;
}

/* 03: 0000 0011 */
void op_DCX_SP(upd78c11_t *cpu)
{
	SP--;
}

/* 04: 0000 0100 llll llll hhhh hhhh */
void op_LXI_S_w(upd78c11_t *cpu)
{
	RDOPARG( SPL );
	RDOPARG( SPH );
}

/* 05: 0000 0101 oooo oooo xxxx xxxx */
void op_ANIW_wa_xx(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t m, imm;

	RDOPARG( ea.b.l );
	RDOPARG( imm );
	m = RM( ea.d );
	m &= imm;
	WM( ea.d, m );
	SET_Z(m);
}

/* 07: 0000 0111 xxxx xxxx */
/* ANI_A_xx already defined (long form) */

/* 08: 0000 1000 */
void op_MOV_A_EAH(upd78c11_t *cpu)
{
	A = EAH;
}

/* 09: 0000 1001 */
void op_MOV_A_EAL(upd78c11_t *cpu)
{
	A = EAL;
}

/* 0a: 0000 1010 */
void op_MOV_A_B(upd78c11_t *cpu)
{
	A = B;
}

/* 0b: 0000 1011 */
void op_MOV_A_C(upd78c11_t *cpu)
{
	A = C;
}

/* 0c: 0000 1100 */
void op_MOV_A_D(upd78c11_t *cpu)
{
	A = D;
}

/* 0d: 0000 1101 */
void op_MOV_A_E(upd78c11_t *cpu)
{
	A = E;
}

/* 0e: 0000 1110 */
void op_MOV_A_H(upd78c11_t *cpu)
{
	A = H;
}

/* 0f: 0000 1111 */
void op_MOV_A_L(upd78c11_t *cpu)
{
	A = L;
}

/* 10: 0001 0000 */
void op_EXA(upd78c11_t *cpu)
{
	uint16_t tmp;
	tmp = EA; EA = EA2; EA2 = tmp;
	tmp = VA; VA = VA2; VA2 = tmp;
}

/* 11: 0001 0001 */
void op_EXX(upd78c11_t *cpu)
{
	uint16_t tmp;
	tmp = BC; BC = BC2; BC2 = tmp;
	tmp = DE; DE = DE2; DE2 = tmp;
	tmp = HL; HL = HL2; HL2 = tmp;
}

/* 48 AD (7807 only) */
void op_EXR(upd78c11_t *cpu)
{
	uint16_t tmp;
	tmp = BC; BC = BC2; BC2 = tmp;
	tmp = DE; DE = DE2; DE2 = tmp;
	tmp = HL; HL = HL2; HL2 = tmp;
	tmp = EA; EA = EA2; EA2 = tmp;
	tmp = VA; VA = VA2; VA2 = tmp;
}

/* 12: 0001 0010 */
void op_INX_BC(upd78c11_t *cpu)
{
	BC++;
}

/* 13: 0001 0011 */
void op_DCX_BC(upd78c11_t *cpu)
{
	BC--;
}

/* 14: 0001 0100 llll llll hhhh hhhh */
void op_LXI_B_w(upd78c11_t *cpu)
{
	RDOPARG( C );
	RDOPARG( B );
}

/* 15: 0001 0101 oooo oooo xxxx xxxx */
void op_ORIW_wa_xx(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t m, imm;

	RDOPARG( ea.b.l );
	RDOPARG( imm );
	m = RM( ea.d );
	m |= imm;
	WM( ea.d, m );
	SET_Z(m);
}

/* 16: 0001 0110 xxxx xxxx */
/* XRI_A_xx already defined (long form) */

/* 17: 0001 0111 xxxx xxxx */
/* ORI_A_xx already defined (long form) */

/* 18: 0001 1000 */
void op_MOV_EAH_A(upd78c11_t *cpu)
{
	EAH = A;
}

/* 19: 0001 1001 */
void op_MOV_EAL_A(upd78c11_t *cpu)
{
	EAL = A;
}

/* 1a: 0001 1010 */
void op_MOV_B_A(upd78c11_t *cpu)
{
	B = A;
}

/* 1b: 0001 1011 */
void op_MOV_C_A(upd78c11_t *cpu)
{
	C = A;
}

/* 1c: 0001 1100 */
void op_MOV_D_A(upd78c11_t *cpu)
{
	D = A;
}

/* 1d: 0001 1101 */
void op_MOV_E_A(upd78c11_t *cpu)
{
	E = A;
}

/* 1e: 0001 1110 */
void op_MOV_H_A(upd78c11_t *cpu)
{
	H = A;
}

/* 1f: 0001 1111 */
void op_MOV_L_A(upd78c11_t *cpu)
{
	L = A;
}

/* 20: 0010 0000 oooo oooo */
void op_INRW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp, m;
	uint8_t old_cy = PSW & CY;

	RDOPARG( ea.b.l );
	m = RM( ea.d );
	tmp = m + 1;
	ZHC_ADD( tmp, m, 0 );
	WM( ea.d, tmp );
	SKIP_CY;
	PSW = ( PSW & ~CY ) | old_cy;
}

/* 21: 0010 0001 */
void op_JB(upd78c11_t *cpu)
{
	PC = BC;
}

/* 22: 0010 0010 */
void op_INX_DE(upd78c11_t *cpu)
{
	DE++;
}

/* 23: 0010 0011 */
void op_DCX_DE(upd78c11_t *cpu)
{
	DE--;
}

/* 24: 0010 0100 llll llll hhhh hhhh */
void op_LXI_D_w(upd78c11_t *cpu)
{
	RDOPARG( E );
	RDOPARG( D );
}

/* 25: 0010 0101 oooo oooo xxxx xxxx */
void op_GTIW_wa_xx(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t m, imm;
	uint16_t tmp;

	RDOPARG( ea.b.l );
	RDOPARG( imm );
	m = RM( ea.d );
	tmp = m - imm - 1;
	ZHC_SUB( tmp, m, 0 );
	SKIP_NC;
}

/* 26: 0010 0110 xxxx xxxx */
/* ADINC_A_xx already defined (long form) */

/* 27: 0010 0111 xxxx xxxx */
/* GTI_A_xx already defined (long form) */

/* 29: 0010 1001 */
void op_LDAX_B(upd78c11_t *cpu)
{
	A = RM( BC );
}

/* 2a: 0010 1010 */
void op_LDAX_D(upd78c11_t *cpu)
{
	A = RM( DE );
}

/* 2b: 0010 1011 */
void op_LDAX_H(upd78c11_t *cpu)
{
	A = RM( HL );
}

/* 2c: 0010 1100 */
void op_LDAX_Dp(upd78c11_t *cpu)
{
	A = RM( DE );
	DE++;
}

/* 2d: 0010 1101 dddd dddd */
void op_LDAX_Hp(upd78c11_t *cpu)
{
	A = RM( HL );
	HL++;
}

/* 2e: 0010 1110 dddd dddd */
void op_LDAX_Dm(upd78c11_t *cpu)
{
	A = RM( DE );
	DE--;
}

/* 2f: 0010 1111 dddd dddd */
void op_LDAX_Hm(upd78c11_t *cpu)
{
	A = RM( HL );
	HL--;
}

/* 30: 0011 0000 oooo oooo */
void op_DCRW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp, m;
	uint8_t old_cy = PSW & CY;

	RDOPARG( ea.b.l );
	m = RM( ea.d );
	tmp = m - 1;
	ZHC_SUB( tmp, m, 0 );
	WM( ea.d, tmp );
	SKIP_CY;
	PSW = ( PSW & ~CY ) | old_cy;
}

/* 31: 0011 0001 */
void op_BLOCK(upd78c11_t *cpu)
{
	WM( DE, RM( HL ) );
	DE++;
	HL++;
	C--;
	if (C == 0xff)
		PSW |= CY;
	else
	{
		PSW &= ~CY;
		PC--;
	}
}

/* 32: 0011 0010 */
void op_INX_HL(upd78c11_t *cpu)
{
	HL++;
}

/* 33: 0011 0011 */
void op_DCX_HL(upd78c11_t *cpu)
{
	HL--;
}

/* 34: 0011 0100 llll llll hhhh hhhh */
void op_LXI_H_w(upd78c11_t *cpu)
{
	if (PSW & L0) { /* overlay active? */
		PC+=2;
		return;
	}
	RDOPARG( L );
	RDOPARG( H );
	PSW |= L0;
}

/* 35: 0011 0101 oooo oooo xxxx xxxx */
void op_LTIW_wa_xx(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp, m, imm;

	RDOPARG( ea.b.l );
	RDOPARG( imm );
	m = RM( ea.d );
	tmp = m - imm;
	ZHC_SUB( tmp, m, 0 );
	SKIP_CY;
}

/* 36: 0011 0110 xxxx xxxx */
/* SUINB_A_xx already defined (long form) */

/* 37: 0011 0111 xxxx xxxx */
/* LTI_A_xx already defined (long form) */

/* 39: 0011 1001 */
void op_STAX_B(upd78c11_t *cpu)
{
	WM( BC, A );
}

/* 3a: 0011 1010 */
void op_STAX_D(upd78c11_t *cpu)
{
	WM( DE, A );
}

/* 3b: 0011 1011 */
void op_STAX_H(upd78c11_t *cpu)
{
	WM( HL, A );
}

/* 3c: 0011 1100 */
void op_STAX_Dp(upd78c11_t *cpu)
{
	WM( DE, A );
	DE++;
}

/* 3d: 0011 1101 */
void op_STAX_Hp(upd78c11_t *cpu)
{
	WM( HL, A );
	HL++;
}

/* 3e: 0011 1110 */
void op_STAX_Dm(upd78c11_t *cpu)
{
	WM( DE, A );
	DE--;
}

/* 3f: 0011 1111 */
void op_STAX_Hm(upd78c11_t *cpu)
{
	WM( HL, A );
	HL--;
}

/* 40: 0100 0000 llll llll hhhh hhhh */
void op_CALL_w(upd78c11_t *cpu)
{
	PAIR w;
	w.d = 0;

	RDOPARG( w.b.l );
	RDOPARG( w.b.h );

	SP--;
	WM( SPD, PCH );
	SP--;
	WM( SPD, PCL );

	PC = w.w.l;
}

/* 41: 0100 0001 */
void op_INR_A(upd78c11_t *cpu)
{
	uint8_t old_cy = PSW & CY;
	uint8_t tmp = A + 1;
	ZHC_ADD( tmp, A, 0 );
	A = tmp;
	SKIP_CY;
	PSW = ( PSW & ~CY ) | old_cy;
}

/* 42: 0100 0010 */
void op_INR_B(upd78c11_t *cpu)
{
	uint8_t old_cy = PSW & CY;
	uint8_t tmp = B + 1;
	ZHC_ADD( tmp, B, 0 );
	B = tmp;
	SKIP_CY;
	PSW = ( PSW & ~CY ) | old_cy;
}

/* 43: 0100 0011 */
void op_INR_C(upd78c11_t *cpu)
{
	uint8_t old_cy = PSW & CY;
	uint8_t tmp = C + 1;
	ZHC_ADD( tmp, C, 0 );
	C = tmp;
	SKIP_CY;
	PSW = ( PSW & ~CY ) | old_cy;
}

/* 44: 0100 0100 llll llll hhhh hhhh */
void op_LXI_EA_s(upd78c11_t *cpu)
{
	RDOPARG( EAL );
	RDOPARG( EAH );
}

/* 45: 0100 0101 oooo oooo xxxx xxxx */
void op_ONIW_wa_xx(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t imm;

	RDOPARG( ea.b.l );
	RDOPARG( imm );

	SET_Z( RM( ea.d ) & imm );
	SKIP_NZ;
}

/* 46: 0100 0110 xxxx xxxx */
/* ADI_A_xx already defined (long form) */

/* 47: 0100 0111 xxxx xxxx */
/* ONI_A_xx already defined (long form) */

/* 48: prefix */
void op_PRE_48(upd78c11_t *cpu)
{
	RDOP(OP2);
	cpu->icount -= g_op48[OP2].cycles;
	upd78c11_handle_timers(cpu, g_op48[OP2].cycles);
	g_op48[OP2].opfunc(cpu);
}

/* 49: 0100 1001 xxxx xxxx */
void op_MVIX_BC_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	WM( BC, imm );
}

/* 4a: 0100 1010 xxxx xxxx */
void op_MVIX_DE_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	WM( DE, imm );
}

/* 4b: 0100 1011 xxxx xxxx */
void op_MVIX_HL_xx(upd78c11_t *cpu)
{
	uint8_t imm;
	RDOPARG( imm );
	WM( HL, imm );
}

/* 4c: prefix */
void op_PRE_4C(upd78c11_t *cpu)
{
	RDOP(OP2);
	cpu->icount -= g_op4C[OP2].cycles;
	upd78c11_handle_timers(cpu, g_op4C[OP2].cycles);
	g_op4C[OP2].opfunc(cpu);
}

/* 4d: prefix */
void op_PRE_4D(upd78c11_t *cpu)
{
	RDOP(OP2);
	cpu->icount -= g_op4D[OP2].cycles;
	upd78c11_handle_timers(cpu, g_op4D[OP2].cycles);
	g_op4D[OP2].opfunc(cpu);
}

/* 4e: 0100 111d dddd dddd */
void op_JRE(upd78c11_t *cpu)
{
	uint8_t offs;
	RDOPARG( offs );
	if (OP & 0x01)
		PC -= 256 - offs;
	else
		PC += offs;
}

/* 50: 0101 0000 */
void op_EXH(upd78c11_t *cpu)
{
	uint16_t tmp;
	tmp = HL; HL = HL2; HL2 = tmp;
}

/* 51: 0101 0001 */
void op_DCR_A(upd78c11_t *cpu)
{
	uint8_t old_cy = PSW & CY;
	uint8_t tmp = A - 1;
	ZHC_SUB( tmp, A, 0 );
	A = tmp;
	SKIP_CY;
	PSW = ( PSW & ~CY ) | old_cy;
}

/* 52: 0101 0010 */
void op_DCR_B(upd78c11_t *cpu)
{
	uint8_t old_cy = PSW & CY;
	uint8_t tmp = B - 1;
	ZHC_SUB( tmp, B, 0 );
	B = tmp;
	SKIP_CY;
	PSW = ( PSW & ~CY ) | old_cy;
}

/* 53: 0101 0011 */
void op_DCR_C(upd78c11_t *cpu)
{
	uint8_t old_cy = PSW & CY;
	uint8_t tmp = C - 1;
	ZHC_SUB( tmp, C, 0 );
	C = tmp;
	SKIP_CY;
	PSW = ( PSW & ~CY ) | old_cy;
}

/* 54: 0101 0100 llll llll hhhh hhhh */
void op_JMP_w(upd78c11_t *cpu)
{
	PAIR w;
	w.d = 0;

	RDOPARG( w.b.l );
	RDOPARG( w.b.h );

	PC = w.w.l;
}

/* 55: 0101 0101 oooo oooo xxxx xxxx */
void op_OFFIW_wa_xx(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t imm;

	RDOPARG( ea.b.l );
	RDOPARG( imm );

	SET_Z( RM( ea.d ) & imm );
	SKIP_Z;
}

/* 56: 0101 0110 xxxx xxxx */
/* ACI_A_xx already defined (long form) */

/* 57: 0101 0111 xxxx xxxx */
/* OFFI_A_xx already defined (long form) */

/* 58: 0101 1000 oooo oooo (7810 only) */
void op_BIT_0_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;

	RDOPARG( ea.b.l );

	if (RM( ea.d ) & 0x01)
		PSW |= SK;
}

/* 59: 0101 1001 oooo oooo (7810 only) */
void op_BIT_1_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;

	RDOPARG( ea.b.l );

	if (RM( ea.d ) & 0x02)
		PSW |= SK;
}

/* 5a: 0101 1010 oooo oooo (7810 only) */
void op_BIT_2_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;

	RDOPARG( ea.b.l );

	if (RM( ea.d ) & 0x04)
		PSW |= SK;
}

/* 5b: 0101 1011 oooo oooo (7810 only) */
void op_BIT_3_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;

	RDOPARG( ea.b.l );

	if (RM( ea.d ) & 0x08)
		PSW |= SK;
}

/* 5c: 0101 1100 oooo oooo (7810 only) */
void op_BIT_4_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;

	RDOPARG( ea.b.l );

	if (RM( ea.d ) & 0x10)
		PSW |= SK;
}

/* 5d: 0101 1101 oooo oooo (7810 only) */
void op_BIT_5_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;

	RDOPARG( ea.b.l );

	if (RM( ea.d ) & 0x20)
		PSW |= SK;
}

/* 5e: 0101 1110 oooo oooo (7810 only) */
void op_BIT_6_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;

	RDOPARG( ea.b.l );

	if (RM( ea.d ) & 0x40)
		PSW |= SK;
}

/* 5f: 0101 1111 oooo oooo (7810 only) */
void op_BIT_7_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;

	RDOPARG( ea.b.l );

	if (RM( ea.d ) & 0x80)
		PSW |= SK;
}

/* 5d: 0101 1111 bbbb bbbb (7807 only) */
void op_SKN_bit(upd78c11_t *cpu)
{
	uint8_t imm;
	int val;

	RDOPARG( imm );

	switch( imm & 0x1f )
	{
		case 0x10:  /* PA */
			val = RP( UPD7810_PORTA );
			break;
		case 0x11:  /* PB */
			val = RP( UPD7810_PORTB );
			break;
		case 0x12:  /* PC */
			val = RP( UPD7810_PORTC );
			break;
		case 0x13:  /* PD */
			val = RP( UPD7810_PORTD );
			break;
		case 0x15:  /* PF */
			val = RP( UPD7810_PORTF );
			break;
		case 0x16:  /* MKH */
			val = MKH;
			break;
		case 0x17:  /* MKL */
			val = MKL;
			break;
		case 0x19:  /* SMH */
			val = SMH;
			break;
		case 0x1b:  /* EOM */
			val = EOM;
			break;
		case 0x1d:  /* TMM */
			val = TMM;
			break;
		case 0x1e:  /* PT */
			val = RP( UPD7807_PORTT );
			break;
		default:
			logerror("uPD7810 '%s': illegal opcode %02x %02x at PC:%04x\n", tag(), OP, imm, PC);
			val = 0;
			break;
	}

	if (~val & (1 << (imm >> 5)))
		PSW |= SK;
}

/* 58: 0101 1000 bbbb bbbb (7807 only) */
void op_SETB(upd78c11_t *cpu)
{
	uint8_t imm;
	int bit;

	RDOPARG( imm );
	bit = imm >> 5;

	switch( imm & 0x1f )
	{
		case 0x10:  /* PA */
			WP( UPD7810_PORTA, RP( UPD7810_PORTA ) | (1 << bit));
			break;
		case 0x11:  /* PB */
			WP( UPD7810_PORTB, RP( UPD7810_PORTB ) | (1 << bit));
			break;
		case 0x12:  /* PC */
			WP( UPD7810_PORTC, RP( UPD7810_PORTC ) | (1 << bit));
			break;
		case 0x13:  /* PD */
			WP( UPD7810_PORTD, RP( UPD7810_PORTD ) | (1 << bit));
			break;
		case 0x15:  /* PF */
			WP( UPD7810_PORTF, RP( UPD7810_PORTF ) | (1 << bit));
			break;
		case 0x16:  /* MKH */
			MKH |= (1 << bit);
			break;
		case 0x17:  /* MKL */
			MKL |= (1 << bit);
			break;
		case 0x19:  /* SMH */
			write_smh(SMH | (1 << bit));
			break;
		case 0x1b:  /* EOM */
			EOM |= (1 << bit);
			break;
		case 0x1d:  /* TMM */
			TMM |= (1 << bit);
			break;
//      case 0x1e:  /* PT */
//          PT is input only
//          break;
		default:
			logerror("uPD7810 '%s': illegal opcode %02x %02x at PC:%04x\n", tag(), OP, imm, PC);
			break;
	}
}

/* 5b: 0101 1011 bbbb bbbb (7807 only) */
void op_CLR(upd78c11_t *cpu)
{
	uint8_t imm;
	int bit;

	RDOPARG( imm );
	bit = imm >> 5;

	switch( imm & 0x1f )
	{
		case 0x10:  /* PA */
			WP( UPD7810_PORTA, RP( UPD7810_PORTA ) & ~(1 << bit));
			break;
		case 0x11:  /* PB */
			WP( UPD7810_PORTB, RP( UPD7810_PORTB ) & ~(1 << bit));
			break;
		case 0x12:  /* PC */
			WP( UPD7810_PORTC, RP( UPD7810_PORTC ) & ~(1 << bit));
			break;
		case 0x13:  /* PD */
			WP( UPD7810_PORTD, RP( UPD7810_PORTD ) & ~(1 << bit));
			break;
		case 0x15:  /* PF */
			WP( UPD7810_PORTF, RP( UPD7810_PORTF ) & ~(1 << bit));
			break;
		case 0x16:  /* MKH */
			MKH &= ~(1 << bit);
			break;
		case 0x17:  /* MKL */
			MKL &= ~(1 << bit);
			break;
		case 0x19:  /* SMH */
			write_smh(SMH & ~(1 << bit));
			break;
		case 0x1b:  /* EOM */
			EOM &= ~(1 << bit);
			break;
		case 0x1d:  /* TMM */
			TMM &= ~(1 << bit);
			break;
//      case 0x1e:  /* PT */
//          PT is input only
//          break;
		default:
			logerror("uPD7810 '%s': illegal opcode %02x %02x at PC:%04x\n", tag(), OP, imm, PC);
			break;
	}
}

/* 5d: 0101 1111 bbbb bbbb (7807 only) */
void op_SK_bit(upd78c11_t *cpu)
{
	uint8_t imm;
	int val;

	RDOPARG( imm );

	switch( imm & 0x1f )
	{
		case 0x10:  /* PA */
			val = RP( UPD7810_PORTA );
			break;
		case 0x11:  /* PB */
			val = RP( UPD7810_PORTB );
			break;
		case 0x12:  /* PC */
			val = RP( UPD7810_PORTC );
			break;
		case 0x13:  /* PD */
			val = RP( UPD7810_PORTD );
			break;
		case 0x15:  /* PF */
			val = RP( UPD7810_PORTF );
			break;
		case 0x16:  /* MKH */
			val = MKH;
			break;
		case 0x17:  /* MKL */
			val = MKL;
			break;
		case 0x19:  /* SMH */
			val = SMH;
			break;
		case 0x1b:  /* EOM */
			val = EOM;
			break;
		case 0x1d:  /* TMM */
			val = TMM;
			break;
		case 0x1e:  /* PT */
			val = RP( UPD7807_PORTT );
			break;
		default:
			logerror("uPD7810 '%s': illegal opcode %02x %02x at PC:%04x\n", tag(), OP, imm, PC);
			val = 0;
			break;
	}

	if (val & (1 << (imm >> 5)))
		PSW |= SK;
}

/* 60:*/
void op_PRE_60(upd78c11_t *cpu)
{
	RDOP(OP2);
	cpu->icount -= g_op60[OP2].cycles;
	upd78c11_handle_timers(cpu, g_op60[OP2].cycles);
	g_op60[OP2].opfunc(cpu);
}

/* 61: 0110 0001 */
void op_DAA(upd78c11_t *cpu)
{
	uint8_t l = A & 0x0f;
	uint8_t h = A >> 4;
	uint8_t adj = 0x00;
	uint8_t old_cy = PSW & CY;

	if (0 == (PSW & HC))
	{
		if (l < 10)
		{
			if (!(h < 10 && 0 == (PSW & CY)))
			adj = 0x60;
		}
		else
		{
			if (h < 9 && 0 == (PSW & CY))
				adj = 0x06;
			else
				adj = 0x66;
		}
	}
	else if (l < 3)
	{
		if (h < 10 && 0 == (PSW & CY))
			adj = 0x06;
		else
			adj = 0x66;
	}

	uint8_t tmp = A + adj;
	ZHC_ADD( tmp, A, PSW & CY );
	PSW |= old_cy;
	A = tmp;
}

/* 62: 0110 0010 */
void op_RETI(upd78c11_t *cpu)
{
	PCL = RM( SPD );
	SP++;
	PCH = RM( SPD );
	SP++;
	PSW = RM( SPD );
	SP++;
}

/* 63: 0110 0011 oooo oooo */
void op_STAW_wa(upd78c11_t *cpu)
{
	PAIR ea = m_va;

	RDOPARG( ea.b.l );

	WM( ea.d, A );
}

/* 64: prefix */
void op_PRE_64(upd78c11_t *cpu)
{
	RDOP(OP2);
	cpu->icount -= g_op64[OP2].cycles;
	upd78c11_handle_timers(cpu, g_op64[OP2].cycles);
	g_op64[OP2].opfunc(cpu);
}

/* 65: 0110 0101 oooo oooo xxxx xxxx */
void op_NEIW_wa_xx(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp, m, imm;

	RDOPARG( ea.b.l );
	RDOPARG( imm );
	m = RM( ea.d );
	tmp = m - imm;
	ZHC_SUB( tmp, m, 0 );
	SKIP_NZ;
}

/* 66: 0110 0110 xxxx xxxx */
/* SUI_A_xx already defined (long form) */

/* 67: 0110 0111 xxxx xxxx */
/* NEI_A_xx already defined (long form) */

/* 68: 0110 1000 xxxx xxxx */
void op_MVI_V_xx(upd78c11_t *cpu)
{
	RDOPARG( V );
}

/* 69: 0110 1001 xxxx xxxx */
void op_MVI_A_xx(upd78c11_t *cpu)
{
	if (PSW & L1) { /* overlay active? */
		PC++;
		return;     /* NOP */
	}
	RDOPARG( A );
	PSW |= L1;
}

/* 6a: 0110 1010 xxxx xxxx */
void op_MVI_B_xx(upd78c11_t *cpu)
{
	RDOPARG( B );
}

/* 6b: 0110 1011 xxxx xxxx */
void op_MVI_C_xx(upd78c11_t *cpu)
{
	RDOPARG( C );
}

/* 6c: 0110 1100 xxxx xxxx */
void op_MVI_D_xx(upd78c11_t *cpu)
{
	RDOPARG( D );
}

/* 6d: 0110 1101 xxxx xxxx */
void op_MVI_E_xx(upd78c11_t *cpu)
{
	RDOPARG( E );
}

/* 6e: 0110 1110 xxxx xxxx */
void op_MVI_H_xx(upd78c11_t *cpu)
{
	RDOPARG( H );
}

/* 6f: 0110 1111 xxxx xxxx */
void op_MVI_L_xx(upd78c11_t *cpu)
{
	if (PSW & L0) { /* overlay active? */
		PC++;
		return;     /* NOP */
	}
	RDOPARG( L );
	PSW |= L0;
}

/* 70: prefix */
void op_PRE_70(upd78c11_t *cpu)
{
	RDOP(OP2);
	cpu->icount -= g_op70[OP2].cycles;
	upd78c11_handle_timers(cpu, g_op70[OP2].cycles);
	g_op70[OP2].opfunc(cpu);
}

/* 71: 0111 0001 oooo oooo xxxx xxxx */
void op_MVIW_wa_xx(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t imm;

	RDOPARG( ea.b.l );
	RDOPARG( imm );

	WM( ea.d, imm );
}

/* 72: 0111 0010 */
void op_SOFTI(upd78c11_t *cpu)
{
	SP--;
	WM( SPD, PSW );
	SP--;
	WM( SPD, PCH );
	SP--;
	WM( SPD, PCL );

	PC = 0x0060;
}

/* 74: prefix */
void op_PRE_74(upd78c11_t *cpu)
{
	RDOP(OP2);
	cpu->icount -= g_op74[OP2].cycles;
	upd78c11_handle_timers(cpu, g_op74[OP2].cycles);
	g_op74[OP2].opfunc(cpu);
}

/* 75: 0111 0101 oooo oooo xxxx xxxx */
void op_EQIW_wa_xx(upd78c11_t *cpu)
{
	PAIR ea = m_va;
	uint8_t tmp, m, imm;

	RDOPARG( ea.b.l );
	RDOPARG( imm );
	m = RM( ea.d );
	tmp = m - imm;
	ZHC_SUB( tmp, m, 0 );
	SKIP_Z;
}

/* 76: 0111 0110 xxxx xxxx */
/* SBI_A_xx already defined (long form) */

/* 77: 0111 0111 xxxx xxxx */
/* EQI_A_xx already defined (long form) */

/* 78: 0111 1ddd dddd dddd */
void op_CALF(upd78c11_t *cpu)
{
	PAIR w;
	w.d = 0;

	RDOPARG( w.b.l );
	w.b.h = 0x08 + (OP & 0x07);

	SP--;
	WM( SPD, PCH );
	SP--;
	WM( SPD, PCL );

	PC = w.w.l;
}

/* 80: 100t tttt */
void op_CALT(upd78c11_t *cpu)
{
	PAIR w;
	w.d = 0;

	w.w.l = 0x80 + 2 * (OP & 0x1f);

	SP--;
	WM( SPD, PCH );
	SP--;
	WM( SPD, PCL );

	PCL=RM(w.w.l);
	PCH=RM(w.w.l+1);
}

/* a0: 1010 0000 */
void op_POP_VA(upd78c11_t *cpu)
{
	A = RM( SPD );
	SP++;
	V = RM( SPD );
	SP++;
}

/* a1: 1010 0001 */
void op_POP_BC(upd78c11_t *cpu)
{
	C = RM( SPD );
	SP++;
	B = RM( SPD );
	SP++;
}

/* a2: 1010 0010 */
void op_POP_DE(upd78c11_t *cpu)
{
	E = RM( SPD );
	SP++;
	D = RM( SPD );
	SP++;
}

/* a3: 1010 0011 */
void op_POP_HL(upd78c11_t *cpu)
{
	L = RM( SPD );
	SP++;
	H = RM( SPD );
	SP++;
}

/* a4: 1010 0100 */
void op_POP_EA(upd78c11_t *cpu)
{
	EAL = RM( SPD );
	SP++;
	EAH = RM( SPD );
	SP++;
}

/* a5: 1010 0101 */
void op_DMOV_EA_BC(upd78c11_t *cpu)
{
	EA = BC;
}

/* a6: 1010 0110 */
void op_DMOV_EA_DE(upd78c11_t *cpu)
{
	EA = DE;
}

/* a7: 1010 0111 */
void op_DMOV_EA_HL(upd78c11_t *cpu)
{
	EA = HL;
}

/* a8: 1010 1000 */
void op_INX_EA(upd78c11_t *cpu)
{
	EA++;
}

/* a9: 1010 1001 */
void op_DCX_EA(upd78c11_t *cpu)
{
	EA--;
}

/* aa: 1010 1010 */
void op_EI(upd78c11_t *cpu)
{
	cpu->iff_pending = 1;
}

/* ab: 1010 1011 dddd dddd */
void op_LDAX_D_xx(upd78c11_t *cpu)
{
	uint16_t ea;
	RDOPARG( ea );
	ea += DE;
	A = RM( ea );
}

/* ac: 1010 1100 */
void op_LDAX_H_A(upd78c11_t *cpu)
{
	uint16_t ea;
	ea = HL + A;
	A = RM( ea );
}

/* ad: 1010 1101 */
void op_LDAX_H_B(upd78c11_t *cpu)
{
	uint16_t ea;
	ea = HL + B;
	A = RM( ea );
}

/* ae: 1010 1110 */
void op_LDAX_H_EA(upd78c11_t *cpu)
{
	uint16_t ea;
	ea = HL + EA;
	A = RM( ea );
}

/* af: 1010 1111 dddd dddd */
void op_LDAX_H_xx(upd78c11_t *cpu)
{
	uint16_t ea;
	RDOPARG( ea );
	ea += HL;
	A = RM( ea );
}

/* b0: 1011 0000 */
void op_PUSH_VA(upd78c11_t *cpu)
{
	SP--;
	WM( SPD, V );
	SP--;
	WM( SPD, A );
}

/* b1: 1011 0001 */
void op_PUSH_BC(upd78c11_t *cpu)
{
	SP--;
	WM( SPD, B );
	SP--;
	WM( SPD, C );
}

/* b2: 1011 0010 */
void op_PUSH_DE(upd78c11_t *cpu)
{
	SP--;
	WM( SPD, D );
	SP--;
	WM( SPD, E );
}

/* b3: 1011 0011 */
void op_PUSH_HL(upd78c11_t *cpu)
{
	SP--;
	WM( SPD, H );
	SP--;
	WM( SPD, L );
}

/* b4: 1011 0100 */
void op_PUSH_EA(upd78c11_t *cpu)
{
	SP--;
	WM( SPD, EAH );
	SP--;
	WM( SPD, EAL );
}

/* b5: 1011 0101 */
void op_DMOV_BC_EA(upd78c11_t *cpu)
{
	BC = EA;
}

/* b6: 1011 0110 */
void op_DMOV_DE_EA(upd78c11_t *cpu)
{
	DE = EA;
}

/* b7: 1011 0111 */
void op_DMOV_HL_EA(upd78c11_t *cpu)
{
	HL = EA;
}

/* b8: 1011 1000 */
void op_RET(upd78c11_t *cpu)
{
	PCL = RM( SPD );
	SP++;
	PCH = RM( SPD );
	SP++;
}

/* b9: 1011 1001 */
void op_RETS(upd78c11_t *cpu)
{
	PCL = RM( SPD );
	SP++;
	PCH = RM( SPD );
	SP++;
	PSW|=SK;    /* skip one instruction */
}

/* ba: 1011 1010 */
void op_DI(upd78c11_t *cpu)
{
	IFF = cpu->iff_pending = 0;
}

/* bb: 1011 1011 dddd dddd */
void op_STAX_D_xx(upd78c11_t *cpu)
{
	uint16_t ea;
	RDOPARG(ea);
	ea += DE;
	WM( ea, A );
}

/* bc: 1011 1100 */
void op_STAX_H_A(upd78c11_t *cpu)
{
	uint16_t ea = A;
	ea += HL;
	WM( ea, A );
}

/* bd: 1011 1101 */
void op_STAX_H_B(upd78c11_t *cpu)
{
	uint16_t ea = B;
	ea += HL;
	WM( ea, A );
}

/* be: 1011 1110 */
void op_STAX_H_EA(upd78c11_t *cpu)
{
	uint16_t ea = EA;
	ea += HL;
	WM( ea, A );
}

/* bf: 1011 1111 dddd dddd */
void op_STAX_H_xx(upd78c11_t *cpu)
{
	uint16_t ea;
	RDOPARG( ea );
	ea += HL;
	WM( ea, A );
}

/* c0: 11dd dddd */
void op_JR(upd78c11_t *cpu)
{
	int8_t offs = (int8_t)(OP << 2) >> 2;
	PC += offs;
}

/*********************/
/*                   */
/* 7801 instructions */
/*                   */
/*********************/

void op_CALT_7801(upd78c11_t *cpu)
{
	PAIR w;
	w.d = 0;

	w.w.l = 0x80 + 2 * (OP & 0x3f);

	SP--;
	WM( SPD, PCH );
	SP--;
	WM( SPD, PCL );

	PCL=RM(w.w.l);
	PCH=RM(w.w.l+1);
}

void op_IN(upd78c11_t *cpu)
{
	PAIR ea;
	ea.b.h = B;
	ea.b.l = OP2;

	A = cpu->read_byte(cpu->user_data, ea.w.l);
}

void op_OUT(upd78c11_t *cpu)
{
	PAIR ea;
	ea.b.h = B;
	ea.b.l = OP2;

	cpu->write_byte(cpu->user_data, ea.w.l, A);
}

void op_MOV_A_S(upd78c11_t *cpu)
{
	logerror("unimplemented instruction: MOV_A_S\n");
}

void op_MOV_S_A(upd78c11_t *cpu)
{
	logerror("unimplemented instruction: MOV_A_S\n");
}

void op_PEN(upd78c11_t *cpu)
{
	logerror("unimplemented instruction: PEN\n");
}

void op_PER(upd78c11_t *cpu)
{
	logerror("unimplemented instruction: PER\n");
}

void op_PEX(upd78c11_t *cpu)
{
	logerror("unimplemented instruction: PEX\n");
}

void op_SIO(upd78c11_t *cpu)
{
	logerror("unimplemented instruction: SIO\n");
}

void op_SKIT_F0(upd78c11_t *cpu)
{
	if (IRR & INTF0)
		PSW |= SK;
}

void op_SKNIT_F0(upd78c11_t *cpu)
{
	if (0 == (IRR & INTF0))
		PSW |= SK;
}

void op_STM(upd78c11_t *cpu)
{
	m_ovc0 = ( ( TMM & 0x04 ) ? 16 * 8 : 8 ) * TM0;
}

void op_STM_7801(upd78c11_t *cpu)
{
	/* Set the timer flip/flop */
	upd7810_to_output_change(1);

	/* Reload the timer */
	m_ovc0 = 8 * ( TM0 + ( ( TM1 & 0x0f ) << 8 ) );
}

void op_MOV_MC_A_7801(upd78c11_t *cpu)
{
	/* On the 7801 the mode C bits function as follows: */
	/*       Cn=1   Cn=0         */
	/* PC0  Input   Output       */
	/* PC1  Input   Output       */
	/* PC2  Input   -SCS Input   */
	/* PC3  Output  SAK Output   */
	/* PC4  Output  To Output    */
	/* PC5  Output  IO/-M Output */
	/* PC6  Output  HLDA Output  */
	/* PC7  Input   HOLD Input   */
	if (MC == A)
		return;
	MC = A;
	WP(UPD7810_PORTC, m_pc_out);
}
