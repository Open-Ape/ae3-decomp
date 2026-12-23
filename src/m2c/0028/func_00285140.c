/* GS register list: 512x448 draw environment, then a textured sprite copying a w x h block (texture at tbp) to the
   bottom-right corner, flipped. */
#include "gs.h"

typedef struct {
    u_long frame; u_long frameaddr;
    u_long zbuf; u_long zbufaddr;
    u_long xyoffset; u_long xyoffsetaddr;
    u_long scissor; u_long scissoraddr;
    u_long test; u_long testaddr;
    u_long tex0; u_long tex0addr;
    u_long tex1; u_long tex1addr;
    u_long clamp; u_long clampaddr;
    u_long prim; u_long primaddr;
    u_long uva; u_long uvaaddr;
    u_long xyz2a; u_long xyz2aaddr;
    u_long uvb; u_long uvbaddr;
    u_long xyz2b; u_long xyz2baddr;
    u_long clampb; u_long clampbaddr;
} Env;


void func_00285140(Env *p, u32 w, s32 h, u64 unused, u32 tbp)
{
    /* matching device: the shifted height stays in the register of the height argument. */
    register u_long clamp asm("$6");

    p->frameaddr = 0x4C;
    p->frame = SCE_GS_SET_FRAME(0, 8, 0, 0);
    p->zbufaddr = 0x4E;
    p->zbuf = SCE_GS_SET_ZBUF(0, 0x30, 1);
    p->xyoffsetaddr = 0x18;
    p->xyoffset = SCE_GS_SET_XYOFFSET(0x7000, 0x7200);
    p->scissoraddr = 0x40;
    p->scissor = SCE_GS_SET_SCISSOR(0, 511, 0, 447);
    p->testaddr = 0x47;
    p->test = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
    p->tex0addr = 6;
    p->tex0 = (u_long)(tbp << 5) | ((u_long)(w >> 6) << 14) | ((u_long)8 << 26) | ((u_long)8 << 30) | ((u_long)1 << 35);
    p->tex1addr = 0x14;
    p->tex1 = 0x60;
    p->clampaddr = 8;
    clamp = (u_long)h << 34;
    p->clamp = clamp | 9;
    p->primaddr = 0;
    p->prim = 0x116;
    p->uvaaddr = 3;
    p->uva = 8;
    p->xyz2aaddr = 5;
    p->xyz2a = SCE_GS_SET_XYZ((0x1200 - w * 2) << 3, (0x11C0 - (u32)h * 2) << 3, 0);
    p->uvbaddr = 3;
    p->uvb = SCE_GS_SET_XYZ(w * 16 + 8, (u32)h * 16, 0);
    p->xyz2baddr = 5;
    p->xyz2b = SCE_GS_SET_XYZ(0x9000, 0x8E00, 0);
    p->clampbaddr = 8;
    p->clampb = 0;
}
