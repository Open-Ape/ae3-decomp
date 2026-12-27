/*
 * Starts the program again from the computer of the developers (see the header).
 */
#include "game/system/reboot.h"
#include "game/system/pad_input.h"
#include "game/system/region.h"

/* What FlushCache works on. */
enum {
    WRITEBACK_DCACHE = 0,
    INVALIDATE_ICACHE = 2
};

/* The two instructions of a function that does nothing. */
#define JR_RA 0x03E00008
#define NOP 0

extern "C" {
extern PadInputs pads_states;
extern const char *D_0063526C;  /* the first argument of the program */
extern u8 reboot_requested;
extern const char *reboot_path; /* "host0:./saru3.elf" */

/* The function of the kernel library that fills the table of memory pages. */
extern u32 InitTLB[];

void FlushCache(s32 operation);
s32 sceGsSyncPath(s32 mode, s32 timeout);
s32 EIntr();
s32 LoadExecPS2(const char *path, s32 count, const char **arguments);

void reboot_request()
{
    reboot_requested = true;
}

u8 reboot_isRequested()
{
    if (game_buildKind == 0) {
        s32 pressed = pads_states.second.pressed & PAD_SELECT;
        if (pressed)
            reboot_request();
    }
    return reboot_requested;
}

/* LoadExecPS2 calls TerminateLibrary and this InitTLB, which probably must not run again: its first two instructions are replaced by
 * an empty function. The new program gets the first argument of this one. */
void reboot_run()
{
    const char *arguments[1];
    InitTLB[0] = JR_RA;
    InitTLB[1] = NOP;
    FlushCache(WRITEBACK_DCACHE);
    FlushCache(INVALIDATE_ICACHE);
    sceGsSyncPath(0, 0);
    arguments[0] = D_0063526C;
    EIntr();
    LoadExecPS2(reboot_path, 1, arguments);
}
}
