#include "common.h"

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x14];
    s32 unk44;
    s32 unk48;
} Ctx;

extern Ctx *renderContexts;
extern s32 main_state;
extern u8 preference_hideAll;
extern u8 preference_showAll;
extern u8 preference_show_pa;
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
extern u8 D_006CCA00[];
extern u8 D_006CCA08[];

s32 remoteConsole_updateGlobal(void);
s32 reboot_isRequested(void);
s32 profiler_mark(void *, u32);
void debug_printStatus(void);
s32 debugConsoles_get(void);
s32 DebugConsoles_update(s32);
s32 DebugConsoles_draw(s32, s32);
s32 debugMenu_get(void);
s32 DebugMenu_update(s32);
s32 DebugMenu_draw(s32, s32);
s32 profiler_draw(s32);
s32 debugText_get(void);
s32 DebugText_draw(s32, s32);
s32 DbgDraw_construct(void *);
s32 DbgDraw_drawAll(void *, s32);
s32 meshPrims_draw(s32);

/* Updates and draws all displays for the developers after the game itself, once per picture; also ends the main loop
 * when a reboot was requested. */
void debug_updateDisplays(void) {
    s32 x1, x2, x3, x4;
    s32 b;

    remoteConsole_updateGlobal();
    if (reboot_isRequested()) {
        main_state = 4;
    }
    profiler_mark(D_006CCA00, 0x800000FF);
    debug_printStatus();
    DebugConsoles_update(debugConsoles_get());
    x1 = renderContexts->unk44;
    DebugConsoles_draw(debugConsoles_get(), x1);
    DebugMenu_update(debugMenu_get());
    x2 = renderContexts->unk44;
    DebugMenu_draw(debugMenu_get(), x2);
    b = 0;
    if (preference_show_pa || preference_showAll) {
        b = !preference_hideAll;
    }
    if ((u8)b) {
        profiler_draw(renderContexts->unk44);
    }
    x3 = renderContexts->unk48;
    DebugText_draw(debugText_get(), x3);
    x4 = renderContexts->unk2C;
    if (D_0072C6C8 == 0) {
        DbgDraw_construct(D_0072C6E0);
        *(volatile s8 *)&D_0072C6C8 = 1;
    }
    DbgDraw_drawAll(D_0072C6E0, x4);
    meshPrims_draw(renderContexts->unk28);
    profiler_mark(D_006CCA08, 0x8000FF00);
}
