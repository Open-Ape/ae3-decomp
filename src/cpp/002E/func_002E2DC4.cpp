#include "common.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};

struct Matrix {
    s128 row[4];
};

struct Handle {
    u8 b[4];
    Handle(const Handle &);
};

struct Counter {
    s32 limit, count;
    f32 time;
    bool Done() const
    {
        s32 n = limit;
        bool r = false;
        if (n != 0)
            r = (count + (s32)time < n) == 0;
        return r;
    }
};

struct Actor {
    u8 pad[0x6F4];
    int flags;
    u8 pad6F8[8];
    int mode;
    u8 pad704[0x10];
    s32 limit;
    bool waiting;
    f32 timer, countdown;
    u8 pad724[8];
    f32 duration;
    u8 pad730[0x10];
    void (*next)(Actor *);
#ifdef VERSION_SCPS_15096
    u8 pad744[0x24];
#else
    u8 pad744[0x2C];
#endif
    Counter *counter;
    u8 pad774[8];
    Handle effect;
};

extern "C" {
extern f32 D_00635488;
extern Name D_006FF850;
extern Name D_006FF870;
extern char D_006FF890[];
void func_00441F40(Matrix *);
s32 func_00277D0C(Actor *, const Name &, Matrix *);
Handle func_00165578(Name, s128);
f32 func_0054F6A4(Actor *, Name, f32, f32) throw();
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix &);
s32 func_0026F8D8(Counter *);
int func_002E1E20(Actor *);
void func_002DD880(Actor *);
}

extern "C" void func_002E2DC4(Actor *self)
{
    Matrix m;
    func_00441F40(&m);
    func_00277D0C(self, Name(D_006FF850), &m);
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, D_006FF870, 1.0f, 0);
        self->duration -= D_00635488;
        Counter *c = new Counter;
        c->limit = self->limit;
        c->count = 0;
        c->time = 0;
        self->counter = c;
        self->limit = -1;
        self->waiting = false;
        self->countdown = 0;
    }
    self->countdown -= D_00635488;
    if (self->countdown < 0) {
        self->effect = func_00165578(Name(D_006FF890), m.row[3]);
        self->countdown = 1.0f;
    }
    func_0015DF6C(func_001652A8(&self->effect), m);
    Counter *c = self->counter;
    if (c)
        func_0026F8D8(c);
    self->timer += D_00635488;
    self->mode = 28;
    self->flags |= 0x20;
    if (func_002E1E20(self)) {
        self->waiting = false;
        if (self->counter)
            delete self->counter;
        self->counter = 0;
        return;
    }
    if (c && c->Done()) {
        self->waiting = false;
        if (self->counter)
            delete self->counter;
        self->timer = 0;
        self->next = func_002DD880;
        self->flags |= 0x10;
        self->counter = 0;
    }
}
