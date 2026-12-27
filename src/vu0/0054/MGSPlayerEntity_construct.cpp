/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
/* Builds the player: body and command tables, start cameras, starting state, then the saved position, weapons and
 * items. Names are inferred. */
/* matching device: vectors as a plain vector type (see game/entity.h). */
#define SIMD_VECTOR_AS_FLOATS
#include "game/entity/MGSPlayerEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* The copy reads plain quadwords and writes union members. The two alias sets give the retail store order. */
struct Name {
    union {
        u128 bits;
        char first;
    } part[2];

    Name() {}
    Name(const Name &other) { copy((const u128 *)&other); }
    void operator=(const Name &other) { copy((const u128 *)&other); }
    void copy(const u128 *source)
    {
        part[0].bits = source[0];
        part[1].bits = source[1];
    }
};

/* A vector passed by reference, in a stack temporary of its own. */
struct Vec4 {
    Vec v;
    Vec4(Vec a) { v = a; }
};

struct ClimbBoxQuery {
    const void *vtable;
    s128 values[3];
    bool found;
};

struct FallBoxQuery {
    const void *vtable;
    s128 values[2];
    bool found;
};

struct SaveState {
    u8 pad[0x10];
    s32 ammo[3], health, weapon;
    u8 pad24[8];
    s32 radar;
};

