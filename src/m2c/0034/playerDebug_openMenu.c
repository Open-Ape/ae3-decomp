#include "common.h"
#include "m2c_macros.h"
f64 fptodp(f32);
M2C_UNK DebugMenu_onWindowClose();
M2C_UNK DebugMenu_push();
M2C_UNK DebugMenu_setTitle();
s32 debugMenu_get();
M2C_UNK _ZN14DebugMenuItemsC1Ev();
M2C_UNK DebugMenuItems_destruct();
M2C_UNK DebugMenuItems_add();
f32 angleOf(f32, f32);
M2C_UNK strcpy();
extern M2C_UNK playerDebugEndlessCostume;
extern M2C_UNK playerDebugR1R2;
extern M2C_UNK playerDebugStopClothes;
extern M2C_UNK playerDebugShortCostume;
extern void *playerDebug;
extern M2C_UNK DebugMenuItem_vtable;
extern M2C_UNK DebugMenuItemBool_vtable;
extern M2C_UNK DebugMenuItemChoice_vtable;
extern M2C_UNK DebugMenuAction_vtable;
extern M2C_UNK DebugMenuText_vtable;
extern M2C_UNK PlayerDebugMenu_vtable;
extern M2C_UNK D_007116C0;
extern M2C_UNK D_007116E8;
extern M2C_UNK D_00711700;
extern M2C_UNK D_00711710;
extern M2C_UNK D_00711720;
extern M2C_UNK D_00711738;
extern M2C_UNK D_00711750;
extern M2C_UNK D_00711758;

void playerDebug_openMenu(void) {
    u8 sp[0xD0];
    s32 temp_a0;

    typedef long long v2di __attribute__((vector_size(16)));
    s128 v = M2C_FIELD(M2C_FIELD(M2C_FIELD(playerDebug, void **, 0), void **, 0x40), s128 *, 0xE0), upper;
    union { s32 bits; f32 value; } lo, hi;
    /* matching device: take the low word of each 64-bit lane. */
    __asm__("sll %0,%1,0" : "=r"(lo.bits) : "r"(v));
    upper = (s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0);
    /* matching device: extract the upper pair with word sign extension. */
    __asm__("sll %0,%1,0" : "=r"(hi.bits) : "r"(upper));
    sprintf(sp, &D_007116C0, fptodp(angleOf(hi.value, lo.value) * 57.295776f));
    _ZN14DebugMenuItemsC1Ev(&M2C_FIELD(sp, M2C_UNK *, 0xC0));
    M2C_FIELD(sp, M2C_UNK **, 0x34) = &D_007116E8;
    M2C_FIELD(sp, M2C_UNK **, 0x30) = &DebugMenuItemChoice_vtable;
    DebugMenuItems_add(&M2C_FIELD(sp, M2C_UNK *, 0xC0), &M2C_FIELD(sp, M2C_UNK **, 0x30));
    M2C_FIELD(sp, M2C_UNK **, 0x30) = &DebugMenuItem_vtable;
    M2C_FIELD(sp, M2C_UNK **, 0x40) = &DebugMenuItemBool_vtable;
    M2C_FIELD(sp, M2C_UNK **, 0x44) = &D_00711700;
    M2C_FIELD(sp, M2C_UNK **, 0x48) = &playerDebugEndlessCostume;
    DebugMenuItems_add(&M2C_FIELD(sp, M2C_UNK *, 0xC0), &M2C_FIELD(sp, M2C_UNK **, 0x40));
    M2C_FIELD(sp, M2C_UNK **, 0x40) = &DebugMenuItem_vtable;
    M2C_FIELD(sp, M2C_UNK **, 0x50) = &DebugMenuItemBool_vtable;
    M2C_FIELD(sp, M2C_UNK **, 0x54) = &D_00711710;
    M2C_FIELD(sp, M2C_UNK **, 0x58) = &playerDebugShortCostume;
    DebugMenuItems_add(&M2C_FIELD(sp, M2C_UNK *, 0xC0), &M2C_FIELD(sp, M2C_UNK **, 0x50));
    M2C_FIELD(sp, M2C_UNK **, 0x50) = &DebugMenuItem_vtable;
    M2C_FIELD(sp, M2C_UNK **, 0x60) = &DebugMenuItemBool_vtable;
    M2C_FIELD(sp, M2C_UNK **, 0x64) = &D_00711720;
    M2C_FIELD(sp, M2C_UNK **, 0x68) = &playerDebugR1R2;
    DebugMenuItems_add(&M2C_FIELD(sp, M2C_UNK *, 0xC0), &M2C_FIELD(sp, M2C_UNK **, 0x60));
    M2C_FIELD(sp, M2C_UNK **, 0x70) = &DebugMenuItemBool_vtable;
    M2C_FIELD(sp, M2C_UNK **, 0x60) = &DebugMenuItem_vtable;
    M2C_FIELD(sp, M2C_UNK **, 0x74) = &D_00711738;
    M2C_FIELD(sp, M2C_UNK **, 0x78) = &playerDebugStopClothes;
    DebugMenuItems_add(&M2C_FIELD(sp, M2C_UNK *, 0xC0), &M2C_FIELD(sp, M2C_UNK **, 0x70));
    M2C_FIELD(sp, M2C_UNK **, 0x70) = &DebugMenuItem_vtable;
    M2C_FIELD(sp, M2C_UNK **, 0x84) = &D_00711750;
    M2C_FIELD(sp, M2C_UNK **, 0x80) = &DebugMenuText_vtable;
    strcpy(&M2C_FIELD(sp, M2C_UNK *, 0x88), sp);
    DebugMenuItems_add(&M2C_FIELD(sp, M2C_UNK *, 0xC0), &M2C_FIELD(sp, M2C_UNK **, 0x80));
    M2C_FIELD(sp, M2C_UNK **, 0x80) = &DebugMenuItem_vtable;
    DebugMenu_push(debugMenu_get(), 0x10, 0x1E, 0xB4, 0xF0, sp + 0xC0);
    temp_a0 = debugMenu_get();
    M2C_FIELD(sp, M2C_UNK **, 0xB0) = &PlayerDebugMenu_vtable;
    DebugMenu_onWindowClose(temp_a0, &M2C_FIELD(sp, M2C_UNK **, 0xB0));
    M2C_FIELD(sp, M2C_UNK **, 0xB0) = &DebugMenuAction_vtable;
    DebugMenu_setTitle(debugMenu_get(), &D_00711758);
    M2C_FIELD(playerDebug, s32 *, 4) = 0;
    M2C_FIELD(playerDebug, s8 *, 8) = 1;
    DebugMenuItems_destruct(&M2C_FIELD(sp, M2C_UNK *, 0xC0));
}
