/**
 * @file upd78c11.c
 * @brief Standalone NEC uPD78C11 CPU core execution, timers, and interrupts.
 */

#include "upd78c11_internal.h"
#include "upd78c11_ops.h"

#include <string.h>

/* Interrupt Request Register (IRR) flag masks */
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

/* Interrupt Test Flag (ITF) masks */
#define INTOV_FLAG 0x0001

/* -------------------------------------------------------------------------
 * Initialization and reset
 * ------------------------------------------------------------------------- */

void upd78c11_init(
    upd78c11_t *cpu,
    void *user_data,
    upd_read_byte_fn read_function,
    upd_write_byte_fn write_function,
    upd_read_port_fn read_port_function,
    upd_write_port_fn write_port_function
)
{
    if (!cpu) {
        return;
    }

    memset(
        cpu,
        0,
        sizeof(upd78c11_t)
    );

    cpu->user_data =
        user_data;

    cpu->read_byte =
        read_function;

    cpu->write_byte =
        write_function;

    cpu->read_port =
        read_port_function;

    cpu->write_port =
        write_port_function;

    upd78c11_reset(cpu);
}

void upd78c11_reset(
    upd78c11_t *cpu
)
{
    if (!cpu) {
        return;
    }

    cpu->ppc.d = 0;
    cpu->pc.d = 0;
    cpu->sp.d = 0;

    cpu->op = 0;
    cpu->op2 = 0;

    cpu->iff = 0;
    cpu->iff_pending = 0;
    cpu->psw = 0;

    cpu->ea.d = 0;
    cpu->va.d = 0;
    cpu->bc.d = 0;
    cpu->de.d = 0;
    cpu->hl.d = 0;

    cpu->ea2.d = 0;
    cpu->va2.d = 0;
    cpu->bc2.d = 0;
    cpu->de2.d = 0;
    cpu->hl2.d = 0;

    cpu->cnt.d = 0;
    cpu->tm.d = 0;
    cpu->ecnt.d = 0;
    cpu->etm.d = 0;

    /*
     * Port direction defaults.
     *
     * A set mode bit configures the corresponding port pin as an input.
     */
    cpu->ma = 0xFF;
    cpu->mb = 0xFF;
    cpu->mcc = 0x00;
    cpu->mc = 0xFF;
    cpu->mm = 0x08;
    cpu->mf = 0xFF;

    cpu->tmm = 0xFF;
    cpu->etmm = 0xFF;
    cpu->eom = 0x00;

    /*
     * Mask all maskable interrupts at reset.
     */
    cpu->mkl = 0xFF;
    cpu->mkh = 0xFF;

    cpu->pa_in = 0xFF;
    cpu->pb_in = 0xFF;
    cpu->pc_in = 0xFF;
    cpu->pd_in = 0xFF;
    cpu->pf_in = 0xFF;

    cpu->pa_out = 0x00;
    cpu->pb_out = 0x00;
    cpu->pc_out = 0x00;
    cpu->pd_out = 0x00;
    cpu->pf_out = 0x00;
    cpu->to = 0;

    cpu->irr = 0;
    cpu->itf = 0;

    cpu->nmi = 0;
    cpu->int1 = 0;
    cpu->int2 = 0;

    cpu->halt = 0;

    cpu->ovc0 = 0;
    cpu->ovc1 = 0;
    cpu->ovce = 0;
    cpu->ovcf = 0;

    cpu->icount = 0;
    cpu->total_cycles = 0;
	
	cpu->debug_timer0_matches = 0;
	cpu->debug_timer1_matches = 0;
	cpu->debug_to_toggles = 0;
}

/* -------------------------------------------------------------------------
 * Port C timer-output routing
 * ------------------------------------------------------------------------- */

static uint8_t upd78c11_effective_portc(const upd78c11_t *cpu)
{
    uint8_t data = cpu->pc_out;

    if (cpu->mcc & 0x10u) {
        data = (uint8_t)((data & (uint8_t)~0x10u) |
                         (cpu->to ? 0x10u : 0x00u));
    }

    return data;
}

