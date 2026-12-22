/* Constructor of a switch-like object with an optional state machine and a listener.
 * Built with -mvu0-use-vf1-vf31 like its neighbours. */
#include "m2c_ee_packed.h"

/* A 32-byte packed name, compared one quadword at a time. */
struct Name { s128 q[2]; };
/* matching device: the vector members order the zero stores behind the first comparison. */
struct EmptyName {
    m2c_ee_v4si q[2];
    EmptyName() { q[0] = (m2c_ee_v4si)(s128)0; q[1] = (m2c_ee_v4si)(s128)0; }
};

static inline bool Same(s128 a, s128 b)
{
    s128 equal = m2c_ee_pceqw(a, b);
    s32 r;
    /* matching device: reduce the packed comparison to one flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(equal));
    return r;
}

static inline bool SameSplit(s128 a, s128 b)
{
    u64 packed = (u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s64 mask;
    s32 r;
    /* matching device: separate steps let the stores move between them. */
    __asm__("nor %0,$0,%1" : "=r"(mask) : "r"(packed));
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(mask));
    return r;
}

/* Layouts inferred from the parameter copy, the allocation sizes and the callees. Names are guesses. */
struct Listener { void (**vt)(Listener *, void *); u8 pad4[0xC]; u8 data[1]; };
struct Params { Name name, place, target; Listener *listener; } __attribute__((aligned(16)));
struct Self;
struct Machine { void *current; };
struct State { const void *vt; u8 pad4[0x3C]; };
struct Effect { u8 data[0xF0]; };
struct Self {
    const void *vt;
    u8 pad4[0x54];
    const void *vt58;
    u8 active;
    s32 on, off;
    f32 amount;
    u8 enabled;
    Machine *machine;
    u8 pad74[0xC];
    Params params;
    Listener *listener;
    u8 clip[0xC];
    Effect effect;
    Self *owner;

    bool HasNoTarget(const EmptyName &k) const
    {
        return SameSplit(params.target.q[0], (s128)k.q[0]) && Same(params.target.q[1], (s128)k.q[1]);
    }
    bool IsTarget(const Name &k) const { return Same(params.target.q[0], k.q[0]) && Same(params.target.q[1], k.q[1]); }
};

extern "C" {
extern const char D_00717590[], D_007175A0[], D_006B4910[], D_006B4980[], D_006B4948[];
void func_0020AE70(Self *, const char *, u32, const Name *, s32);
void func_0037D5C0(void *);
void func_0038A8C0(Effect *, f32);
void func_00378AEC(Machine *, Self *);
Name func_0035AB88(const char *) throw();
void func_00378100(State *, const Name &);
void func_00378820(Machine *, State *);
void func_005D0174(Self *self, const Params *p);
}

void func_005D0174(Self *self, const Params *p)
{
    func_0020AE70(self, D_00717590, sizeof(Self), &p->place, 5);
    /* matching device: one variable keeps the zero in a saved register for both uses. */
    f32 zero = 0.0f;
    self->vt = D_006B4910;
    self->active = 0;
    self->off = 9;
    self->on = 9;
    self->amount = zero;
    self->enabled = 0;
    self->vt58 = D_006B4980;
    self->params = *p;
    self->listener = p->listener;
    func_0037D5C0(self->clip);
    func_0038A8C0(&self->effect, zero);
    self->owner = self;

    Machine *machine = (Machine *)::operator new(sizeof(Machine));
    func_00378AEC(machine, self);
    self->machine = machine;
    if (self->HasNoTarget(EmptyName()) || self->IsTarget(func_0035AB88(D_007175A0))) {
        State *state = (State *)::operator new(sizeof(State));
        func_00378100(state, func_0035AB88(D_007175A0));
        state->vt = D_006B4948;
        func_00378820(self->machine, state);
    }
    Listener *listener = self->listener;
    if (listener)
        listener->vt[0](listener, listener->data);
}
