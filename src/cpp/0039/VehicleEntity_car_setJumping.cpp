#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Inferred from the two state tests and the vector lane access. */
struct State {
    u8 pad[0x870];
    Vec4 pos;
    u8 gap[0x132], active;
    u8 gap9B3[0x2FD], played;
};
struct Name { s128 part[2]; };

extern "C" {
extern Name D_0071E970;
extern f32 game_pictureTime;
void cameras_shake(f32, f32, f32, f32);
s32 sound_play(const Name *);
s32 VehicleEntity_car_playHitSound(State *, s32);

/* Switches the state of a long jump; at the start a warp sound plays once, a hard landing shakes the camera and plays
 * the crash sound. */
void VehicleEntity_car_setJumping(State *p, u8 active)
{
    Vec4 &v = p->pos;
    if (((p->active ^ 1) | active) == 0 && v[1] < -20.0f) {
        cameras_shake(2.0f, 1.0f, game_pictureTime * 12.0f, 1.5f);
        VehicleEntity_car_playHitSound(p, 1);
    }
    if ((p->active | (active ^ 1)) == 0 && !p->played) {
        Name name = D_0071E970;
        sound_play(&name);
        p->played = 1;
    }
    p->active = active;
}
}
