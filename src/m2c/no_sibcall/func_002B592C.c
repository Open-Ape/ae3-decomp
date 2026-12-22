#include "common.h"

typedef struct {
    s128 v0, v1;
    char text[32];
    s32 handle;
    f32 value;
    u8 flags[6];
} Item;

s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(void *);
extern const char D_006F7558[];
s32 func_001E8D68(const char *, s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, s128);
#else
void func_001E7614(void *, s128, u8);
#endif
void func_001E7708(void *, s128);
void func_001E744C(void *, s32);
void func_001E7490(void *, s32);
void func_001E7484(void *, s32);
void func_001E7464(void *, s32);
f32 func_001E74AC(void *, f32);
void func_001E4BC4(void *, u32, f32, f32, f32, f32, f32);
void func_001E4A64(void *, u32, f32, f32, f32, f32, f32);
u8 func_001E7470(void *);
void func_001E45A0(void *, s32);

static inline void *get(Item *p) { return (void *)func_003704E8(p->handle); }

void func_002B592C(Item *p, s32 arg)
{
    void *obj;
    f32 level;
    if ((u8)func_0037052C(p->handle))
        func_001F0268(get(p));
    level = 1.0f;
    p->handle = func_001E8D68(D_006F7558, arg);
#ifdef VERSION_SCPS_15096
    func_001E7614(get(p), p->v0);
#else
    func_001E7614(get(p), p->v0, 0);
#endif
    func_001E7708(get(p), p->v1);
    func_001E744C(get(p), p->flags[0]);
    func_001E7490(get(p), p->flags[2]);
    func_001E7484(get(p), p->flags[1]);
    func_001E7464(get(p), p->flags[5]);
    func_001E74AC(get(p), p->value);
    obj = get(p);
    f32 zero = 0.0f;
    if (!p->flags[3])
        level = zero;
    func_001E4BC4(obj, 2, level, level, level, level, zero);
    func_001E4A64(obj, 2, level, level, level, level, 0.0f);
    func_001E7470(get(p));
    func_001E45A0(get(p), p->flags[4]);
}