static void upd78c11_notify_portc(upd78c11_t *cpu)
{
    if (cpu && cpu->write_port) {
        cpu->write_port(cpu->user_data, UPD7810_PORTC,
                        upd78c11_effective_portc(cpu));
    }
}

void upd78c11_internal_to_output_change(upd78c11_t *cpu, uint8_t state)
{
    if (!cpu) {
        return;
    }

    state = state ? 1u : 0u;
    if (state == cpu->to) {
        return;
    }

	cpu->debug_to_toggles++;

    cpu->to = state;
    if (cpu->mcc & 0x10u) {
        upd78c11_notify_portc(cpu);
    }
}

/* -------------------------------------------------------------------------
 * Port access
 * ------------------------------------------------------------------------- */

uint8_t upd78c11_internal_read_port(
    upd78c11_t *cpu,
    uint8_t port
)
{
    if (!cpu) {
        return 0xFF;
    }

    switch (port) {
        case UPD7810_PORTA:
            if (cpu->ma &&
                cpu->read_port) {
                cpu->pa_in =
                    cpu->read_port(
                        cpu->user_data,
                        UPD7810_PORTA
                    );
            }

            return
                (uint8_t)(
                    (cpu->pa_in & cpu->ma) |
                    (cpu->pa_out &
                     (uint8_t)(~cpu->ma))
                );

        case UPD7810_PORTB:
            if (cpu->mb &&
                cpu->read_port) {
                cpu->pb_in =
                    cpu->read_port(
                        cpu->user_data,
                        UPD7810_PORTB
                    );
            }

            return
                (uint8_t)(
                    (cpu->pb_in & cpu->mb) |
                    (cpu->pb_out &
                     (uint8_t)(~cpu->mb))
                );

        case UPD7810_PORTC:
            if (cpu->mc &&
                cpu->read_port) {
                cpu->pc_in =
                    cpu->read_port(
                        cpu->user_data,
                        UPD7810_PORTC
                    );
            }

            return upd78c11_effective_portc(cpu);

        case UPD7810_PORTD:
            return cpu->pd_out;

        case UPD7810_PORTF:
            return cpu->pf_out;

        default:
            return 0xFF;
    }
}

void upd78c11_internal_write_port(
    upd78c11_t *cpu,
    uint8_t port,
    uint8_t data
)
{
    if (!cpu) {
        return;
    }

    switch (port) {
        case UPD7810_PORTA:
            cpu->pa_out = data;

            if (cpu->write_port) {
                cpu->write_port(
                    cpu->user_data,
                    UPD7810_PORTA,
                    data
                );
            }
            break;

        case UPD7810_PORTB:
            cpu->pb_out = data;

            if (cpu->write_port) {
                cpu->write_port(
                    cpu->user_data,
                    UPD7810_PORTB,
                    data
                );
            }
            break;

        case UPD7810_PORTC:
            cpu->pc_out = data;
            upd78c11_notify_portc(cpu);
            break;

        case UPD7810_PORTD:
            cpu->pd_out = data;

            if (cpu->write_port) {
                cpu->write_port(
                    cpu->user_data,
                    UPD7810_PORTD,
                    data
                );
            }
            break;

        case UPD7810_PORTF:
            cpu->pf_out = data;

            if (cpu->write_port) {
                cpu->write_port(
                    cpu->user_data,
                    UPD7810_PORTF,
                    data
                );
            }
            break;

        default:
            break;
    }
}

/* -------------------------------------------------------------------------
 * Timer handling
 * ------------------------------------------------------------------------- */

