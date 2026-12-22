#include "common.h"

typedef struct {
    u8 pad0[0x38];
    u8 env38[0xA0];
    u8 envD8[0x100];
    u8 env1D8[0x70];
    u64 g248;
    u64 g250;
    u64 g258;
    u64 g260;
    u8 b268;
    u8 b269;
    u8 b26A;
    u8 b26B;
    u32 w26C;
    u64 g270;
    u64 g278;
    u64 g280;
    u64 g288;
    u64 g290;
    u64 g298;
    u64 g2A0;
    u8 env2A8[0x90];
    u64 pages;
    u64 u340;
    u64 pages2;
    u8 b350;
    u8 b351;
    u8 b352;
    u8 b353;
    u8 b354;
    u8 pad355[3];
    s32 width;
    s32 height;
#ifndef VERSION_SCPS_15096
    u32 table[4];
#endif
    u64 u370;
    u8 b378;
} DBuff;

extern u8 D_006354FE;
void func_0051E98C(u32 *table);
s32 func_00284DD4(void *env, u64 w, u64 h, u64 a, u64 b, u64 c, u64 d);
s32 func_0028469C(void *db, s32 w, s32 h, s32 a, s32 b, u64 c, u8 d);
s32 func_00284A28(void *env, s32 w, s32 h, s32 a, s32 b, u64 c, s32 d, u8 e);
s32 func_00284D1C(void *env, u64 w, u64 h);
s32 func_00284EAC(void *env, s32 w, s32 h, u64 c, s32 d);
s32 func_00435D60(s32);

s32 func_0051DF88(DBuff *db, s32 w, s32 h, s32 a, s32 b) {
    db->width = w;
    db->height = h;
#ifndef VERSION_SCPS_15096
    func_0051E98C(db->table);
#endif
    db->b378 = 0;
    db->b350 = 0;
    db->b351 = 0;
    db->b352 = 0;
    db->u370 = 0;
    db->u340 = 0;
    db->b354 = 1;
    db->pages = (w / 64) * (h / 32);
    db->pages2 = db->pages * 2;
    db->b353 = D_006354FE;
    func_00284DD4(db->env38, w, h, a, b, 0, db->pages2);
    func_0028469C(db, w, h, 0, 0, db->pages, db->b354);
    func_00284A28(db->envD8, w, h, w, h, db->pages, db->u340, db->b354);
    func_00284D1C(db->env1D8, w, h);
    db->g248 = 0x32001;
    db->g250 = 0x47;
    db->g258 = 6;
    db->g260 = 0;
    db->b268 = 0;
    db->b269 = 0;
    db->b26A = 0;
    db->b26B = 0;
    db->w26C = 0;
    db->g270 = 1;
    db->g278 = (((0x1000 - (u64)w) >> 1) << 4) | (((0x1000 - (u64)h) >> 1) << 20);
    db->g280 = 0xD;
    db->g288 = ((((u64)w + 0x1000) >> 1) << 4) | ((((u64)h + 0x1000) >> 1) << 20);
    db->g290 = 5;
    db->g298 = 0x5160D;
    db->g2A0 = 0x47;
    func_00284EAC(db->env2A8, w, h, db->pages, db->u340);
    return func_00435D60(0);
}
