/**
 * @file upd78c11_internal.h
 * @brief Internal macros and register accessors for NEC uPD78C11 CPU core.
 */

#ifndef UPD78C11_INTERNAL_H
#define UPD78C11_INTERNAL_H

#include "upd78c11.h"

typedef upd_pair_t PAIR;

#define m_va cpu->va
#define m_ovc0 cpu->ovc0
#define m_ovc1 cpu->ovc1
#define m_pc_out cpu->pc_out
#define m_pa_out cpu->pa_out
#define m_pb_out cpu->pb_out
#define m_pd_out cpu->pd_out
#define m_pf_out cpu->pf_out

#define INTFNMI 0x0001
#define INTFT0  0x0002
#define INTFT1  0x0004
#define INTF1   0x0008
#define INTF2   0x0010
#define INTFE0  0x0020
#define INTFE1  0x0040
#define INTFEIN 0x0080
#define INTFAD  0x0100
#define INTFSR  0x0200
#define INTFST  0x0400
#define INTER   0x0800
#define INTOV   0x1000
#define INTF0   0x2000

#define upd7810_to_output_change(state) upd78c11_internal_to_output_change(cpu, (uint8_t)((state) ? 1u : 0u))


/* Register access shortcuts */
#define PPC     cpu->ppc.w.l
#define PC      cpu->pc.w.l
#define PCL     cpu->pc.b.l
#define PCH     cpu->pc.b.h
#define PCD     cpu->pc.w.l
#define SP      cpu->sp.w.l
#define SPL     cpu->sp.b.l
#define SPH     cpu->sp.b.h
#define SPD     cpu->sp.w.l
#define PSW     cpu->psw
#define OP      cpu->op
#define OP2     cpu->op2
#define IFF     cpu->iff
#define EA      cpu->ea.w.l
#define EAL     cpu->ea.b.l
#define EAH     cpu->ea.b.h
#define VA      cpu->va.w.l
#define V       cpu->va.b.h
#define A       cpu->va.b.l
#define VAD     cpu->va.d
#define BC      cpu->bc.w.l
#define B       cpu->bc.b.h
#define C       cpu->bc.b.l
#define DE      cpu->de.w.l
#define D       cpu->de.b.h
#define E       cpu->de.b.l
#define HL      cpu->hl.w.l
#define H       cpu->hl.b.h
#define L       cpu->hl.b.l

#define EA2     cpu->ea2.w.l
#define VA2     cpu->va2.w.l
#define BC2     cpu->bc2.w.l
#define DE2     cpu->de2.w.l
#define HL2     cpu->hl2.w.l

#define OVC0    cpu->ovc0
#define OVC1    cpu->ovc1
#define OVCE    cpu->ovce
#define OVCF    cpu->ovcf

#define CNT0    cpu->cnt.b.l
#define CNT1    cpu->cnt.b.h
#define TM0     cpu->tm.b.l
#define TM1     cpu->tm.b.h
#define ECNT    cpu->ecnt.w.l
#define ECPT    cpu->ecnt.w.h
#define ETM0    cpu->etm.w.l
#define ETM1    cpu->etm.w.h

#define MA      cpu->ma
#define MB      cpu->mb
#define MCC     cpu->mcc
#define MC      cpu->mc
#define MM      cpu->mm
#define MF      cpu->mf
#define TMM     cpu->tmm
#define ETMM    cpu->etmm
#define EOM     cpu->eom
#define MKL     cpu->mkl
#define MKH     cpu->mkh

#define IRR     cpu->irr
#define ITF     cpu->itf

/* Flags alias */
#define CY      UPD_CY
#define F1      UPD_F1
#define L0      UPD_L0
#define L1      UPD_L1
#define HC      UPD_HC
#define SK      UPD_SK
#define Z       UPD_Z
#define F       UPD_F

/* Memory & bus operations */
#define RDOP(O)    O = cpu->read_byte(cpu->user_data, PCD); PC++
#define RDOPARG(A) A = cpu->read_byte(cpu->user_data, PCD); PC++
#define RM(addr)   cpu->read_byte(cpu->user_data, addr)
#define WM(addr,v) cpu->write_byte(cpu->user_data, addr, v)

#define RP(port)   upd78c11_internal_read_port(cpu, port)
#define WP(port,v) upd78c11_internal_write_port(cpu, port, v)

/* Flag arithmetic macros */
#define ZHC_ADD(after, before, carry) \
    if ((after) == 0) PSW |= Z; else PSW &= ~Z; \
    if ((after) == (before)) \
        PSW = (PSW & ~CY) | (carry); \
    else if ((after) < (before)) \
        PSW |= CY; \
    else \
        PSW &= ~CY; \
    if (((after) & 15) < ((before) & 15)) \
        PSW |= HC; \
    else \
        PSW &= ~HC;

#define ZHC_SUB(after, before, carry) \
    if ((after) == 0) PSW |= Z; else PSW &= ~Z; \
    if ((before) == (after)) \
        PSW = (PSW & ~CY) | (carry); \
    else if ((after) > (before)) \
        PSW |= CY; \
    else \
        PSW &= ~CY; \
    if (((after) & 15) > ((before) & 15)) \
        PSW |= HC; \
    else \
        PSW &= ~HC;

#define SKIP_CY     if (CY == (PSW & CY)) PSW |= SK
#define SKIP_NC     if (0 == (PSW & CY)) PSW |= SK
#define SKIP_Z      if (Z == (PSW & Z)) PSW |= SK
#define SKIP_NZ     if (0 == (PSW & Z)) PSW |= SK

#define SET_Z(n)    if (n) PSW &= ~Z; else PSW |= Z

/* Internal port helper prototypes */
uint8_t upd78c11_internal_read_port(upd78c11_t *cpu, uint8_t port);
void    upd78c11_internal_write_port(upd78c11_t *cpu, uint8_t port, uint8_t data);
void    upd78c11_handle_timers(upd78c11_t *cpu, int cycles);
void    upd78c11_take_irq(upd78c11_t *cpu);
void    upd78c11_internal_to_output_change(upd78c11_t *cpu, uint8_t state);

/* Prefix opcode tables declared in upd78c11_tbl.c */
extern const upd_opcode_t g_opXX_7810[256];
extern const upd_opcode_t g_op48[256];
extern const upd_opcode_t g_op4C[256];
extern const upd_opcode_t g_op4D[256];
extern const upd_opcode_t g_op60[256];
extern const upd_opcode_t g_op64[256];
extern const upd_opcode_t g_op70[256];
extern const upd_opcode_t g_op74[256];

#endif /* UPD78C11_INTERNAL_H */


#define ANM     cpu->anm
#define PANM    cpu->panm
#define SMH     cpu->smh
#define SML     cpu->sml
#define MT      cpu->mt
#define ZCM     cpu->zcm
#define CR      cpu->cr
#define RXB     cpu->rxb
#define TXB     cpu->txb

#define UPD7807_PORTT 5
#define write_smh(v) ((void)(v))
#define logerror(...) ((void)0)
#define tag() ""


#define m_nmi       cpu->nmi
#define CLEAR_LINE  0
#define ASSERT_LINE 1

#define INTAN4 0x0001
#define INTAN5 0x0002
#define INTAN6 0x0004
#define INTAN7 0x0008
#define INTSB  0x0010

#ifndef BIT
#define BIT(val, bit) (((val) >> (bit)) & 1)
#endif

#define upd7810_write_EOM() ((void)0)
#define upd7810_write_TXB() ((void)0)

