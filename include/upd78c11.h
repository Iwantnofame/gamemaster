/**
 * @file upd78c11.h
 * @brief Standalone, portable NEC uPD78C11 CPU emulator core.
 *
 * Fully decoupled from MAME's C++ device framework for high performance
 * and zero dependencies on embedded Linux platforms (e.g. Miyoo Mini Plus).
 */

#ifndef UPD78C11_H
#define UPD78C11_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Register pair union for 8-bit / 16-bit register access */
typedef union {
    struct {
#if defined(LSB_FIRST) || !defined(MSB_FIRST)
        uint8_t l;
        uint8_t h;
#else
        uint8_t h;
        uint8_t l;
#endif
    } b;
    struct {
#if defined(LSB_FIRST) || !defined(MSB_FIRST)
        uint16_t l;
        uint16_t h;
#else
        uint16_t h;
        uint16_t l;
#endif
    } w;
    uint32_t d;
} upd_pair_t;

/* Status flags in PSW (Processor Status Word) */
#define UPD_CY   0x01   /* Carry */
#define UPD_F1   0x02   /* User flag 1 */
#define UPD_L0   0x04   /* Working register bank bit 0 */
#define UPD_L1   0x08   /* Working register bank bit 1 */
#define UPD_HC   0x10   /* Half carry / auxiliary carry */
#define UPD_SK   0x20   /* Skip condition met */
#define UPD_Z    0x40   /* Zero */
#define UPD_F    0x80   /* Flag bit / sign */

/* I/O Port numbers */
enum {
    UPD7810_PORTA = 0,
    UPD7810_PORTB = 1,
    UPD7810_PORTC = 2,
    UPD7810_PORTD = 3,
    UPD7810_PORTF = 4
};

/* Forward declaration */
typedef struct upd78c11_s upd78c11_t;

/* Memory and I/O callback signatures */
typedef uint8_t (*upd_read_byte_fn)(void *user, uint16_t addr);
typedef void    (*upd_write_byte_fn)(void *user, uint16_t addr, uint8_t data);
typedef uint8_t (*upd_read_port_fn)(void *user, uint8_t port);
typedef void    (*upd_write_port_fn)(void *user, uint8_t port, uint8_t data);

/* Instruction opcode table entry */
typedef struct {
    void (*opfunc)(upd78c11_t *cpu);
    uint8_t oplen;
    uint8_t cycles;
    uint8_t cycles_skip;
    uint8_t mask_l0_l1;
} upd_opcode_t;

/* uPD78C11 CPU state structure */
struct upd78c11_s {
    /* User context & bus callbacks */
    void *user_data;
    upd_read_byte_fn  read_byte;
    upd_write_byte_fn write_byte;
    upd_read_port_fn  read_port;
    upd_write_port_fn write_port;

    /* Registers */
    upd_pair_t pc;     /* Program Counter */
    upd_pair_t ppc;    /* Previous Program Counter */
    upd_pair_t sp;     /* Stack Pointer */
    upd_pair_t ea;     /* Extended Accumulator (EA) */
    upd_pair_t va;     /* Accumulator (A) + Vector Register (V) */
    upd_pair_t bc;     /* BC register pair */
    upd_pair_t de;     /* DE register pair */
    upd_pair_t hl;     /* HL register pair */

    /* Alternate register set */
    upd_pair_t ea2;
    upd_pair_t va2;
    upd_pair_t bc2;
    upd_pair_t de2;
    upd_pair_t hl2;

    uint8_t psw;          /* Processor Status Word */
    uint8_t op;           /* Current opcode */
    uint8_t op2;          /* Second opcode byte (for prefixed opcodes) */
    uint8_t iff;          /* Interrupt Enable flip-flop */
    uint8_t iff_pending;  /* Pending IFF */
    uint8_t halt;         /* CPU in halt state */

    /* Peripherals: Timers */
    upd_pair_t cnt;       /* 8-bit timer counter 0 (l) & 1 (h) */
    upd_pair_t tm;        /* 8-bit timer 0/1 comparator registers */
    upd_pair_t ecnt;      /* 16-bit event counter (l) / capture (h) */
    upd_pair_t etm;       /* 16-bit timer 0/1 comparators */
    uint8_t tmm;          /* Timer 0/1 mode control */
    uint8_t etmm;         /* 16-bit timer mode control */
    uint8_t eom;          /* 16-bit timer output control */

    int32_t ovc0;         /* Timer 0 prescaler counter */
    int32_t ovc1;         /* Timer 1 prescaler counter */
    int32_t ovce;         /* 16-bit timer prescaler counter */
    int32_t ovcf;         /* Fixed clock divider counter */

    /* Peripherals: I/O & Interrupt Registers */
    uint8_t ma;           /* Port A mode (1=input, 0=output) */
    uint8_t mb;           /* Port B mode */
    uint8_t mc;           /* Port C mode */
    uint8_t mcc;          /* Port C control/port select */
    uint8_t mm;           /* Memory mapping mode */
    uint8_t mf;           /* Port F mode */
    uint8_t mkl;          /* Interrupt mask low */
    uint8_t mkh;
    uint8_t anm;
    uint8_t panm;
    uint8_t smh;
    uint8_t sml;
    uint8_t mt;
    uint8_t zcm;
    uint8_t cr[4];
    uint8_t rxb;
    uint8_t txb;
    uint8_t to;           /* timer output flip-flop routed to PC4 */
          /* Interrupt mask high */
    uint16_t irr;         /* Interrupt request register */
    uint16_t itf;         /* Interrupt test flag register */

    uint8_t pa_in;        /* Port A-F latched values */
    uint8_t pb_in;
    uint8_t pc_in;
    uint8_t pd_in;
    uint8_t pf_in;

    uint8_t pa_out;
    uint8_t pb_out;
    uint8_t pc_out;
    uint8_t pd_out;
    uint8_t pf_out;

    int nmi;              /* NMI input state */
    int int1;             /* INT1 state */
    int int2;             /* INT2 state */

    int icount;           /* Remaining cycles in current execution slice */

	/* Timer diagnostics */
	uint64_t debug_timer0_matches;
	uint64_t debug_timer1_matches;
	uint64_t debug_to_toggles;

	uint64_t total_cycles;/* Cumulative cycle count */
};

/* Core lifecycle functions */
void upd78c11_init(upd78c11_t *cpu, void *user_data,
                   upd_read_byte_fn r_fn, upd_write_byte_fn w_fn,
                   upd_read_port_fn rp_fn, upd_write_port_fn wp_fn);

void upd78c11_reset(upd78c11_t *cpu);

/* Execute CPU for specified number of cycles. Returns actual cycles executed. */
int  upd78c11_execute(upd78c11_t *cpu, int cycles);

/* Set interrupt lines */
void upd78c11_set_nmi(upd78c11_t *cpu, int state);
void upd78c11_set_int1(upd78c11_t *cpu, int state);
void upd78c11_set_int2(upd78c11_t *cpu, int state);

#ifdef __cplusplus
}
#endif

#endif /* UPD78C11_H */
