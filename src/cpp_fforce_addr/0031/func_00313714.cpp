/* matching device: -fforce-addr to reproduce register allocation and scheduling */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
/* matching device: compare all four packed words */
static inline s64 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s64 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

typedef struct {
    v4si name;
    f32 frame;
} Key;

typedef struct {
    u8 pad[0xFC];
    s32 index;
} Body;

struct B_00313714 {
    Body *body;
    f32 times[6];
    s32 count;
    f32 rate, inverse;
    B_00313714(Body *, void *, f32);
};

extern "C" {
extern v4si D_00707810, D_00707820;
#ifdef VERSION_SCPS_15096
extern f32 D_00635488;
#endif
void *func_0025F0CC(void);
void *func_0025F460(void *, s32, v4si);
s32 func_0025F4C8(void *, s32);
s32 func_0025F4F8(void *, s32, s32, Key **, s32 *);
s32 func_00276B68(Body *, void *, s32, s32, f32);
void func_002767F4(Body *);
f32 func_002773D4(Body *, s32, s32);
void func_00277118(Body *, u32, f32);
f32 atoff(const char *);
}

B_00313714::B_00313714(Body *body, void *name, f32 rate)
{
#ifdef VERSION_SCPS_15096
    /* The older version takes the current frame time. */
    f32 frameTime = D_00635488;
#else
    const f32 frameTime = 1.0f / 59.94f;
#endif
    Key *key;
    s32 extra;
    this->body = body;
    this->count = 0;
    /* matching device: keep the animation set through the key loop */
    register void *anims asm("s3") = func_0025F0CC();
    asm("" : "+r"(anims));
    Body *model = this->body;
    if (func_00276B68(model, name, 1, 0, 0.0f))
        func_002767F4(model);
    func_002773D4(model, 0, 0);
    /* matching device: retain the output address over the parameter lookup */
    register f32 *out asm("s0") = &this->rate;
    asm("" : "+r"(out));
    /* matching device: keep the base pointer across the name load */
    register Body *source asm("t7") = this->body;
    v4si keyName = D_00707810;
    asm("" : "+r"(keyName));
    s32 index = source->index;
    const char *value = (const char *)func_0025F460(anims, index, keyName);
    f32 speed = value ? atoff(value) * rate : rate;
    *out = speed;
    if (this->rate != 1.0f)
        func_00277118(this->body, 0, this->rate);
    this->inverse = 1.0f / this->rate;
    s32 total = func_0025F4C8(anims, index);
    s32 i;
    for (i = 0; i < total; ++i) {
        func_0025F4F8(anims, index, i, &key, &extra);
        if (Eq128(key->name, D_00707820)) {
            this->times[this->count++] = key->frame * frameTime;
            if (this->count == 6)
                return;
        }
    }
}
