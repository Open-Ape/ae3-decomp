/* Updates the vehicle for one frame and keeps its water ripple under it. */
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the constant W row, -mno-check-zero-division for the
   constant remainder and -fno-sched-interblock to keep both arms of the ripple test in their own blocks. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Matrix { Vec x, y, z, w; };
struct Name { s128 lo, hi; };
/* The handle is copied as one unaligned word. */
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of effects_playScaled. */
struct Handle {
    char id[4];
    Handle(const Handle &h) { *this = h; }
};
struct Motion { s128 direction, position; };

/* Layout inferred from the update calls and field accesses. */
struct VehicleEntity_boat {
    u8 pad0[0x7C0];
    Motion motion;
    u8 pad7E0[0x100];
    Matrix world;
    u8 pad920[0x18E];
    Handle ripple;
    u8 padAB2[0x76];
    f32 timer;
    f32 waterHeight;
    u8 padB30[4];
    s32 frames;
};

extern "C" {
extern f32 game_pictureRate;
extern const char D_0071E540[];
void vehicleMarker_updateDelay(VehicleEntity_boat *);
void RigidBody_clearForces(Motion *);
void RigidBody_getMatrix(Motion *, Matrix *);
void VehicleEntity_boat_collide(VehicleEntity_boat *);
void VehicleEntity_boat_drive(VehicleEntity_boat *, f32);
void RigidBody_updateVelocities(Motion *, f32);
void RigidBody_move(Motion *, f32);
void VehicleEntity_boat_poseOars(VehicleEntity_boat *);
s32 EffectHandle_isAlive(Handle *);
void Matrix_construct(Matrix *);
s128 simd_Vector_make(f32, f32, f32, f32);
void *EffectHandle_placement(Handle *);
void EffectPlacement_setMatrix(void *, const Matrix *);
Name Octaword_fromText(const char *);
Handle effects_playScaled(const Name &, s128, s128);
void EffectHandle_setDepthShift(Handle *, f32);
}

static inline s128 withY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s128 withW(s128 v, f32 w)
{
    s128 t = m2c_ee_ppacw_bits(w, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(t), v);
}

static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Each row keeps one component of the scale and clears the others. */
static inline void setScale(Matrix &m, f32 x, f32 y, f32 z)
{
    s128 v = simd_Vector_make(x, y, z, 0.0f);
    m.x = __builtin_mips5900_vsub(14, (Vec)v, (Vec)v, (Vec)v);
    m.y = __builtin_mips5900_vsub(13, (Vec)v, (Vec)v, (Vec)v);
    m.z = __builtin_mips5900_vsub(11, (Vec)v, (Vec)v, (Vec)v);
    m.w = unit;
}

static inline void copyScale(Matrix &to, const Matrix &from)
{
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
    to.w = unit;
}

extern "C" void VehicleEntity_boat_update(VehicleEntity_boat *self)
{
    f32 dt = 1.0f / game_pictureRate;
    vehicleMarker_updateDelay(self);
    self->frames = (self->frames + 1) % 120;
    RigidBody_clearForces(&self->motion);
    RigidBody_getMatrix(&self->motion, &self->world);
    VehicleEntity_boat_collide(self);
    VehicleEntity_boat_drive(self, dt);
    RigidBody_updateVelocities(&self->motion, dt);
    RigidBody_move(&self->motion, dt);
    VehicleEntity_boat_poseOars(self);

    s128 pos = withY(self->motion.position, self->waterHeight);
    Handle *ripple = &self->ripple;
    /* matching device: both matrices are declared here so the name and handle below get their own stack slots. */
    Matrix pose, basis;
    if (EffectHandle_isAlive(ripple)) {
        Matrix_construct(&basis);
        setScale(basis, 1.0f, 1.0f, 1.0f);
        copyScale(pose, basis);
        pose.w = (Vec)withW(pos, 1.0f);
        EffectPlacement_setMatrix(EffectHandle_placement(ripple), &pose);
    } else {
        *ripple = effects_playScaled(Octaword_fromText(D_0071E540), withW(pos, 1.0f), vec4(1.0f, 1.0f, 1.0f, 0.0f));
        EffectHandle_setDepthShift(ripple, 0.0f);
    }
    self->timer -= dt;
}