static void handle_timer0(
    upd78c11_t *cpu,
    int cycles,
    int clock_divider
)
{
    if (!cpu ||
        cycles <= 0 ||
        clock_divider <= 0) {
        return;
    }

    OVC0 += cycles;

    while (OVC0 >= clock_divider) {
        OVC0 -= clock_divider;

        CNT0++;

        if (CNT0 == TM0) {
			cpu->debug_timer0_matches++;
            CNT0 = 0;
            IRR |= INTFT0;

            if ((TMM & 0x03) == 0x00) {
                upd7810_to_output_change(cpu->to ^ 1u);
            }

            /*
             * Timer 1 chained with Timer 0.
             */
            if ((TMM & 0xE0) == 0x60) {
                CNT1++;

                if (CNT1 == TM1) {
					cpu->debug_timer1_matches++;
                    CNT1 = 0;
                    IRR |= INTFT1;

                    if ((TMM & 0x03) == 0x01) {
                        upd7810_to_output_change(cpu->to ^ 1u);
                    }
                }
            }
        }
    }
}

static void handle_timer1(
    upd78c11_t *cpu,
    int cycles,
    int clock_divider
)
{
    if (!cpu ||
        cycles <= 0 ||
        clock_divider <= 0) {
        return;
    }

    OVC1 += cycles;

    while (OVC1 >= clock_divider) {
        OVC1 -= clock_divider;

        CNT1++;

        if (CNT1 == TM1) {
			cpu->debug_timer1_matches++;
            CNT1 = 0;
            IRR |= INTFT1;

            if ((TMM & 0x03) == 0x01) {
                upd7810_to_output_change(cpu->to ^ 1u);
            }
        }
    }
}

void upd78c11_handle_timers(
    upd78c11_t *cpu,
    int cycles
)
{
    if (!cpu ||
        cycles <= 0) {
        return;
    }

    /*
     * Timer 0.
     *
     * Preserve the original behavior. When reset is asserted, CNT0 is
     * cleared, but the prescaler remainder is retained.
     */
    if (TMM & 0x10) {
        CNT0 = 0;
    } else {
        switch (TMM & 0x0C) {
			case 0x00:
				handle_timer0(
					cpu,
					cycles,
					4
				);
				break;

			case 0x04:
				handle_timer0(
					cpu,
					cycles,
					128
				);
				break;


            default:
                /*
                 * External or unsupported clock source.
                 */
                break;
        }
    }

    /*
     * Timer 1.
     */
    if (TMM & 0x80) {
        CNT1 = 0;
    } else {
        switch (TMM & 0x60) {
			case 0x00:
				handle_timer1(
					cpu,
					cycles,
					4
				);
				break;

			case 0x20:
				handle_timer1(
					cpu,
					cycles,
					128
				);
				break;	

            case 0x60:
                /*
                 * Timer 1 is chained to Timer 0 and is advanced by
                 * handle_timer0().
                 */
                break;

            default:
                /*
                 * External or unsupported clock source.
                 */
                break;
        }
    }

    /*
     * 16-bit event/timer counter.
     */
    if ((ETMM & 0x0C) == 0x00) {
        ECNT = 0;
    } else if ((ETMM & 0x03) == 0x00) {
        OVCE += cycles;

        while (OVCE >= 4) {
            OVCE -= 4;
            ECNT++;

            if (ECNT == ETM0) {
                IRR |= INTFE0;
            }

            if (ECNT == ETM1) {
                IRR |= INTFE1;
            }

            if ((ETMM & 0x0C) == 0x04 &&
                ECNT == 0) {
                ITF |= INTOV_FLAG;
            } else if (
                (ETMM & 0x0C) == 0x0C &&
                ECNT == ETM1
            ) {
                ECNT = 0;
            }
        }
    }
}

/* -------------------------------------------------------------------------
 * Interrupt handling
 * ------------------------------------------------------------------------- */

