#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si q[2];
    Name() { q[0] = (v4si)(__int128_t)0; q[1] = (v4si)(__int128_t)0; }
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

static inline bool Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    typedef short v8hi __attribute__((vector_size(16)));
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t wide = (__int128_t)packed;
    u64 lo = wide;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Transform { v4si row[4]; };
struct Params {
    Name key;
    Name anim;
    u8 gap[0x10];
    u8 transform[0x80];
};
struct Model {
    u8 pad[0x30];
    u8 visible;
    u8 reserved;
    u8 active;
};
struct Instance { Model *model; u8 pad[0x1BC]; };
struct Self {
    Instance *instance;
    u8 pad[12];
    Params params;
    u8 emptyAnim() {
        return Eq128(params.anim.q[0], (v4si)(__int128_t)0) && Eq128(params.anim.q[1], (v4si)(__int128_t)0);
    }
};

extern "C" {
extern char D_0071A008[];
Transform *func_0037A1CC(void *);
void *_Znwj(unsigned);
void func_005ED74C(Instance *);
void ***func_00281870(void);
Name Octaword_fromText(const char *) throw();
s32 func_0028197C(void ***, const Name &);
Model *func_0027F8CC(s32, Name *, Transform *, s32);
s32 func_00267F8C(void *, void *);
void **func_0023F4A0(void);
void func_0023F6C4(void **, Name *, Model *);
void **func_002410F8(void);
void func_00241200(s32 *, Name *, Model *);
void func_0037F180(Self *, Name, f32);

void func_0037F3F0(Self *self, Params *p)
{
    self->params = *p;
    Transform transform = *func_0037A1CC(self->params.transform);
    Instance *instance = (Instance *)_Znwj(sizeof(Instance));
    func_005ED74C(instance);
    self->instance = instance;
    s32 h = func_0028197C(func_00281870(), Octaword_fromText(D_0071A008));
    instance->model = func_0027F8CC(h, &self->params.key, &transform, 0);
    func_00267F8C(self->instance->model, &transform);
    self->instance->model->active = 0;
    self->instance->model->visible = 0;
    func_0023F6C4(func_0023F4A0(), &self->params.key, self->instance->model);
    func_00241200((s32 *)func_002410F8(), &self->params.key, self->instance->model);
    if (self->emptyAnim() == 0)
        func_0037F180(self, self->params.anim, 1.0f);
}
}
