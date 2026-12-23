/* GS register list: draw env (frame/zbuf/scissor/xyoffset), texture setup and two textured sprites. */
#include "gs.h"

typedef struct {
    s16 interMode;
    s16 outMode;
    s16 ffMode;
    s16 version;
} GParam;

#define SCE_GS_SET_UV(u, v) ((u_long)(u) | ((u_long)(v) << 16))

GParam *sceGsGetGParam(void);
extern u8 D_006354FE;

typedef struct {
    u_long frame; u_long frameaddr;
    u_long zbuf; u_long zbufaddr;
    u_long scissor; u_long scissoraddr;
    u_long xyoffset; u_long xyoffsetaddr;
    u_long test; u_long testaddr;
    u_long tex0; u_long tex0addr;
    u_long tex1; u_long tex1addr;
    u_long clamp; u_long clampaddr;
    u_long alpha; u_long alphaaddr;
    u_long prim; u_long primaddr;
    /* RGBAQ is reached through a union (as a struct or one u_long), so its Q store has alias set 0 and stays after the */
    /* reload of the spilled fbp argument, like retail. */
    union { sceGsRgbaq s; u_long d; } rgbaq; u_long rgbaqaddr;
    u_long uv0; u_long uv0addr;
    u_long xyz0; u_long xyz0addr;
    u_long uv1; u_long uv1addr;
    u_long xyz1; u_long xyz1addr;
    u_long clamp1; u_long clamp1addr;
} Pkt;

void func_00284A28(Pkt *p, u32 w, s32 h, u32 dw, u32 dh, u_long fbp, u32 tbp, u8 flag)
{
    u32 v;
    u32 u;

    v = (sceGsGetGParam()->outMode == 0x50) ? 8 : 0;
    u = (sceGsGetGParam()->outMode == 0x50) ? 8 : 4;
    if (flag == 0) {
        v = 8;
        u = 8;
    }
    if (D_006354FE) {
        dh = (dh * 9) / 12;
    }
    p->frameaddr = 0x4C;
    p->frame = ((w >> 6) << 16) | fbp | ((u_long)0xFF000000 << 32);
    p->zbufaddr = 0x4E;
    p->zbuf = SCE_GS_SET_ZBUF(0, 0x30, 1);
    p->scissoraddr = 0x40;
    p->scissor = SCE_GS_SET_SCISSOR(0, w - 1, 0, h - 1);
    p->xyoffsetaddr = 0x18;
    p->xyoffset = SCE_GS_SET_XYOFFSET((2048 - (u_long)(w >> 1)) << 4, (2048 - (u_long)((u32)h >> 1)) << 4);
    p->testaddr = 0x47;
    p->test = 0x30000;
    p->tex0addr = 6;
    p->tex0 = (u_long)(tbp << 5) | ((u_long)(w >> 6) << 14) | ((u_long)0x199 << 26);
    p->tex1addr = 0x14;
    p->tex1 = 0x60;
    p->clampaddr = 8;
    p->clamp = ((u_long)h << 34) | 9;
    p->alphaaddr = 0x42;
    p->alpha = SCE_GS_SET_ALPHA(0, 2, 2, 0, 0);
    p->primaddr = 0;
    p->prim = 0x156;
    p->rgbaqaddr = 1;
    p->rgbaq.s.R = 0x80;
    p->rgbaq.s.G = 0x80;
    p->rgbaq.s.B = 0x80;
    p->rgbaq.s.A = 0x80;
    p->rgbaq.s.Q = 0.0f;
    p->uv0addr = 3;
    p->uv0 = SCE_GS_SET_UV(u, v);
    p->xyz0addr = 5;
    p->xyz0 = SCE_GS_SET_XYZ(((0x1000 - dw) >> 1) << 4, ((0x1000 - dh) >> 1) << 4, 0);
    p->uv1addr = 3;
    p->uv1 = SCE_GS_SET_UV((w << 4) + u, ((u32)h << 4) + v);
    p->xyz1addr = 5;
    p->xyz1 = SCE_GS_SET_XYZ(((0x1000 + dw) >> 1) << 4, ((0x1000 + dh) >> 1) << 4, 0);
    p->clamp1addr = 8;
    p->clamp1 = 0;
}
