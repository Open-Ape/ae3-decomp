#include "asm.h"

/* The start-up code, which runs before main(). `entry` is the entry point that the ELF header names. */

/* Filled in by the linker. The two sizes are symbols as well: the code loads them with lui and addiu, like an address,
   where one lui would do for a number like 0x60000. */
#define BSS_START   D_0072C600          /* start of .sbss; .bss follows it */
#define BSS_END     D_772910            /* end of .bss, the first byte behind the program */
#define GP_VALUE    D_00734070          /* .sdata + 0x7FF0: from there a 16-bit offset reaches all small data */
#define STACK       D_1FA0000           /* the last 384 KB of the 32 MB of main memory */
#define STACK_SIZE  D_60000
#define HEAP_SIZE   D_10000             /* 64 KB */
#define ARGUMENTS   D_0072D6C0          /* in .bss: argc, then argv[] */

/* Functions that are known by their address only. */
#define fill_stack  stackCheck_fill

/* Kernel calls: the number goes into v1, the arguments go into a0 to a3 and t0, the result comes back in v0. */
#define SETUP_THREAD 0x3C
#define SETUP_HEAP   0x3D
#define EXIT_THREAD  0x23

#define FCR31 $31                       /* control and status register of the FPU */

/* entry: takes nothing for granted. It clears the registers and the memory that has to start as zero, has the kernel
   set up a stack and a heap, starts the kernel library, runs the constructors of the global objects and calls
   main(argc, argv). The result of main() goes to exit(), so this code never returns. */
LEAF(entry)
    /* All 128 bits of the general registers. k0 and k1 are left out: they belong to the kernel. */
    .irp    reg, at, v0, v1, a0, a1, a2, a3, t0, t1, t2, t3, t4, t5, t6, t7
    padduw  \reg, zero, zero
    .endr
    .irp    reg, s0, s1, s2, s3, s4, s5, s6, s7, t8, t9, gp, sp, fp, ra
    padduw  \reg, zero, zero
    .endr
    mthi    zero                        /* HI and LO, also those of the second multiplier */
    mthi1   zero
    mtlo    zero
    mtlo1   zero
    mtsah   zero, 0                     /* the shift amount for qfsrv */

    /* The FPU: registers, accumulator (0 + 0) and status. An addition writes the status as well; most likely sync.p is
       there so that it is done before the status is cleared. */
    .irp    n, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15
    mtc1    zero, $f\n
    .endr
    .irp    n, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
    mtc1    zero, $f\n
    .endr
    adda.s  $f0, $f1
    sync.p
    ctc1    zero, FCR31

    /* Clear .sbss and .bss: bytes up to the first 16-byte boundary, then 16 bytes at a time up to the last one, then
       the bytes that are left. (In this program both ends lie on such a boundary, so only the second loop has work.)
       The extra nops make each loop eight instructions long, most likely because of a fault of the EE, which can leave
       a loop of six instructions or fewer too early; the assembler pads the short loops of compiled code too. */
    lui     v0, %hi(BSS_START)
    lui     v1, %hi(BSS_END)
    addiu   v0, v0, %lo(BSS_START)
    addiu   v1, v1, %lo(BSS_END)
clear_first_bytes:
    andi    a0, v0, 15
    beqz    a0, 1f
     nop
    sb      zero, 0(v0)
    addiu   v0, v0, 1
    nop
    j       clear_first_bytes
     nop
1:  li      a0, 0xFFFFFFF0
    and     a0, v1, a0
clear_quadwords:
    beq     v0, a0, clear_last_bytes
     nop
    sq      zero, 0(v0)
    addiu   v0, v0, 16
    nop
    nop
    j       clear_quadwords
     nop
clear_last_bytes:
    beq     v0, v1, 2f
     nop
    sb      zero, 0(v0)
    addiu   v0, v0, 1
    nop
    nop
    j       clear_last_bytes
     nop

    /* Not part of the usual start-up code: the game fills the stack with a pattern. Where the pattern is gone, the
       stack has been used. stackCheck_getUsedBytes measures how much that is, but nothing calls it in any of the three versions.
       The filling has to come before the stack is in use, and sp is still 0, so fill_stack must not need a stack. */
2:  jal     fill_stack
     nop

    /* sp = SetupThread(gp, stack, stack size, argument block, return address): makes this code the first thread. The
       kernel puts argc and argv[] into the argument block. */
    lui     a0, %hi(GP_VALUE)
    lui     a1, %hi(STACK)
    lui     a2, %hi(STACK_SIZE)
    lui     a3, %hi(ARGUMENTS)
    lui     t0, %hi(_root)
    addiu   a0, a0, %lo(GP_VALUE)
    addiu   a1, a1, %lo(STACK)
    addiu   a2, a2, %lo(STACK_SIZE)
    addiu   a3, a3, %lo(ARGUMENTS)
    addiu   t0, t0, %lo(_root)
    move    gp, a0
    li      v1, SETUP_THREAD
    syscall
    move    sp, v0

    /* SetupHeap(start, size): the heap of the C library, right behind the program. The game's own heap gets the memory
       between this one and the stack (heap_init). */
    lui     a0, %hi(BSS_END)
    lui     a1, %hi(HEAP_SIZE)
    addiu   a0, a0, %lo(BSS_END)
    addiu   a1, a1, %lo(HEAP_SIZE)
    li      v1, SETUP_HEAP
    syscall

    jal     _InitSys                    /* the kernel library: alarms, timers, threads, TLB */
     nop
    jal     FlushCache                  /* 0: write the data cache back to memory */
     move   a0, zero

    /* Constructors now, destructors at exit(). A program without _init or _fini would have 0 here (weak symbols). */
    la      s0, _init
    beqz    s0, 3f
     nop
    jalr    s0
     nop
3:  la      a0, _fini
    beqz    a0, 4f
     nop
    jal     atexit
     nop

4:  ei                                  /* allow interrupts */
    la      v0, ARGUMENTS
    lw      a0, 0(v0)                   /* argc */
    jal     main
     addiu  a1, v0, 4                   /* argv */
    j       exit
     move   a0, v0
END(entry)

/* The return address that SetupThread gives the first thread: ExitThread(), which ends the thread that calls it. There
   is no way back from that call, so nothing follows it. `entry` leaves through exit() and does not come here. */
LEAF(_root)
    li      v1, EXIT_THREAD
    syscall
END(_root)
