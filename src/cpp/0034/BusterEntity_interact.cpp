#include "game/entity/BusterEntity.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

namespace {

/* Layouts inferred from the calls and the field accesses below. */
typedef float Vec __attribute__((vector_size(16)));
struct FloatVector { f32 x, y, z, w; } __attribute__((aligned(16)));
struct WordVector { s32 x, y, z, w; } __attribute__((aligned(16)));
typedef simd::Octaword Name;
struct Params;
struct Descriptor;

}

extern "C" {
void MotionPart_construct(Params *);
void MotionClip_construct(Descriptor *, const Name *, const Params *);
}

namespace {

struct Params {
    f32 a, b, c;
    Params() { MotionPart_construct(this); }
};
struct Descriptor {
    Name name;
    f32 params[3];
    u8 pad[0x14];
    Descriptor(const Name &n, const Params &p) { MotionClip_construct(this, &n, &p); }
};
struct Control { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Control *control; };

/* The search volume: a point, a direction and four shape values. */
struct Cone {
    Vec position;
    WordVector direction;
    s32 limit;
    f32 radius, angle, height;
};
struct Targets {
    u8 pad[8];
    s32 count;
    u8 padC[12];
    s32 type;
};
struct Body {
    u8 pad[0x40C];
    Targets *targets;
};
struct Holder { u8 pad[0x40]; Body *body; };
struct Link { u8 pad[8]; s32 id; };

}

extern "C" {
extern f32 game_pictureRate;
extern const s128 D_00712A50; /* "main_player" */
extern const char D_00712A60[], D_00712A68[];
extern const Matrix D_00697C40;
s32 AimList_findTargets(Targets *, const Cone *, s32, s32);
Entity *getPlayer();
s32 player_getCharacter();
s32 player_getCostume();
Name playerFile_make(const char *, s32, s32, const char *);
void *MotionPlayer_clearQueue(s32);
Node *MotionPlayer_queueMotion(void *, Descriptor *, s32, f32);
void Model_setContext(void *, s32);

/* Starts the object once: looks for targets in front of it, places the player, starts its timer and shows it. */
void BusterEntity_interact(BusterEntity *self)
{
    if (self->found)
        return;
    s32 one = 1;
    Body *body = ((Holder *)self->owner)->body;
    Cone cone;
    /* The position with its Y word replaced by the height. */
    s128 low, point = self->path.value;
    f32 height = self->height.value;
    s128 upper = m2c_ee_pcpyud(point, point);
    /* matching device: replace the Y word without converting the float; the result reuses the point's register. */
    asm("pextlw %0,%1,%0" : "=r"(low) : "r"(height), "0"(point));
    point = m2c_ee_pcpyld(upper, low);
    Targets *targets = body->targets;
    cone.position = (Vec)point;
    /* matching device: the direction is read as four floats and stored as four words. The types decide which
       of the stores below each access is ordered against. */
    s128 direction;
    *(FloatVector *)&direction = *(FloatVector *)&self->direction;
    cone.direction = *(WordVector *)&direction;
    cone.limit = 8;
    cone.radius = 8.0f;
    cone.angle = 3.1415923f;
    cone.height = 16.0f;
    targets->type = 18;
    AimList_findTargets(targets, &cone, one, one);
    if (body->targets->count <= 0)
        return;
    MainPlayerPart *player = (MainPlayerPart *)getPlayer()->query(D_00712A50);
    player->virtual_14(0, &D_00697C40);
    self->countdown = (s32)(game_pictureRate * 60.499996f * 0.016666666f);
    s32 index = player_getCharacter();
    Name name;
    name = playerFile_make(D_00712A68, index, player_getCostume(), D_00712A60);
    Descriptor desc(name, Params());
    MotionPlayer_queueMotion(MotionPlayer_clearQueue(((Link *)self->model.player)->id), &desc, 0, 1.0f)->control->enabled = one;
    Model_setContext(self->model.model, 13);
    self->runsAlways = true;
    self->model.visible = true;
    self->model.remaining = 0;
    self->found = true;
}
}
