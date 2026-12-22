#include "asm.h"

/* _init and _fini: what runs before main() and at exit(). The start-up code (crt0.S) calls the first one and registers
   the second one with atexit().

   In the original neither was written in one piece. The start-up files of GCC hold parts of them, in sections named
   .init and .fini, and the linker joins the parts: crti.o begins both functions, crtbegin.o and crtend.o add the calls,
   crtn.o ends both. The two macros are the parts of crti.o and crtn.o. */

/* The functions of GCC that do the work (its crtstuff.c). */
#define frame_dummy             func_001000A0
#define __do_global_ctors_aux   func_00428AB8
#define __do_global_dtors_aux   func_00100000

/* The stack frame only has to hold the return address. It is larger, most likely because this code of GCC is meant for
   all MIPS systems: on some of them a function may store its arguments in the frame of its caller. */
#define FRAME_SIZE  0x30
#define SAVED_RA    0x28

    .macro  begin_function
    daddiu  sp, sp, -FRAME_SIZE
    sd      ra, SAVED_RA(sp)
    .endm

    .macro  end_function
    ld      ra, SAVED_RA(sp)
    jr      ra
     daddiu sp, sp, FRAME_SIZE
    .endm

/* void _init(void): registers the tables for C++ exceptions (.eh_frame, which is empty in this program), then calls the
   constructors of the global objects. Their addresses are in .ctors; they are called from the last to the first. */
LEAF(func_00628210)
    begin_function
    jal     frame_dummy
     nop
    jal     __do_global_ctors_aux
     nop
    end_function
END(func_00628210)

/* void _fini(void): calls the destructors of the global objects, whose addresses are in .dtors, from the first to the
   last, and takes back the registration of the exception tables. */
LEAF(func_00628234)
    begin_function
    jal     __do_global_dtors_aux
     nop
    end_function
END(func_00628234)
