#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the translation matrices. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layout inferred from the matrix products, attached effects and field accesses. */
struct Matrix;
extern "C" void Matrix_construct(Matrix *);
struct Matrix {
    s128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
};
struct Name { s128 lo, hi; };
/* The handle is copied as one unaligned word. */
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of effects_playWithMatrix. */
struct Handle {
    char id[4];
    Handle(const Handle &h) { *this = h; }
};
struct Part { u8 pad[0x70]; };
struct VehicleEntity_robot {
    u8 pad0[0x30];
    s128 position;
    u8 pad40[0x20];
    f32 health;
    u8 pad64[0x6F0];
    u8 shake[0x4C];
    u8 blink[0x20];
    s128 direction, target;
    u8 pad7E0[0x90];
    Vec velocity;
    u8 pad880[0x50];
    void *model;
    bool active;
    Matrix first, second;
    void *camera;
    f32 field964;
    s32 state;
    u8 pad96C[0x2C];
    void *spark;
    u8 pad99C[0x14];
    s128 marker;
    Name effectName;
    Handle effect;
    u8 pad9E4[0x7C];
    u8 pad9F0[0x0];
    Part parts[7];
};

extern "C" {
extern const char D_0071F2E0[], D_0071F2F0[], D_0071F2F8[];
void RigidBody_getMatrix(void *, Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void Puppet_setMatrix(void *, const Matrix *);
void Puppet_setPosition(void *, s128 *);
void Puppet_preDraw(void *);
void *Puppet_getMarks(void *);
Name Octaword_fromText(const char *);
s32 LocatorSet_getMatrixByName(void *, const Name &, Matrix *);
void RobotHud_show(void *);
void RobotJet_update(Part *, void *);
s32 VehicleFlash_isActive(void *);
s32 VehicleFlash_getColor(void *, s128 *, f32 *);
void Puppet_setFog(void *, s128, f32);
void Puppet_clearFog(void *);
u8 VehicleWarpIn_isActive(void *);
s32 VehicleWarpIn_getColor(void *, s128 *, f32 *);
void *debugConsoles_get();
void *DebugConsoles_getConsole(void *, s32);
void Console_moveTo(void *, s32, s32);
void Console_print(void *, const char *, ...);
f32 Vector_dot(Vec, Vec);
s32 vehicleMarker_isAllowed(VehicleEntity_robot *);
s32 EffectHandle_isAlive(Handle *);
void *EffectHandle_placement(Handle *);
void EffectPlacement_setMatrix(void *, const Matrix *);
Handle effects_playWithMatrix(const Name &, const Matrix *);
void EffectHandle_setDepthShift(Handle *, f32);
void EffectHandle_stop(Handle *, s32);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

static inline Matrix Translate(s128 offset)
{
    Matrix m;
    Vec w;
    /* matching device: the two masked moves define all four lanes. */
    w = __builtin_mips5900_vmove(7, (Vec)offset, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit)), 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

/* matching device: clear the vertical component with a packed word interleave. */
static inline Vec flat(Vec v)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

static inline f32 length(Vec v) { return __builtin_sqrtf(Vector_dot(v, v)); }

/* Prepares the robot for drawing: places the model, shows display and jets, tints it after hits, and marks an empty
 * robot. */
extern "C" void VehicleEntity_robot_preDraw(VehicleEntity_robot *self)
{
    Matrix world;
    RigidBody_getMatrix(&self->direction, &world);
    world = world * Translate(m2c_ee_vec4_bits(0.0f, -20.0f, 0.0f, 0.0f));
    Puppet_setMatrix(self->model, &world);
    Puppet_setPosition(self->model, &world.w);
    Puppet_preDraw(self->model);
    LocatorSet_getMatrixByName(Puppet_getMarks(self->model), Octaword_fromText(D_0071F2E0), &self->second);
    self->marker = self->second.w;

    if (self->active) {
        RobotHud_show(self->spark);
        void *skeleton = Puppet_getMarks(self->model);
        for (s32 i = 0; i < 7; ++i)
            RobotJet_update(&self->parts[i], skeleton);
    }

    if (VehicleFlash_isActive(self->shake)) {
        s128 offset;
        f32 amount;
        if (VehicleFlash_getColor(self->shake, &offset, &amount))
            Puppet_setFog(self->model, offset, amount);
    } else {
        Puppet_clearFog(self->model);
    }
    if (VehicleWarpIn_isActive(self->blink)) {
        s128 colour;
        f32 amount;
        if (VehicleWarpIn_getColor(self->blink, &colour, &amount))
            Puppet_setFog(self->model, colour, amount);
    }

    if (self->active) {
        void *text = DebugConsoles_getConsole(debugConsoles_get(), 2);
        Console_moveTo(text, 400, 324);
        Console_print(text, D_0071F2F0, (s32)(length(flat(self->velocity)) * 0.35999995f));
        Console_moveTo(text, 400, 300);
        Console_print(text, D_0071F2F8, self->health);
    }

    self->position = self->target;
    if (self->state == 1 && vehicleMarker_isAllowed(self)) {
        Matrix node;
        LocatorSet_getMatrixByName(Puppet_getMarks(self->model), Octaword_fromText(D_0071F2E0), &node);
        node = node * Translate(m2c_ee_vec4_bits(0.0f, 12.0f, -1.0f, 0.0f));
        Handle *effect = &self->effect;
        if (EffectHandle_isAlive(effect)) {
            EffectPlacement_setMatrix(EffectHandle_placement(effect), &node);
        } else {
            *effect = effects_playWithMatrix(self->effectName, &node);
            EffectHandle_setDepthShift(effect, 1.5f);
        }
    } else {
        Handle *effect = &self->effect;
        if (EffectHandle_isAlive(effect))
            EffectHandle_stop(effect, 3);
    }
    self->position = self->target;
}
