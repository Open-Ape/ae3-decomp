#include "asm.h"

/* int setjmp(jmp_buf env): saves the registers that a function has to keep for its caller, and returns 0.
   void longjmp(jmp_buf env, int value): restores them, so that the setjmp that saved them returns once more, with
   `value`, or with 1 if that is 0. In this program only Lua uses the two, for its errors (ldo.c).

   f20 to f23 are missing, although the compiled functions of this program keep them for their callers, like f24 to f31.
   So after a longjmp these four hold whatever they held when it was called. A likely reason: in the 64-bit calling
   convention of MIPS a function keeps only f24 to f31. */

/* The places in the buffer. The general registers are saved with all 128 bits. */
#define SAVED_S(n) ((n) * 0x10)          /* s0 to s7, then fp */
#define SAVED_F(n) (0x90 + (n) * 4)      /* f24 to f31 */
#define SAVED_SP 0xB0
#define SAVED_RA 0xC0

LEAF(setjmp)
    sq      s0, SAVED_S(0)(a0)
    sq      s1, SAVED_S(1)(a0)
    sq      s2, SAVED_S(2)(a0)
    sq      s3, SAVED_S(3)(a0)
    sq      s4, SAVED_S(4)(a0)
    sq      s5, SAVED_S(5)(a0)
    sq      s6, SAVED_S(6)(a0)
    sq      s7, SAVED_S(7)(a0)
    sq      fp, SAVED_S(8)(a0)
    swc1    $f24, SAVED_F(0)(a0)
    swc1    $f25, SAVED_F(1)(a0)
    swc1    $f26, SAVED_F(2)(a0)
    swc1    $f27, SAVED_F(3)(a0)
    swc1    $f28, SAVED_F(4)(a0)
    swc1    $f29, SAVED_F(5)(a0)
    swc1    $f30, SAVED_F(6)(a0)
    swc1    $f31, SAVED_F(7)(a0)
    sq      sp, SAVED_SP(a0)
    sq      ra, SAVED_RA(a0)
    move    v0, zero
    jr      ra
     nop
END(setjmp)

LEAF(longjmp)
    lq      s0, SAVED_S(0)(a0)
    lq      s1, SAVED_S(1)(a0)
    lq      s2, SAVED_S(2)(a0)
    lq      s3, SAVED_S(3)(a0)
    lq      s4, SAVED_S(4)(a0)
    lq      s5, SAVED_S(5)(a0)
    lq      s6, SAVED_S(6)(a0)
    lq      s7, SAVED_S(7)(a0)
    lq      fp, SAVED_S(8)(a0)
    lwc1    $f24, SAVED_F(0)(a0)
    lwc1    $f25, SAVED_F(1)(a0)
    lwc1    $f26, SAVED_F(2)(a0)
    lwc1    $f27, SAVED_F(3)(a0)
    lwc1    $f28, SAVED_F(4)(a0)
    lwc1    $f29, SAVED_F(5)(a0)
    lwc1    $f30, SAVED_F(6)(a0)
    lwc1    $f31, SAVED_F(7)(a0)
    lq      sp, SAVED_SP(a0)
    lq      ra, SAVED_RA(a0)
    bnez    a1, 1f
     nop
    li      a1, 1
1:  move    v0, a1
    jr      ra
     nop
END(longjmp)
