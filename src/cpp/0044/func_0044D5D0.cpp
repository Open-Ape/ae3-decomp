#include "common.h"

/* Layout inferred from the attach calls: an effect emitter is 0xE0 bytes, a sound cue 0x80. */
struct Emitter {
    u8 pad[0x38];
    bool enabled;
    u8 gap[0xA7];
};
struct Cue {
    u8 pad[0x79];
    bool enabled;
    u8 gap[6];
};
struct Actor {
    u8 pad[0x140];
    Emitter explosion[5];
    Emitter smoke[12];
    Emitter antenna[5];
    u8 gap[0xE0];
    Cue cue[4];
};

extern "C" {
void func_0010D13C(void *, void *, const char *, s32, s32);
void func_0010D1AC(void *, const char *);
void func_0010CEF4(void *, s32);
void func_0010CD64(void *, f32);
void func_0010D6D4(void *, void *, const char *, s32);
s32 sprintf(char *, const char *, ...);
}

/* One emitter: name its effect and mark, then set its state and start delay in seconds.
   matching device: a macro, because an inline function moves the emitter addresses. */
#define Attach(self, e, effect, mark, delay) \
    func_0010D13C(&(e), self, effect, 8, 8); \
    func_0010D1AC(&(e), mark); \
    func_0010CEF4(&(e), 1); \
    func_0010CD64(&(e), delay)

extern "C" void func_0044D5D0(Actor *self)
{
    for (s32 i = 0; i < 5; i++) {
        char name[32];
        Emitter &e = self->antenna[i];
        func_0010D13C(&e, self, "fx_zak_ComExp1_m", 8, 8);
        sprintf(name, "mark_explo_%c", (char)('a' + i));
        func_0010D1AC(&e, name);
        func_0010CEF4(&e, 1);
        self->antenna[i].enabled = true;
    }
    /* matching device: name both effects here, so each address is formed once before the calls. */
    const char *explo = "fx_cdmo_antenna_exp";
    const char *smoke = "fx_zak_ComSmkB";
    Attach(self, self->explosion[0], explo, "mark_explo_a", 1.66666651f);
    Attach(self, self->explosion[1], explo, "mark_explo_b", 1.83333313f);
    Attach(self, self->explosion[2], explo, "mark_explo_c", 1.66666651f);
    Attach(self, self->explosion[3], explo, "mark_explo_d", 4.3333330f);
    Attach(self, self->explosion[4], explo, "mark_explo_e", 3.66666627f);
    Attach(self, self->smoke[0], smoke, "mark_smoke_a1", 3.99999976f);
    Attach(self, self->smoke[1], smoke, "mark_smoke_a2", 3.99999976f);
    Attach(self, self->smoke[2], smoke, "mark_smoke_a3", 3.99999976f);
    Attach(self, self->smoke[3], smoke, "mark_smoke_a4", 3.99999976f);
    Attach(self, self->smoke[4], smoke, "mark_smoke_b1", 4.56666613f);
    Attach(self, self->smoke[5], smoke, "mark_smoke_b2", 4.56666613f);
    Attach(self, self->smoke[6], smoke, "mark_smoke_b3", 4.56666613f);
    Attach(self, self->smoke[7], smoke, "mark_smoke_b4", 4.56666613f);
    Attach(self, self->smoke[8], smoke, "mark_smoke_c1", 4.3333330f);
    Attach(self, self->smoke[9], smoke, "mark_smoke_c2", 4.3333330f);
    Attach(self, self->smoke[10], smoke, "mark_smoke_c3", 4.3333330f);
    Attach(self, self->smoke[11], smoke, "mark_smoke_c4", 4.3333330f);

    func_0010D6D4(&self->cue[0], self, "COM2_Saru_Missile_Explosion", 0);
    func_0010D6D4(&self->cue[1], self, "COM3_Explosion", 0);
    func_0010D6D4(&self->cue[2], self, "COM2_Saru_Bomb_Explosion", 0);
    func_0010D6D4(&self->cue[3], self, "ZAKO_Explosion2", 0);
    self->cue[0].enabled = false;
    self->cue[1].enabled = false;
    self->cue[2].enabled = false;
    self->cue[3].enabled = false;
    func_0010CD64(&self->cue[0], 1.66666651f);
    func_0010CD64(&self->cue[1], 1.99999988f);
    func_0010CD64(&self->cue[2], 3.66666627f);
}
