#include "common.h"

typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack the scalar lanes before combining the two halves. */
static inline Vec packPair(f32 hi, f32 lo)
{
    Vec result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(hi), "r"(lo));
    return result;
}

/* Layout and field names inferred from the parameter copies and calls. */
struct Obj;
struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Entry { Obj *target; s32 part; };
struct List { Entry *entries; s32 count; u8 status; };
struct Hit {
    u128 direction, position;
    f32 scale;
    u128 item;
    u64 id;
};
struct Methods {
    void *pad[6];
    s32 (*notify)(Obj *, Obj *, s32, Hit *);
};
struct Player { u8 pad[0x10]; void *anchor; };
struct Params {
    u8 pad00[0x40];
    Pair first;
    u8 pad60[0xA0];
    Pair second;
    u8 pad120[0x74];
    f32 radius;
    u8 pad198[0x8];
    f32 scale;
};
struct Obj {
    Methods *methods;
    u8 pad04[0x54];
    u8 anchor[8];
    u128 position;
    u8 pad70[0x20];
    Params *params;
    u8 pad94[0x5C];
    Obj *source;
    u8 padF4[0x4];
    Player *player;
    u8 padFC[0x1C];
    s32 state;
    u8 pad11C[0x4];
    u64 id;
};

extern "C" {
Handle *func_00238C80(Handle *, u128, Pair *, u128, f32);
s32 func_00238D48(u128, Pair *);
void func_0028552C(List *, u128, f32, Obj *, u8);
void func_0044BE94(List *);
s32 func_00221668(Obj *);
void func_0035AB88(Pair *, const char *);
s32 func_00276B68(Player *, Pair *, u8, s32, f32);
void func_002767F4(Player *);
f32 func_002773D4(Player *, s32, s32);
void func_0027651C(Player *, u8);
extern const char D_006E9D38[];

void func_004F9E48(Obj *self)
{
    if (self->state != 1)
        return;

    List list;
    func_0028552C(&list, self->position, self->params->radius, self->source, 4);
    for (s32 i = 0; i < list.count; ++i) {
        if (!func_00221668(list.entries[i].target))
            continue;

        Hit hit;
        hit.direction = 0;
        u64 id = self->id;
        /* matching device: share the floating zero between the payload, vector pack and playback call. */
        register s32 bits asm("s2") = 0;
        asm("" : "+r"(bits) : : "memory");
        union { s32 i; f32 f; } value;
        value.i = bits;
        f32 zero = value.f;
        hit.item = 0;
        hit.id = id;
        u128 pos = self->position;
        hit.scale = zero;
        Obj *target = list.entries[i].target;
        hit.position = pos;
        s32 part = list.entries[i].part;
        if ((target->methods->notify(target, self, part, &hit) ^ 1) == 0) {
            Handle out;
            Vec up = __builtin_mips5900_ppacw(packPair(zero, zero), packPair(1.0f, zero));
            Pair pair = self->params->first;
            func_00238C80(&out, self->position, &pair, (u128)up, self->params->scale);
            pair = self->params->second;
            func_00238D48(self->position, &pair);

            Player *player = self->player;
            func_0035AB88(&pair, D_006E9D38);
            if (func_00276B68(player, &pair, 1, 0, zero))
                func_002767F4(player);
            func_002773D4(player, 0, 0);
            self->player->anchor = self->anchor;
            func_0027651C(self->player, 1);
            self->state = 2;
        }
    }
    func_0044BE94(&list);
}
}
