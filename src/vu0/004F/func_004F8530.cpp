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
    u128 direction;
    u128 position;
    f32 scale;
    u128 item;
    u64 id;
};
struct Methods {
    void *pad[6];
    s32 (*notify)(Obj *, Obj *, s32, Hit *);
};
struct Message {
    Obj *owner;
    u128 position, velocity, direction;
    Message(Obj *o, u128 p, u128 v, u128 d) : owner(o), position(p), velocity(v), direction(d) {}
};
struct Params {
    u8 pad00[0x60];
    u128 item;
    u8 pad70[0x10];
    Pair first;
    u8 padA0[0x20];
    Pair impact;
    u8 padE0[0x60];
    Pair second;
    u8 pad160[0x20];
    Pair effect;
    u8 pad1A0[0x24];
    f32 power;
    u8 pad1C8[0xC];
    f32 scale;
    f32 radius;
};
struct Obj {
    Methods *methods;
    u8 pad04[0x2C];
    V center;
    u8 pad40[0x20];
    u128 position;
    V previous;
    u128 direction;
    u8 pad90[0x10];
    u128 velocity;
    u8 padB0[0x85];
    u8 active;
    bool sent;
    u8 pad137[0x1];
    s32 count;
    Params *params;
    u8 pad140[0x4];
    u8 queue[12];
    Obj *target;
    u8 pad154[0x4];
    Obj *source;
    u8 pad15C[0xC];
    u8 blocked;
    u8 pad169[0x7];
    u128 normal;
};

extern "C" {
Handle *func_00238C80(Handle *, u128, Pair *, V, f32);
s32 func_00238D48(u128, Pair *);
void func_00239494(void *, u32, Message);
void func_0020AF68(Obj *);
void func_0028552C(List *, u128, f32, Obj *, u8);
void func_0044BE94(List *);
void func_004F8C60(Obj *, V);
extern volatile u64 D_006A2F28;

static inline u64 nextSerial()
{
    /* matching device: the volatile read orders this load after the part load, and the pin keeps the result in t2. */
    u64 next = *(volatile u64 *)&D_006A2F28;
    register u64 serial asm("t2") = next;
    ++next;
    *(u64 *)&D_006A2F28 = next;
    return serial;
}

void func_004F8530(Obj *self)
{
    if (!self->active)
        return;
    List list;
    s32 impact = 0;
    s32 found = 0;
    Obj *last = 0;
    Obj *source = self->source;
    u128 center = self->position;
    func_0028552C(&list, center, self->params->radius, source, 4);
    for (s32 i = 0; i < list.count; ++i) {
        Obj *target = list.entries[i].target;
        if (target == self)
            continue;
        /* matching device: the volatile read keeps the part load ahead of the serial load. */
        s32 part = *(volatile s32 *)&list.entries[i].part;
        Params *params = self->params;
        Methods *methods = target->methods;
        u128 direction = self->direction;
        f32 power = params->power;
        u128 position = self->position;
        u128 item = params->item;
        u64 id = nextSerial();
        Hit hit;
        hit.direction = direction;
        hit.item = item;
        hit.position = position;
        hit.scale = power;
        hit.id = id;
        s32 result = methods->notify(target, self, part, &hit);
        if ((result ^ 1) == 0) {
            impact = found = 1;
            self->target = last = list.entries[i].target;
        }
        if ((result ^ 3) == 0) {
            found = 1;
            last = list.entries[i].target;
        }
    }
    if (impact) {
        Handle out;
        Pair pair = self->params->impact;
        func_00238C80(&out, self->position, &pair, negate((V)self->direction), self->params->scale);
        pair = self->params->effect;
        func_00238D48(self->position, &pair);
        Message message(self, self->position, self->velocity, self->direction);
        func_00239494(self->queue, 2, message);
        self->active = 0;
        func_0020AF68(self);
    } else if (found) {
        if (!self->sent) {
            Handle out;
            Pair pair = self->params->first;
            func_00238C80(&out, self->position, &pair, (V)self->direction, self->params->scale);
            pair = self->params->second;
            func_00238D48(self->position, &pair);
            self->sent = true;
        }
        V delta = __builtin_mips5900_vsub(15, self->previous, last->center, self->previous);
        func_004F8C60(self, normalize(delta));
        self->active = 0;
    } else if (self->blocked) {
        if (!self->sent) {
            Handle out;
            Pair pair = self->params->first;
            func_00238C80(&out, self->position, &pair, negate((V)self->normal), self->params->scale);
            pair = self->params->second;
            func_00238D48(self->position, &pair);
            self->sent = true;
        }
        Message message(self, self->position, self->velocity, self->normal);
        if (self->count == 0 && self->active == 1)
            func_00239494(self->queue, 3, message);
        self->active = 0;
    }
    func_0044BE94(&list);
}
}
