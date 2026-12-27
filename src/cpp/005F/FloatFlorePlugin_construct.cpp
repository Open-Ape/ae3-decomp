#include "m2c_ee_packed.h"

struct Name { s128 lo, hi; };
struct Matrix { s128 row[4]; };

/* Layout and roles as in FloatSpring_settle, which lets one spring settle. */
struct Spring { f32 velocity, position, mass, spring, damping, drive, dt, result; };

/* One record of TrapFloat.exdb. */
struct Params {
    u8 pad[0x24];
    f32 damping, mass, drive, spring, f34, halfWidth, halfDepth;
    s32 f40, f44;
};

/* The floating trap: one spring for each of the four edges. The names are inferred. */
struct Self {
    const void *vt;
    s32 owner;
    Spring springs[4];
    u8 pad88[0x18];
    f32 fA0, spring, damping, mass, drive, halfWidth, halfDepth;
    u8 padBC[4];
    s128 edges[4];
    u8 pad100[0x30];
    Matrix matrix;
    Name name;
    s32 f190, f194;
};

extern "C" {
extern f32 game_pictureTime;
extern const void *const FloatFlorePlugin_vtable[];
extern const char D_0071A7B8[]; /* TrapFloat.exdb */
void Matrix_construct(Matrix *);
void *ExdbTrapFloat_getTypeName();
void *configPool_findTable(const char *, void *);
Params *ExdbTrapFloat_findRow(void *, Name);
void FloatSpring_settle(Spring *, f32, f32, f32, f32);

/* As in retail, the springs settle with the drive value already in the object. The record's drive is copied later. */
void FloatFlorePlugin_construct(Self *self, s32 owner, const Name *name)
{
    s32 i;
    self->owner = owner;
    self->vt = FloatFlorePlugin_vtable;
    Spring *spring = self->springs;
    for (i = 3; i != -1; i--, spring++) {
        spring->drive = 9.8f;
        spring->dt = game_pictureTime;
        spring->velocity = 0.0f;
        spring->position = 0.0f;
    }
    /* Retail keeps an empty loop of four here, probably the constructors of the edge vectors. */
    for (i = 3; i != -1; i--)
        ;
    Matrix_construct(&self->matrix);
    self->name = *name;
    void *table = configPool_findTable(D_0071A7B8, ExdbTrapFloat_getTypeName());
    Params *params = ExdbTrapFloat_findRow(table, self->name);
    self->f190 = params->f40;
    self->f194 = params->f44;
    self->fA0 = params->f34;
    self->spring = params->spring;
    self->damping = params->damping;
    self->mass = params->mass;
    for (s32 j = 0; j < 4; j++)
        FloatSpring_settle(&self->springs[j], self->mass, self->spring, self->damping, self->drive);
    f32 x = self->halfWidth = params->halfWidth;
    f32 z = self->halfDepth = params->halfDepth;
    self->drive = params->drive;
    self->edges[0] = m2c_ee_vec4_bits(-x, 100.0f, 0.0f, 0.0f);
    self->edges[1] = m2c_ee_vec4_bits(x, 100.0f, 0.0f, 0.0f);
    self->edges[2] = m2c_ee_vec4_bits(0.0f, 100.0f, -z, 0.0f);
    self->edges[3] = m2c_ee_vec4_bits(0.0f, 100.0f, z, 0.0f);
}
}
