// func_004FAC40: collects what a moving object touches, offers each target a hit, and reacts to the last accepted one.
// Field names are inferred from their use.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins and vf0 supplies the constant vector. */
typedef float V __attribute__((vector_size(16)));
register V unit asm("vf0");

static inline V Negate(V v)
{
    V zero = __builtin_mips5900_vsub(15, unit, unit, v);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline V Normalize(V v)
{
    V d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

struct Obj;
struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Hit {
    u128 direction;
    u128 position;
    f32 power;
    u128 name;
    u64 key;
};
struct Target;
struct TargetMethods {
    void *pad[6];
    s32 (*hit)(Target *, Obj *, s32, Hit *);
};
struct Target {
    TargetMethods *methods;
    u8 pad04[0x44];
    s32 kind;
};
struct Entry { Target *target; s32 part; };
struct List { Entry *entries; s32 count; u8 status; };
struct Queue { u8 pad[8]; u32 type; Target *target; void *listener; };
struct Message {
    Obj *owner;
    u128 position;
    V velocity, direction;
};
struct Params {
    u8 pad00[0x40];
    u128 name;
    u8 pad50[0x10];
    Pair first;
    u8 pad80[0x100];
    Pair second;
    u8 pad1A0[0x70];
    f32 radius;
    f32 power;
    u8 pad218[4];
    f32 effectScale;
};
struct Obj {
    u8 pad00[0x70];
    u128 position;
    u8 pad80[0x10];
    V direction;
    f32 speed;
    u8 padA4[9];
    u8 active;
    u8 padAE[2];
    Target *owner;
    u8 padB4[0x29C];
    Params *params;
    u8 pad354[4];
    Queue queue;
    u8 pad36C[4];
    u64 key;
};

static inline bool Is(s32 value, s32 wanted) { return value == wanted; }

extern "C" {
void func_0028552C(List *, u128, void *, u8, f32);
void func_0044BE94(List *);
/* matching device: the direction is passed as a float vector; the definition takes u128. */
Handle *func_00238C80(Handle *, u128, Pair *, V, f32);
s32 func_00238D48(u128, Pair *);
void func_00239494(Queue *, u32, Message);
void func_0020AF68(Obj *);

void func_004FAC40(Obj *self)
{
    if (!self->active)
        return;
    bool found = false;
    List list;
    Hit hit;
    Target *owner = self->owner;
    func_0028552C(&list, self->position, owner, 4, self->params->radius);
    for (s32 i = 0; i < list.count; ++i) {
        Target *target = list.entries[i].target;
        if (target == (Target *)self || target == self->owner || target->kind == 7)
            continue;
        s32 part = list.entries[i].part;
        /* Read every field of the hit before storing any of them. */
        f32 power = self->params->power;
        u128 name = self->params->name;
        V direction = Normalize(self->direction);
        u128 position = self->position;
        u64 key = self->key;
        hit.direction = (u128)direction;
        hit.position = position;
        hit.power = power;
        hit.name = name;
        hit.key = key;
        s32 result = target->methods->hit(target, self, part, &hit);
        if (Is(result, 1) || Is(result, 3) || Is(result, 2)) {
            found = true;
            self->queue.target = list.entries[i].target;
        }
    }
    if (found) {
        Handle out;
        Pair pair = self->params->first;
        func_00238C80(&out, self->position, &pair, Negate(self->direction),
                      self->params->effectScale);
        pair = self->params->second;
        func_00238D48(self->position, &pair);
        Message message;
        message.owner = self;
        message.position = self->position;
        message.velocity = __builtin_mips5900_vmulf(15, self->direction, self->speed, self->direction);
        message.direction = self->direction;
        func_00239494(&self->queue, 2, message);
        func_0020AF68(self);
    }
    func_0044BE94(&list);
}
}
