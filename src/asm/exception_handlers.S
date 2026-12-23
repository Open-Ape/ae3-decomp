#include "asm.h"

/* The way into the exception handlers that a program can install, and the way back.

   The kernel jumps to the address that was installed for an exception with the CPU in exception mode and interrupts
   off. The registers still hold the values of the interrupted program, except k0 and k1, which belong to the kernel. A
   handler written in C cannot start like that. So there are two entry points, which save the registers, leave exception
   mode and call the handler on a stack of its own:

     _kTLBException  is for the TLB exceptions, 1 to 3: the program has used an address that the TLB, the table of its
                     memory pages, has no valid entry for, or has written to a page that is read-only. SetTLBHandler
                     installs it and puts the handler into tlbHandler. The handler is expected to remove the cause: when
                     it returns, the program goes on where it was interrupted, and the instruction that failed runs
                     again.
     _kDebugException   is for all exceptions but the interrupt, 1 to 13. SetDebugHandler installs it for one of them and
                     puts a handler into debugHandlers. This is for showing what went wrong, and the program does not go
                     on: the place where it was interrupted is given to the handler but not saved, and a handler that
                     returns runs into a `break`. The handler also gets the physical address of a bus error.

   The third function is the way back:

     _kExitTLBHandler   restores what _kTLBException has saved. InitTLBFunctions installs it as system call 0x54. A system
                     call takes the CPU back into the kernel's mode, which _kTLBException has left for the handler.

   The game calls neither SetTLBHandler nor SetDebugHandler. The code came with Sony's kernel library, and in this
   program it never runs.

   Each function starts on a cache line of its own (.align 6). */

/* Registers of the system control coprocessor (COP0). */
#define C0_BADVADDR $8                  /* the virtual address that caused an address or TLB exception */
#define C0_STATUS   $12
#define C0_CAUSE    $13
#define C0_EPC      $14                 /* where the program was interrupted; where eret goes */
#define C0_BADPADDR $23                 /* the physical address that caused a bus error */

#define STATUS_IE   0x01                /* interrupts are allowed */
#define STATUS_EXL  0x02                /* exception mode; eret clears it */
#define STATUS_KSU  0x18                /* the mode of the CPU outside of exception mode: 0 is the kernel's */
#define STATUS_USER 0x10                /* the mode of programs, in STATUS_KSU */

#define CAUSE_EXCCODE 0x7C              /* the number of the exception, from bit 2 on */

#define RETURN_FROM_TLB_EXCEPTION 0x54  /* the number of the system call that _kExitTLBHandler is installed as */

/* Where the registers are saved. Both entry points use the same place. */
#define SAVED_GPR   D_0076EC40          /* register n of 32 at n * 16, with all 128 bits */
#define SAVED_HI    D_0076EE40
#define SAVED_HI1   D_0076EE48
#define SAVED_LO    D_0076EE50
#define SAVED_LO1   D_0076EE58
#define SAVED_SA    D_0076EE60
#define SAVED_EPC   D_0076EE68          /* not set by _kDebugException */

/* The stack of the handlers grows down from the saved registers. Nothing else is known to use the 4 KB below them. */
#define HANDLER_STACK SAVED_GPR

#define tlbHandler      D_006A1B70
#define debugHandlers   D_006A1B78      /* one for each exception number */

/* Saves (`op` is sq) or restores (lq) the general registers in the block that k0 points to: all but zero, k0 and k1. */
    .macro  each_register op
    .irp    n, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 28, 29, 30, 31
    \op     $\n, \n * 16(k0)
    .endr
    .endm

/* Saves one of the special registers. `get` is the instruction that reads it. */
    .macro  save_special get, place
    \get    v0
    lui     at, %hi(\place)
    sd      v0, %lo(\place)(at)
    .endm

/* Restores one of the special registers. `set` is the instruction that writes it. */
    .macro  restore_special set, place
    lui     v0, %hi(\place)
    ld      v0, %lo(\place)(v0)
    \set    v0
    .endm