void upd78c11_take_irq(
    upd78c11_t *cpu
)
{
    uint16_t vector = 0;
    uint16_t request_mask = 0;
    bool is_nmi = false;

    if (!cpu) {
        return;
    }

    /*
     * Interrupt priority sequence.
     *
     * Timer 0 and Timer 1 share vector 0x0008. Preserve the original
     * paired-request clearing behavior for this shared vector.
     */
    if (IRR & INTFNMI) {
        vector = 0x0004;
        request_mask = INTFNMI;
        is_nmi = true;
    } else if (
        (IRR & INTFT0) &&
        !(MKL & 0x02)
    ) {
        vector = 0x0008;

        if (MKL & 0x04) {
            request_mask = INTFT0;
        }
    } else if (
        (IRR & INTFT1) &&
        !(MKL & 0x04)
    ) {
        vector = 0x0008;

        if (MKL & 0x02) {
            request_mask = INTFT1;
        }
    } else if (
        (IRR & INTF1) &&
        !(MKL & 0x08)
    ) {
        vector = 0x0010;

        if (MKL & 0x10) {
            request_mask = INTF1;
        }
    } else if (
        (IRR & INTF2) &&
        !(MKL & 0x10)
    ) {
        vector = 0x0010;

        if (MKL & 0x08) {
            request_mask = INTF2;
        }
    } else if (
        (IRR & INTFE0) &&
        !(MKL & 0x20)
    ) {
        vector = 0x0018;

        if (MKL & 0x40) {
            request_mask = INTFE0;
        }
    } else if (
        (IRR & INTFE1) &&
        !(MKL & 0x40)
    ) {
        vector = 0x0018;

        if (MKL & 0x20) {
            request_mask = INTFE1;
        }
    } else if (
        (IRR & INTFEIN) &&
        !(MKL & 0x80)
    ) {
        vector = 0x0020;

        if (MKH & 0x01) {
            request_mask = INTFEIN;
        }
    } else if (
        (IRR & INTFAD) &&
        !(MKH & 0x01)
    ) {
        vector = 0x0020;

        if (MKL & 0x80) {
            request_mask = INTFAD;
        }
    }

    if (vector == 0) {
        return;
    }

    /*
     * Release halt on any non-masked interrupt even when IFF = 0,
     * matching MAME and NEC uPD78C11 hardware specification.
     */
    cpu->halt = 0;

    /*
     * Maskable interrupts require the global interrupt-enable flag.
     */
    if (!is_nmi && !IFF) {
        return;
    }

    /*
     * Push PSW and return PC.
     */
    SP--;
    WM(SP, PSW);

    SP--;
    WM(SP, PCH);

    SP--;
    WM(SP, PCL);

    IFF = 0;
    cpu->iff_pending = 0;

    /*
     * The paired interrupt logic above may deliberately leave
     * request_mask at zero when both sources sharing a vector are enabled.
     */
    IRR &= (uint16_t)(~request_mask);

    PSW &= (uint8_t)(~(SK | L0 | L1));

    PC = vector;
}

/* -------------------------------------------------------------------------
 * CPU execution
 * ------------------------------------------------------------------------- */

