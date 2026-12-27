/* The constructor of Akie at the travel station. It stands beside trap_functions.cpp because it matches only when the members
 * are filled in directly, without the constructors of their classes. */
#include "game/scripts/names.h"
#include "game/scripts/travel_station.h"
#include "game/models/puppet.h"
#include "m2c_ee_packed.h"

typedef float Floats __attribute__((vector_size(16)));
/* matching device: x, y and z of this register are always 0, w is 1. */
register Floats unit asm("vf0");

/* matching device: as plain numbers the halves of a name conflict with all other loads and stores. */
struct PlainName {
    s128 lo, hi;
};
#define PLAIN(name) (*(const PlainName *)&(name))

extern "C" {
void Entity_construct_base(Entity *self, const char *className, s32 size, const simd::Octaword &name, s32 kind);
void Octaword_fromText(PlainName *name, const char *text);
void *_Znwj(u32 size);
/* Puppet_construct with the vectors and names as plain numbers */
void constructPuppet(Puppet *puppet, Entity *owner, s128 position, s128 direction, const PlainName *model, const PlainName *motion) __asm__("Puppet_construct");
void _ZN8Animator19reservePostureArrayEi(void *animator, s32 count);
s32 Animator_lookUpNode(void *animator, const PlainName *node, s32 unused);
/* "TravelDemoManager", the class name of both classes. matching device: in quotes it would move the other constants of this
 * file away from their borders of 16 bytes. */
extern const char D_0071D150[];
extern const void *const StationAkieEntity_vtable[];
extern const void *const StationAkiePart_vtable[];
}

static inline Floats normalized(Floats v)
{
    Floats t = __builtin_mips5900_vmul(15, v, v, v);
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    t = __builtin_mips5900_vaddbc(15, t, t, 4, t);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, t, 1));
    return __builtin_mips5900_vmulf(15, v, q, v);
}

extern "C" void StationAkieEntity_construct(StationAkieEntity *self, const simd::Octaword &name)
{
    PlainName names[2];

    Entity_construct_base(self, D_0071D150, sizeof(StationAkieEntity), name, ENTITY_GIMMICK);
    self->part.owner = self;
    self->still = false;
    *(const void **)self = StationAkieEntity_vtable;
    *(const void **)&self->part = StationAkiePart_vtable;
    s128 position = m2c_ee_vec4_bits(45.0f, 0, -82.0f, 1.0f);
    s128 toRoom = m2c_ee_vec4_bits(-1.0f, 0, 1.5f, 0);
    Floats unitToRoom = normalized((Floats)toRoom);
    s128 direction = (s128)unitToRoom;
    PlainName *key = &names[1];
    Octaword_fromText(&names[0], "npc_aki_std");
    (PlainName &)self->nextMotion = names[0];
    Puppet *created = (Puppet *)_Znwj(sizeof(Puppet));
    names[0] = PLAIN(NAME32("npc_aki_std"));
    *key = PLAIN(NAME32("npc_aki"));
    constructPuppet(created, self, position, direction, key, &names[0]);
    self->puppet = created;
    _ZN8Animator19reservePostureArrayEi(Puppet_getAnimator(created), 200);
    Puppet *puppet = self->puppet;
    self->frames = 0;
    puppet->layers[0].blendTime = 0.4f;
    /* matching device: the upper half of the size is packed first, in this register. */
    register s128 zw asm("t6");
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(1.1f));
    s128 xy = m2c_ee_ppacw_bits(1.1f, 1.1f);
    *(s128 *)&puppet->scale = m2c_ee_ppacw_bits(zw, xy);
    self->talkTime = 0.0f;
    self->turn = 0.0f;
    puppet->layers[0].loops = true;
    void *animator = Puppet_getAnimator(puppet);
    Octaword_fromText(key, "jnt_spin2");
    self->spine = Animator_lookUpNode(animator, key, 0);
    Octaword_fromText(key, "jnt_neck");
    self->neck = Animator_lookUpNode(animator, key, 0);
    Octaword_fromText(key, "jnt_head");
    self->head = Animator_lookUpNode(animator, key, 0);
}
