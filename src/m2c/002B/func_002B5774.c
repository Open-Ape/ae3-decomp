#include "common.h"

typedef struct { u128 a, b; } Name;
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
void func_0035AB88(Name *, const char *);
s32 func_001E8BE8(const char *, const char *, const Name *);
void func_001E3F70(void *);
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

void func_002B5774(Item *p, const char *a, const char *b)
{
    Name scratch, key;
    void *obj;
    f32 level;
    if ((u8)func_0037052C(p->handle))
        func_001F0268(get(p));
    func_0035AB88(&key, p->text);
    level = 1.0f;
    p->handle = func_001E8BE8(a, b, &key);
    func_001E3F70(get(p));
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
    if (!p->flags[3])
        level = 0;
    /* matching device: keep the final floating argument distinct. */
    register f32 padding asm("$f16") = 0;
    func_001E4BC4(obj, 2, level, level, level, level, (f32)padding);
    func_001E4A64(obj, 2, level, level, level, level, 0.0f);
    func_001E7470(get(p));
    func_001E45A0(get(p), p->flags[4]);
}
