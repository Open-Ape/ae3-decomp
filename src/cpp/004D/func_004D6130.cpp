// func_004D6130: builds an object with vtable D_006ADA58 and owner `owner`, and copies the settings of the state
// object (a function-local static built by func_004D6118 on first use, guard D_0072D3C8) into it.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    u128 a, b;
};

struct State;
extern "C" void func_004D6118(State *);

struct State {
    Name name;
    v4si q[4];
    u8 gap60[0x20];
    v4si r[2];
    s32 w;
    s32 fields[3];
    Name name2;
    State() { func_004D6118(this); }
};

inline State &GetD_00772030()
{
    static State s;
    return s;
}

struct Settings {
    Name name;
    v4si q[4];
    v4si r[2];
    s32 w;
    u8 pad[0xC];
    Name name2;
};

class C_006ADA50 {
public:
    C_006ADA50(void *owner);
    virtual ~C_006ADA50();

private:
    void *const owner;
    u8 pad8[8];
    Settings settings;
    bool active;
    s32 count;
};

C_006ADA50::C_006ADA50(void *o) : owner(o), active(1), count(0)
{
    State &s0 = GetD_00772030();
    u128 a = s0.name.a;
    State *p = &s0;
    settings.name.a = a;
    __asm__("" : "+r"(p) : "m"(settings.name.a)); /* matching device: address after the first copy */
    State &s = *p;
    register s32 w asm("$13") = s.w; /* matching device: register pin */
    u128 nb;
    __asm__("lq %0,16(%1)" : "=r"(nb) : "r"(p), "r"(w), "m"(s.name.b)); /* matching device: asm helper (load after w) */
    settings.w = w;
    __asm__("" : "+r"(nb) : "m"(settings.w)); /* matching device: store order */
    settings.name.b = nb;
    settings.q[0] = s.q[0];
    settings.q[1] = s.q[1];
    settings.q[2] = s.q[2];
    settings.q[3] = s.q[3];
    settings.r[0] = s.r[0];
    settings.r[1] = s.r[1];
    settings.name2 = s.name2;
}