/* The beginning of both entry points: saves the registers and reads the first four arguments of the handler. */
    .macro  save_state
    la      k0, SAVED_GPR
    each_register sq
    save_special mfhi, SAVED_HI
    save_special mfhi1, SAVED_HI1
    save_special mflo, SAVED_LO
    save_special mflo1, SAVED_LO1
    save_special mfsa, SAVED_SA
    mfc0    a0, C0_STATUS
    mfc0    a1, C0_CAUSE
    mfc0    a2, C0_EPC
    mfc0    a3, C0_BADVADDR
    .endm

/* Leaves exception mode and goes on with the instruction behind the macro. eret clears STATUS_EXL and jumps to the
   address in EPC; the CPU is then in the mode of the interrupted program. Interrupts are switched off before that,
   because so far only exception mode has kept them away. sync.p makes sure that the value of an mtc0 is in effect. */
    .macro  leave_exception_mode
    la      at, 1f
    mtc0    at, C0_EPC
    sync.p
    mfc0    at, C0_STATUS
    li      v0, ~STATUS_IE
    and     at, at, v0
    mtc0    at, C0_STATUS
    sync.p
    eret
1:
    .endm

/* Entry point for the TLB exceptions.
   The handler: void handler(status, cause, epc, bad virtual address, saved registers). */
    .align 6
LEAF(_kTLBException)
    save_state
    la      t0, SAVED_GPR
    lui     at, %hi(SAVED_EPC)
    sw      a2, %lo(SAVED_EPC)(at)
    leave_exception_mode
    lui     at, %hi(tlbHandler)
    lw      at, %lo(tlbHandler)(at)
    lui     sp, %hi(HANDLER_STACK)
    jalr    at
     addiu  sp, sp, %lo(HANDLER_STACK)
    li      v1, -RETURN_FROM_TLB_EXCEPTION /* negative, as calls from interrupt handlers are */
    syscall                             /* does not come back here */
END(_kTLBException)

/* System call 0x54: restores the registers that _kTLBException has saved and continues the interrupted program. Status
   is not restored but set: the program is taken to have run in the mode of programs and with interrupts allowed. */
    .align 6
LEAF(_kExitTLBHandler)
    /* The kernel's mode, without exception mode and without interrupts. */
    mfc0    at, C0_STATUS
    li      k0, ~(STATUS_KSU | STATUS_EXL | STATUS_IE)
    and     at, at, k0
    mtc0    at, C0_STATUS
    sync.p

    lui     v0, %hi(SAVED_EPC)
    lw      v0, %lo(SAVED_EPC)(v0)
    mtc0    v0, C0_EPC
    sync.p
    restore_special mthi, SAVED_HI
    restore_special mthi1, SAVED_HI1
    restore_special mtlo, SAVED_LO
    restore_special mtlo1, SAVED_LO1
    restore_special mtsa, SAVED_SA
    sync.p
    la      k0, SAVED_GPR
    each_register lq

    /* Interrupts are allowed again, but exception mode keeps them away until eret ends it. */
    mfc0    k0, C0_STATUS
    ori     k0, k0, STATUS_USER | STATUS_EXL | STATUS_IE
    mtc0    k0, C0_STATUS
    sync.p
    eret
END(_kExitTLBHandler)

/* Entry point for the exceptions that a debug handler is installed for.
   The handler: void handler(status, cause, epc, bad virtual address, bad physical address, saved registers). It must
   not return. */
    .align 6
LEAF(_kDebugException)
    save_state
    mfc0    t0, C0_BADPADDR
    la      t1, SAVED_GPR
    leave_exception_mode
    andi    v0, a1, CAUSE_EXCCODE       /* the number is already times 4: the offset in the table */
    lui     at, %hi(debugHandlers)
    addu    at, at, v0
    lw      at, %lo(debugHandlers)(at)
    lui     sp, %hi(HANDLER_STACK)
    jalr    at
     addiu  sp, sp, %lo(HANDLER_STACK)
    break   1023, 1023                  /* reached only if the handler returns */
END(_kDebugException)