extern "C" {
extern const char D_007003E0[], D_007003F0[], D_00700400[];
extern const Name D_007001C0, D_007001E0, D_00700200, D_00700220, D_00700240, D_00700260;
extern const Name D_00700280, D_007002A0, D_007003C0;
extern const void *const MGSPlayerEntity_vtable[], *const MGSPlayerInterface_vtable[], *const MGSPlayerForce_vtable[];
extern const void *const MGSWaterHazardVisitor_vtable[], *const MGSMustDieVolumeVisitor_vtable[], *const boss_PlaceVisitor_vtable[];
extern s32 game_tvSystem;
extern void *D_00693D28, *stagePlaceholders;
extern SaveState D_00693A28;
void Entity_construct_base(MGSPlayerEntity *, const char *, s32, s32, s32);
void Octaword_fromText(Name *, const char *);
void MGSPlayerBody_construct(void *, MGSPlayerEntity *, s128, s128, const Name *, const Name *);
void setPlayer(MGSPlayerEntity *);
s32 playerCamera_getName();
void *MGSCamera_create(s32);
void *cameras_add(void *);
void cameras_change(void *, s32, f32);
void mgsCamera_setPose(s128 from, s128 ahead, s128 up);
void mgsCamera_addView(Name, const Vec4 &from, const Vec4 &ahead, const Vec4 &up, u16);
void mgsCamera_startView(Name, s32);
void MGSPlayerBody_stateStandOrRun(MGSPlayerBody *);
void MGSPlayerBody_collideWithGround(void *, s32, s32);
void MGSPlayerLamp_setColor(MGSPlayerEffect *, void *, s32);
void PlaceholderTable_visit(void *, void *);
void MGSRadarEntity_create(Name, const simd::Vector *, const simd::Vector *);
void mgsCamera_addZonesFromPlaces();
s32 mgsTasks_create();
u8 *mgsStatus_create(s32, s32 *, s32 *, s16 *);
void *laserSightApi_create(s128, s128, u32, u32, s32, f32);
void mgsPlayStatus_loadCurrent();
void MGSPlayerBody_showWeapon(void *);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec vec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy, zw;
    /* matching device: pack the two float components into the low words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline void restoreItems(MGSPlayerEntity *self, s32 first, s32 second, s32 third)
{
    self->body.slots[1].amount = first;
    self->body.slots[2].amount = second;
    self->body.slots[3].amount = third;
}

static inline f32 getY(s128 v)
{
    f32 y;
    /* matching device: read the rotated Y lane as a float. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

extern "C" void MGSPlayerEntity_construct(MGSPlayerEntity *self, s32 parent, s128 position, s128 direction)
{
    s128 unused[6]; /* retail reserves these 0x60 stack bytes and never uses them */
    Entity_construct_base(self, D_007003E0, sizeof(MGSPlayerEntity), parent, 2);
    MGSPlayerBody *body = &self->body;
    *(const void *const **)self = MGSPlayerEntity_vtable;
    self->status.vtable = MGSPlayerInterface_vtable;
    self->status.body = body;
    self->mover.vtable = MGSPlayerForce_vtable;
    self->mover.body = body;
    {
        Name model, name;
        Octaword_fromText(&model, D_007003F0);
        Octaword_fromText(&name, D_00700400);
        MGSPlayerBody_construct(body, self, position, direction, &model, &name);
    }
#ifndef VERSION_SCPS_15096
    if (game_tvSystem == 1)
        self->body.scale = 1.1999999f;
#endif
    D_00693D28 = body;
    setPlayer(self);
#ifdef VERSION_SCPS_15096
    *(s128 *)&self->position = position;
#else
    self->position = (Vec)position;
#endif
    void *camera = MGSCamera_create(playerCamera_getName());
    cameras_add(camera);
    cameras_change(camera, 0, 0.0f);

    Vec pos = (Vec)position;
    {
        Vec up = vec4(0.0f, -1.0f, 0.0f, 0.0f);
        Vec ahead = add(pos, vec4(0.0f, 20.0f, -50.0f, 0.0f));
        Vec from = add(pos, vec4(0.0f, 10.0f, 0.0f, 0.0f));
        mgsCamera_setPose((s128)from, (s128)ahead, (s128)up);
    }
    mgsCamera_addView(D_007001C0, add(pos, vec4(0.0f, 10.0f, 0.0f, 0.0f)), add(pos, vec4(0.0f, 20.0f, -50.0f, 0.0f)),
                  vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x80);
    mgsCamera_addView(D_007001E0, vec4(0.0f, 0.0f, 0.0f, 1.0f), vec4(0.0f, 0.0f, 1.0f, 1.0f),
                  vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x30);
    mgsCamera_addView(D_00700200, vec4(0.0f, 0.0f, 0.0f, 1.0f), vec4(0.0f, 0.0f, 1.0f, 1.0f),
                  vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x2F);
    mgsCamera_addView(D_00700220, vec4(0.0f, 0.0f, 0.0f, 1.0f), vec4(0.0f, 0.0f, 1.0f, 1.0f),
                  vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x40);
    mgsCamera_addView(D_00700240, vec4(0.0f, 0.0f, 0.0f, 1.0f), vec4(0.0f, 0.0f, 1.0f, 1.0f),
                  vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x38);
    mgsCamera_addView(D_00700260, vec4(0.0f, 0.0f, 0.0f, 1.0f), vec4(0.0f, 0.0f, 1.0f, 1.0f),
                  vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x34);
    mgsCamera_startView(D_00700280, 0);

    *(s128 *)&self->body.position = position;
    self->body.direction = (simd::Vector)direction;
    *(Name *)&self->body.motion = Name(D_007002A0);
    self->body.state = MGSPlayerBody_stateStandOrRun;
    self->body.flags = 16;
    self->body.vector270 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
    self->body.height = getY(position);
    *(s128 *)&self->body.aim = position;
    self->body.vector280 = vec4(0.0f, 0.0f, 0.0f, 1.0f);
    self->body.f730 = 0.0f;
    self->body.stateTime = 0.0f;
    self->body.owner = self;
    MGSPlayerBody_collideWithGround(body, 1, 0);
    MGSPlayerLamp_setColor(&self->body.effect, body, 0);
    {
        ClimbBoxQuery query;
        query.vtable = boss_PlaceVisitor_vtable;
        query.vtable = MGSWaterHazardVisitor_vtable;
        query.found = false;
        PlaceholderTable_visit(stagePlaceholders, &query);
        if (query.found) {
#ifdef VERSION_SCPS_15096
            self->body.canClimb = true;
            s128 second = query.values[1];
            /* matching device: the empty loops keep the loads and stores of the three rows apart. */
            while (0) {}
            self->body.climbBox[0] = (simd::Vector)query.values[0];
            self->body.climbBox[1] = (simd::Vector)second;
            while (0) {}
            self->body.climbBox[2] = (simd::Vector)query.values[2];
#else
            *(s128 *)&self->body.climbBox[0] = query.values[0];
            *(s128 *)&self->body.climbBox[1] = query.values[1];
            /* matching device: load the third row after the first two are stored. */
            while (0) {}
            *(s128 *)&self->body.climbBox[2] = query.values[2];
            self->body.canClimb = true;
#endif
        }
        query.vtable = boss_PlaceVisitor_vtable;
    }
    {
        FallBoxQuery query;
        query.vtable = boss_PlaceVisitor_vtable;
        query.vtable = MGSMustDieVolumeVisitor_vtable;
        query.found = false;
        PlaceholderTable_visit(stagePlaceholders, &query);
        if (query.found) {
            *(s128 *)&self->body.fallBox[0] = query.values[0];
            *(s128 *)&self->body.fallBox[1] = query.values[1];
            self->body.canFall = true;
        }
        query.vtable = boss_PlaceVisitor_vtable;
    }
    SaveState *state = &D_00693A28;
    if (!state->radar)
        MGSRadarEntity_create(D_007003C0, &self->body.position, &self->body.direction);
    mgsCamera_addZonesFromPlaces();
    self->stage = mgsTasks_create();
    mgsStatus_create(self->stage, &self->body.health, &self->body.weapon, &self->body.slots[0].amount);
    self->body.line = laserSightApi_create(0, 0, 0xFF2040FF, 0x800000FF, 4, 0.1f);
    mgsPlayStatus_loadCurrent();
    restoreItems(self, state->ammo[0], state->ammo[1], state->ammo[2]);
    self->body.health = state->health;
    self->body.weapon = state->weapon;
    MGSPlayerBody_showWeapon(body);
}
