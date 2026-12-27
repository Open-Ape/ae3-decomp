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
    struct Link *link;
    f32 angle;
    u128 q;
    u8 active;
};

extern const Name D_00707010;
extern const Fn monkey_FlyingProcess_Step_Hurt, monkey_FlyingProcess_Step_Wander;
extern char monkey_FlyingMoveProcess_vtable[], monkey_FlyingShootProcess_vtable[];
extern f32 game_pictureTime;

extern "C" {
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
int senses_getAlarm(void *);
void *monkeyBody_getEvent(void *);
char *monkeyEvent_getConfig(void *);
void *monkeyWeapon_find(const void *);
u8 senses_isSuspicious(void *);
void senses_giveUpSearch(void *);
int senses_getSearches(void *);
void senses_reset(void *, int);
void monkeyEvent_restart(void *, int);
void monkeyBody_setMood(void *, int);
int monkeyTask_update(Holder *, int, int, int);
int monkeyProcess_update(Self *, int);
void monkeyBody_turnJoint(void *, Name, Matrix);
int monkey_FlyingProcess_shootOrFlee(Self *self, int flags);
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

/* An alarmed flying monkey shoots if an attack is ready, otherwise it flies away; it calms down when it loses sight of
 * its enemy. */
int monkey_FlyingProcess_shootOrFlee(Self *self, int flags)
{
    void *owner = self->owner;
    void *source = *(void **)((u8 *)owner + 0x20);
    if (self->h.p == 0) {
        Obj *n;
        self->link = (Link *)monkeyBody_getEvent(owner);
        if (self->link) {
            struct Task {
                void *vt, *owner, *data;
                int mode;
                u8 pad[0x24];
            };
            n = (Obj *)operator new(sizeof(Task));
            n->owner = owner;
            *(void **)n = monkey_FlyingShootProcess_vtable;
            *(void **)((u8 *)n + 8) = monkeyWeapon_find(monkeyEvent_getConfig(self->link));
            *(int *)((u8 *)n + 12) = 0;
        } else {
            n = (Obj *)operator new(sizeof(Obj));
            n->owner = owner;
            n->flag = 1;
            n->value = 0;
            *(void **)n = monkey_FlyingMoveProcess_vtable;
        }
        delete self->h.p;
        self->h.p = n;
    }
    if (senses_isSuspicious(source)) {
        senses_giveUpSearch(source);
        if (senses_getSearches(source) >= 3)
            senses_reset(source, 0);
    }
    if (monkeyTask_update(&self->h, flags, 0, self->active)) {
        if (self->link)
            monkeyEvent_restart(self->link, 0);
        if (self->active) {
            Fn f = monkey_FlyingProcess_Step_Hurt;
            self->fn = f;
            Fn g = f;
        } else if (!senses_getAlarm(source)) {
            Fn f = monkey_FlyingProcess_Step_Wander;
            self->fn = f;
            Fn g = f;
            senses_reset(source, 0);
            monkeyBody_setMood(owner, 0);
        }
        return monkeyProcess_update(self, flags);
    }
    void *o = self->owner;
    if (!self->link) {
        self->angle += game_pictureTime;
        monkeyBody_turnJoint(o, D_00707010, RotY(fastSin(self->angle * 2.3f) * 0.6f));
    } else {
        self->angle = 0.0f;
    }
    return 0;
}
