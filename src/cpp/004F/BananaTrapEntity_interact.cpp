#include "game/entity/BananaTrapEntity.h"

typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack the scalar lanes before combining the two halves. */
static inline Vec packPair(f32 hi, f32 lo)
{
    Vec result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(hi), "r"(lo));
    return result;
}

struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Entry { Entity *target; s32 part; };
struct List { Entry *entries; s32 count; u8 status; };
/* onHit: its result is a number here, not true or false. */
struct Methods {
    void *pad[6];
    s32 (*notify)(Entity *, Entity *, s32, const Hit *);
};
struct Player { u8 pad[0x10]; void *anchor; };

extern "C" {
Handle *func_00238C80(Handle *, u128, Pair *, u128, f32);
s32 func_00238D48(u128, Pair *);
void func_0028552C(List *, u128, f32, Entity *, u8);
void func_0044BE94(List *);
s32 isPlayer(Entity *);
void Octaword_fromText(Pair *, const char *);
s32 func_00276B68(Player *, Pair *, u8, s32, f32);
void func_002767F4(Player *);
f32 func_002773D4(Player *, s32, s32);
void func_0027651C(Player *, u8);
extern const char D_006E9D38[];

/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
void BananaTrapEntity_interact(BananaTrapEntity *self)
{
    if (self->phase != 1)
        return;

    List list;
    func_0028552C(&list, (u128)self->location, self->params->radius, self->source, 4);
    for (s32 i = 0; i < list.count; ++i) {
        if (!isPlayer(list.entries[i].target))
            continue;

        Hit hit;
        (u128 &)hit.direction = 0;
        u64 id = self->serial;
        /* matching device: share the floating zero between the payload, vector pack and playback call. */
        register s32 bits asm("s2") = 0;
        asm("" : "+r"(bits) : : "memory");
        union { s32 i; f32 f; } value;
        value.i = bits;
        f32 zero = value.f;
        hit.kind = 0;
        hit.serial = id;
        u128 pos = (u128 &)self->location;
        hit.power = zero;
        Entity *target = list.entries[i].target;
        (u128 &)hit.position = pos;
        s32 part = list.entries[i].part;
        if (((*(Methods **)target)->notify(target, self, part, &hit) ^ 1) == 0) {
            Handle out;
            Vec up = __builtin_mips5900_ppacw(packPair(zero, zero), packPair(1.0f, zero));
            Pair pair = (const Pair &)self->params->hitEffect;
            func_00238C80(&out, (u128 &)self->location, &pair, (u128)up, self->params->scale);
            pair = (const Pair &)self->params->hitSound;
            func_00238D48((u128)self->location, &pair);

            Player *player = (Player *)self->model;
            Octaword_fromText(&pair, D_006E9D38);
            if (func_00276B68(player, &pair, 1, 0, zero))
                func_002767F4(player);
            func_002773D4(player, 0, 0);
            ((Player *&)self->model)->anchor = &self->listenerTable;
            func_0027651C((Player *)self->model, 1);
            self->phase = 2;
        }
    }
    func_0044BE94(&list);
}
}
