#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector operations and vf0 supplies the constant vector. */
typedef float V __attribute__((vector_size(16)));
register V unit asm("vf0");

static inline V normalize(V v)
{
    V d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline V negate(V v)
{
    V zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

/* Layout and field names inferred from the parameter copies and calls. */
struct Obj;
struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Entry { Obj *target; s32 part; };
struct List { Entry *entries; s32 count; u8 status; };
struct Hit {
    s128 direction;
    s128 position;
    f32 scale;
    s128 item;
    u64 id;
};
struct Methods {
    void *pad[6];
    s32 (*notify)(Obj *, Obj *, s32, Hit *);
};
struct Message {
    Obj *owner;
    s128 position;
    s128 velocity, direction;
};
struct Params {
    u8 pad00[0x40];
    s128 item;
    u8 pad50[0x10];
    Pair first;
    u8 pad80[0x80];
    Pair second;
    u8 pad120[0x60];
    f32 radius;
    f32 power;
    u8 pad188[0x18];
    f32 scale;
};
struct Obj {
    Methods *methods;
    u8 pad04[0x44];
    u32 type;
    u8 pad4C[0x14];
    s128 position;
    u8 pad70[0x20];
    V velocity;
    u8 padA0[0x50];
    Params *params;
    u8 padF4[0x4];
    u8 queue[12];
    Obj *target;
    u8 pad108[0xC];
    Obj *source;
    u8 pad118[0x4];
    f32 speed;
    u8 pad120[0x8];
    u64 id;
    u8 active;
    u8 pad131[0xF];
    s128 normal;
};

extern "C" {
Handle *func_00238C80(Handle *, s128, Pair *, V, f32);
s32 func_00238D48(s128, Pair *);
void func_00239494(void *, u32, Message);
void func_0020AF68(Obj *);
void func_0028552C(List *, s128, Obj *, u8, f32);
void func_0044BE94(List *);
extern s8 D_0072D410;
extern u32 D_0072D408;
void func_0020AE18(u32 *, s32, s32, s32, s32, s32, s32, s32, s32);

void func_004F6BD0(Obj *self)
{
    List list;
    Hit hit;
    s32 found = 0;
    Obj *source = self->source;
    s128 center = self->position;
    func_0028552C(&list, center, source, 4, self->params->radius);
    for (s32 i = 0; i < list.count; ++i) {
        if (!D_0072D410) {
            func_0020AE18(&D_0072D408, 6, 4, 3, 2, 5, 0, 0, 0);
            D_0072D410 = 1;
        }
        Obj *target = list.entries[i].target;
        if (target == self)
            continue;
        if ((D_0072D408 & (1 << target->type)) == 0)
            continue;
        s32 part = list.entries[i].part;
        f32 power = self->params->power;
        s128 item = self->params->item;
        V direction = normalize(self->velocity);
        s128 position = self->position;
        u64 id = self->id;
        hit.direction = (s128)direction;
        hit.position = position;
        hit.scale = power;
        hit.item = item;
        hit.id = id;
        s32 result = target->methods->notify(target, self, part, &hit);
        if (result) {
            self->target = list.entries[i].target;
            found = 1;
        }
    }
    if (found) {
        Handle out;
        Pair pair = self->params->first;
        func_00238C80(&out, self->position, &pair, negate(self->velocity), self->params->scale);
        pair = self->params->second;
        func_00238D48(self->position, &pair);
        Message message;
        message.owner = self;
        message.position = self->position;
        message.velocity = (s128)__builtin_mips5900_vmulf(15, self->velocity, self->speed, self->velocity);
        message.direction = (s128)self->velocity;
        func_00239494(self->queue, 2, message);
        func_0020AF68(self);
    } else if (self->active) {
        Handle out;
        Pair pair = self->params->first;
        func_00238C80(&out, self->position, &pair, (V)self->normal, self->params->scale);
        pair = self->params->second;
        func_00238D48(self->position, &pair);
        Message message;
        message.owner = self;
        message.position = self->position;
        message.velocity = (s128)__builtin_mips5900_vmulf(15, self->velocity, self->speed, self->velocity);
        message.direction = (s128)self->normal;
        func_00239494(self->queue, 3, message);
        func_0020AF68(self);
    }
    func_0044BE94(&list);
}
}
