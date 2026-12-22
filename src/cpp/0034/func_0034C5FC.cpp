#include "common.h"
#include "m2c_ee_packed.h"

namespace {

/* Layouts inferred from the calls and the field accesses below. */
typedef float Vec __attribute__((vector_size(16)));
struct FloatVector { f32 x, y, z, w; } __attribute__((aligned(16)));
struct WordVector { s32 x, y, z, w; } __attribute__((aligned(16)));
struct Name { s128 lo, hi; };
struct Params;
struct Descriptor;

}

extern "C" {
void func_0031AD24(Params *);
void func_0031AE68(Descriptor *, const Name *, const Params *);
}

namespace {

struct Params {
    f32 a, b, c;
    Params() { func_0031AD24(this); }
};
struct Descriptor {
    Name name;
    f32 params[3];
    u8 pad[0x14];
    Descriptor(const Name &n, const Params &p) { func_0031AE68(this, &n, &p); }
};
struct Control { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Control *control; };
struct Matrix;
struct Player;
struct PlayerMethods { u8 pad[0x14]; void (*place)(Player *, s32, const Matrix *); };
struct Player { PlayerMethods *vt; };
struct Registry;
struct RegistryMethods { u8 pad[8]; Player *(*find)(Registry *, s128); };
struct Registry { RegistryMethods *vt; };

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
struct Object {
    u8 pad[0x50];
    bool visible;
    u8 pad51[7];
    void *state;
    Link *link;
    u8 pad60[8];
    bool active;
    s32 frame;
    u8 pad70[0x30];
    s128 position;
    u8 padB0[0x2C];
    f32 height;
    u8 padE0[0x10];
    FloatVector direction;
    u8 pad100[14];
    bool started;
    s32 timer;
    Holder *holder;
};

}

extern "C" {
extern f32 D_00635484;
extern const s128 D_00712A50;
extern const char D_00712A60[], D_00712A68[];
extern const Matrix D_00697C40;
s32 func_003531A4(Targets *, const Cone *, s32, s32);
Registry *func_00221644();
s32 func_00350970();
s32 func_00350988();
Name func_00350C18(const char *, s32, s32, const char *);
void *func_0031B15C(s32);
Node *func_0031AF8C(void *, Descriptor *, s32, f32);
void func_0026B524(void *, s32);

/* Starts the object once: looks for targets in front of it, places the player, starts its timer and shows it. */
void func_0034C5FC(Object *self)
{
    if (self->started)
        return;
    s32 one = 1;
    Body *body = self->holder->body;
    Cone cone;
    /* The position with its Y word replaced by the height. */
    s128 low, point = self->position;
    f32 height = self->height;
    s128 upper = m2c_ee_pcpyud(point, point);
    /* matching device: replace the Y word without converting the float; the result reuses the point's register. */
    asm("pextlw %0,%1,%0" : "=r"(low) : "r"(height), "0"(point));
    point = m2c_ee_pcpyld(upper, low);
    Targets *targets = body->targets;
    cone.position = (Vec)point;
    /* matching device: the direction is read as four floats and stored as four words. The types decide which
       of the stores below each access is ordered against. */
    s128 direction;
    *(FloatVector *)&direction = self->direction;
    cone.direction = *(WordVector *)&direction;
    cone.limit = 8;
    cone.radius = 8.0f;
    cone.angle = 3.1415923f;
    cone.height = 16.0f;
    targets->type = 18;
    func_003531A4(targets, &cone, one, one);
    if (body->targets->count <= 0)
        return;
    Registry *registry = func_00221644();
    Player *player = registry->vt->find(registry, D_00712A50);
    player->vt->place(player, 0, &D_00697C40);
    self->timer = (s32)(D_00635484 * 60.499996f * 0.016666666f);
    s32 index = func_00350970();
    Name name;
    name = func_00350C18(D_00712A68, index, func_00350988(), D_00712A60);
    Descriptor desc(name, Params());
    func_0031AF8C(func_0031B15C(self->link->id), &desc, 0, 1.0f)->control->enabled = one;
    func_0026B524(self->state, 13);
    self->visible = true;
    self->active = true;
    self->frame = 0;
    self->started = true;
}
}