int upd78c11_execute(
    upd78c11_t *cpu,
    int cycles
)
{
    int initial_cycles;

    if (!cpu ||
        cycles <= 0 ||
        !cpu->read_byte ||
        !cpu->write_byte) {
        return 0;
    }

    cpu->icount = cycles;
    initial_cycles = cycles;

    do {
        int instruction_start_count;
        int consumed_cycles;
        int cc;

        /*
         * Halted cycles still advance timers and the continuous cycle
         * counter.
         */
        if (cpu->halt) {
            cpu->icount--;

            upd78c11_handle_timers(
                cpu,
                1
            );

            cpu->total_cycles++;

            upd78c11_take_irq(cpu);

            IFF =
                cpu->iff_pending;

            continue;
        }

        instruction_start_count =
            cpu->icount;

        PPC = PC;

        RDOP(OP);

        /*
         * Clear L0/L1 according to the opcode table's preservation mask.
         */
        PSW &=
            (uint8_t)(
                ~g_opXX_7810[OP].mask_l0_l1
            );

        /*
         * Skip the next instruction when SK is set, except SOFTI.
         */
        if ((PSW & SK) &&
            OP != 0x72) {
            if (g_opXX_7810[OP].cycles) {
                cc =
                    g_opXX_7810[OP].cycles_skip;

                PC +=
                    g_opXX_7810[OP].oplen -
                    1;
            } else {
                RDOP(OP2);

                switch (OP) {
                    case 0x48:
                        cc =
                            g_op48[OP2].cycles_skip;

                        PC +=
                            g_op48[OP2].oplen -
                            2;
                        break;

                    case 0x4C:
                        cc =
                            g_op4C[OP2].cycles_skip;

                        PC +=
                            g_op4C[OP2].oplen -
                            2;
                        break;

                    case 0x4D:
                        cc =
                            g_op4D[OP2].cycles_skip;

                        PC +=
                            g_op4D[OP2].oplen -
                            2;
                        break;

                    case 0x60:
                        cc =
                            g_op60[OP2].cycles_skip;

                        PC +=
                            g_op60[OP2].oplen -
                            2;
                        break;

                    case 0x64:
                        cc =
                            g_op64[OP2].cycles_skip;

                        PC +=
                            g_op64[OP2].oplen -
                            2;
                        break;

                    case 0x70:
                        cc =
                            g_op70[OP2].cycles_skip;

                        PC +=
                            g_op70[OP2].oplen -
                            2;
                        break;

                    case 0x74:
                        cc =
                            g_op74[OP2].cycles_skip;

                        PC +=
                            g_op74[OP2].oplen -
                            2;
                        break;

                    default:
                        cc = 4;
                        break;
                }
            }

            if (cc <= 0) {
                cc = 4;
            }

            PSW &=
                (uint8_t)(~SK);

            upd78c11_handle_timers(
                cpu,
                cc
            );

            cpu->icount -=
                cc;
        } else {
            cc =
                g_opXX_7810[OP].cycles;

            if (cc > 0) {
                upd78c11_handle_timers(
                    cpu,
                    cc
                );
            }

            if (g_opXX_7810[OP].opfunc) {
                g_opXX_7810[OP].opfunc(cpu);
            }

            /*
             * Prefix handlers account for their own cycle consumption by
             * modifying icount. Normal instructions are charged here.
             */
            if (cc > 0) {
                cpu->icount -=
                    cc;
            } else if (
                cpu->icount ==
                instruction_start_count
            ) {
                /*
                 * Prevent an unimplemented zero-cycle entry from locking
                 * the CPU executor.
                 */
                cpu->icount -= 4;

                upd78c11_handle_timers(
                    cpu,
                    4
                );
            }
        }

        consumed_cycles =
            instruction_start_count -
            cpu->icount;

        if (consumed_cycles <= 0) {
            consumed_cycles = 1;
        }

        /*
         * Preserve accurate continuous cycle accounting for the audio
         * timestamp without altering the instruction execution budget.
         */
        cpu->total_cycles +=
            (uint64_t)consumed_cycles;

        upd78c11_take_irq(cpu);

        IFF =
            cpu->iff_pending;
    } while (cpu->icount > 0);

    return
        initial_cycles -
        cpu->icount;
}

/* -------------------------------------------------------------------------
 * External interrupt lines
 * ------------------------------------------------------------------------- */

void upd78c11_set_nmi(
    upd78c11_t *cpu,
    int state
)
{
    if (!cpu) {
        return;
    }

    if (state) {
        IRR |= INTFNMI;
    } else {
        IRR &=
            (uint16_t)(~INTFNMI);
    }

    cpu->nmi =
        state ? 1 : 0;
}

void upd78c11_set_int1(
    upd78c11_t *cpu,
    int state
)
{
    if (!cpu) {
        return;
    }

    if (state &&
        !cpu->int1) {
        IRR |= INTF1;
    }

    cpu->int1 =
        state ? 1 : 0;
}

void upd78c11_set_int2(
    upd78c11_t *cpu,
    int state
)
{
    if (!cpu) {
        return;
    }

    if (state &&
        !cpu->int2) {
        IRR |= INTF2;
    }

    cpu->int2 =
        state ? 1 : 0;
}