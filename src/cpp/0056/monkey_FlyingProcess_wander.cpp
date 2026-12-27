#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Vec4 {
    u128 q;
    Vec4() {}
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Name {
    s128 a, b;
    Name(const Name &o) { a = o.a; b = o.b; }
};

struct Fn {
    void *f;
    int adj;
    Fn() {}
    Fn(const Fn &o) { f = o.f; adj = o.adj; }
    Fn &operator=(const Fn &o) { f = o.f; adj = o.adj; return *this; }
};

struct Obj {
    virtual ~Obj();
    void *owner;
    bool flag;
    u8 pad[0x3F];
    int value;
    int pad4C;
};

struct Holder {
    Obj *p;
    int result;
};

struct Self {
    int unk0;
    void *owner;
    Fn fn;
    Holder h;
    s32 unk18;
    f32 angle;
    u128 q;
    u8 active;
};

extern const Name D_00707010;
extern const Fn monkey_FlyingProcess_Step_Hurt, monkey_FlyingProcess_Step_NoticeEnemy;
extern char monkey_FlyingMoveProcess_vtable[];
extern f32 game_pictureTime;

extern "C" {
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
int senses_getAlarm(void *);
int monkeyTask_update(Holder *, int, int, int);
int monkeyProcess_update(Self *, int);
void monkeyBody_turnJoint(void *, Name, Matrix);
int monkey_FlyingProcess_wander(Self *self, int flags);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = simd_Vector_make(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    {
        /* matching device: stage the value before its store. */
        __typeof__(m.r[3].q) value = r3;
        __asm__("" : "+r"(value));
        m.r[3].q = value;
    }
    return Matrix(m);
}

/* A calm flying monkey glides from point to point and swings from side to side until it is hit or alarmed. */
int monkey_FlyingProcess_wander(Self *self, int flags)
{
    void *owner = self->owner;
    void *source = *(void **)((u8 *)owner + 0x20);
    if (self->h.p == 0) {
        Obj *n = (Obj *)operator new(sizeof(Obj));
        n->owner = owner;
        n->flag = 0;
        *(void **)n = monkey_FlyingMoveProcess_vtable;
        n->value = 0;
        delete self->h.p;
        self->h.p = n;
    }
    int ready = senses_getAlarm(source) == 1;
    if (monkeyTask_update(&self->h, flags, 0, ready || self->active)) {
        /* matching device: preserve both local copies of the next task. */
        if (self->active) {
            Fn f = monkey_FlyingProcess_Step_Hurt;
            self->fn = f;
            Fn g = f;
        } else if (ready) {
            Fn f = monkey_FlyingProcess_Step_NoticeEnemy;
            self->fn = f;
            Fn g = f;
        }
        return monkeyProcess_update(self, flags);
    }
    self->angle += game_pictureTime;
    void *o = self->owner;
    monkeyBody_turnJoint(o, D_00707010, RotY(fastSin(self->angle * 2.3f) * 0.6f));
    return 0;
}
