#include "common.h"

/* Key fields inferred from the hash and equality checks in func_003B7A00. */
typedef struct {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
} Key;

void func_003AFC08(Key *);
void *func_003B7A00(void *, Key *);
s32 func_003B76D0(void *, void *);
u32 func_003B7740(void *, f32);
void func_003B7798(void *, u64 *);
s32 *func_0028A31C(void);
s32 func_003AFB68(void *, s32);
u64 *func_003AFE00(u64 *, s32);
u64 *func_003B0AA8(u64 *, u64, u64, u64, u64, u64);
u64 func_003B11D0(s32, s32, s32, s32, f32);
u64 func_003B1230(s32, s32);
u64 func_003B1248(s32, s32, s32);

extern void **D_00649434;
extern s32 D_00649DC4;
s32 func_0028A508(s32 *, const char *);
f32 func_003843F8(s32, const char *);
u64 *func_003AFE58(u64 *, u64, u64);

extern s32 D_00699A00;
extern void *D_006ADCF0;
extern const char D_006DFFA0[], D_006DFFB0[];

/* Stack layout inferred from the key, UV and edge stores for two columns. */
typedef struct {
    s32 id;
    u8 pad04[12];
    Key key;
    u8 pad28[8];
    s32 uv[4];
    s32 y[4];
    s32 edge[4];
} SpriteWork;

void func_004DCAD8(f32 *state, s32 alpha)
{
    SpriteWork work;
    void *table;
    u64 *p;
    s32 i, top;

    work.id = func_0028A508(func_0028A31C(), D_006DFFA0);
    table = D_00649434[13];
    func_003AFC08(&work.key);
    work.key.data = &work.id;
    work.key.count = 1;
    D_006ADCF0 = func_003B7A00(table, &work.key);
    func_003B76D0(table, D_006ADCF0);
    void *manager = D_00649434[13];
    p = (u64 *)func_003B7740(manager, 0.0f);
    p = func_003AFE58(p, 0x47, 0x7000D);
    p = func_003AFE58(p, 0x42, 0x44);
    p = func_003AFE00(p, func_003AFB68(D_006ADCF0, 0));
    top = 0x800 - D_00649DC4 / 2;
    work.uv[1] = work.uv[0] = 8;
    work.uv[2] = 0x408;
    work.uv[3] = 0x3E8;
    p = func_003AFE58(p, 8, 0xF80010000AULL);
    work.y[1] = work.y[0] = ((s32)(state[2] * func_003843F8(D_00699A00, D_006DFFB0) * 960.0f) & 0x3FF) - 0x400;

    for (i = 0; i < 2; i++) {
        s32 x = i ? 0x1C00 : 0;
        for (; work.y[i] < 0x1E00; work.y[i] += 0x400) {
            u64 xyz0, xyz1, uv0, uv1, rgba;
            work.edge[0] = work.y[i];
            work.edge[1] = work.y[i] + 0x400;
            xyz0 = func_003B1248(x + 0x7000, top * 16 + work.edge[0], 0x2FFFFFF);
            xyz1 = func_003B1248(x + 0x7400, top * 16 + work.edge[1], 0x2FFFFFF);
            uv0 = func_003B1230(work.uv[0], work.uv[1]);
            uv1 = func_003B1230(work.uv[2], work.uv[3]);
            rgba = func_003B11D0(128, 128, 128, alpha, 1.0f);
            p = func_003B0AA8(p, xyz0, xyz1, uv0, uv1, rgba);
        }
    }
    func_003B7798(manager, p);
}
