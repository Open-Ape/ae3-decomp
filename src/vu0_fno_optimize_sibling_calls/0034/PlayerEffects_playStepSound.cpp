/* Plays a footstep, jump, landing or shock effect for the ground under the body. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the accesses below. */
namespace {

struct Joint { s128 x, y, z, position; };
struct Body {
    u8 pad[0x300];
    u8 surface[0x17E];
    u8 swimming;
    u8 pad47F[0x11];
    Joint joints[11];
    u8 pad750[0xF4];
    s32 mirrored;
};
struct Voice { Body *body; };

/* The joint that touches the ground; mirrored bodies use the other foot. */
static inline s32 footJoint(Body *body)
{
    return body->mirrored == 0 ? 9 : 10;
}

static inline s128 *jointPosition(Body *body, s32 joint)
{
    u8 *base = (u8 *)body + joint * sizeof(Joint);
    return &((Body *)base)->joints[0].position;
}

static inline f32 getY(s128 v)
{
    f32 y;
    /* matching device: extract the low word as float bits. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

}

extern "C" {
extern const char D_00711F08[], D_00711F20[], D_00711F28[], D_00711F30[], D_00711F48[];
extern const char D_00711F60[], D_00711F68[], D_00711F78[], D_00711F88[], D_00711EC0[];
void PlayerEffects_playSoundAtBody(Voice *, const char *);
void PlayerEffects_playSoundAtBodyWithVolume(Voice *, const char *, f32);
void PlayerEffects_playArmorStep(Voice *);
void *GroundContact_getMaterial(void *);
s32 player_getCostume();
s32 player_getCharacter();
void surface_playSound(s128, void *, const char *, const char *);

void PlayerEffects_playStepSound(Voice *self, s32 kind)
{

    Body *body = self->body;
    if (body->swimming) {
        PlayerEffects_playSoundAtBody(self, D_00711F08);
        return;
    }
    void *ground = GroundContact_getMaterial(body->surface);
    if (!ground)
        return;
    s32 foot = footJoint(body);
    Vec up = (Vec)m2c_ee_vec4_bits(0, 2.0f, 0, 0);
    s128 point = (s128)__builtin_mips5900_vadd(15, (Vec)body->joints[1].position, up, up);
    /* shared by both footstep branches */
    s128 step;
    /* matching device: the call result is compared with 1 held in s6. */
    register s32 one asm("s6") = 1;
    s32 special = 0;
    if (player_getCostume() == one)
        special = player_getCharacter() == 0;
    if (kind == 2) {
        if (special)
            PlayerEffects_playArmorStep(self);
        else
            surface_playSound(point, ground, D_00711F20, D_00711F28);
    } else if (kind == 3) {
        if (special)
            PlayerEffects_playSoundAtBodyWithVolume(self, D_00711F48, 0.5f);
        surface_playSound(point, ground, D_00711F20, D_00711F60);
    } else if (kind == 0) {
        step = setY(*jointPosition(body, foot), getY(point));
        if (special)
            PlayerEffects_playArmorStep(self);
        else
            surface_playSound(step, ground, D_00711F20, D_00711F68);
    } else if (kind == one) {
        step = setY(*jointPosition(body, foot), getY(point));
        surface_playSound(step, ground, D_00711F20, D_00711F78);
    } else {
        if (special)
            PlayerEffects_playSoundAtBodyWithVolume(self, D_00711F88, 0.1f);
        surface_playSound(point, ground, 0, D_00711EC0);
    }
    if (player_getCostume() == 6)
        PlayerEffects_playSoundAtBodyWithVolume(self, D_00711F30, 0.3f);
}
}
