#include "common.h"

typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack the scalar lanes before combining the two halves. */
static inline Vec pair(f32 hi, f32 lo)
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
extern "C" u64 D_006A2F28;
struct Hit {
    u128 direction;
    u128 position;
    f32 scale;
    u128 item;
    u64 id;
    Hit(u128 d, u128 p, f32 s, u128 k, s32 part)
    {
        u64 value = D_006A2F28;
        /* matching device: keep the old serial in t3. */
        register u64 serial asm("t3") = value;
        /* matching device: read the hit part before the serial is advanced. */
        asm("" : "+r"(value) : "r"(part));
        D_006A2F28 = value + 1;
        direction = d;
        item = k;
        position = p;
        scale = s;
        id = serial;
    }
};
struct Methods {
    void *pad[6];
    s32 (*notify)(Obj *, Obj *, s32, const Hit &);
};
struct Message {
    Obj *owner;
    u128 position, velocity, direction;
};
struct Params {
    u8 pad00[0x40];
    u128 item;
    u8 pad50[0x30];
    Pair first;
    u8 padA0[0xC0];
    Pair second;
    u8 pad180[0x24];
    f32 power;
    f32 radius;
    u8 pad1AC[0x14];
    f32 scale;
};
struct Obj {
    Methods *methods;
    u8 pad04[0x5C];
    u128 position;
    u8 pad70[0x60];
    f32 timer;
    Params *params;
    u8 padD8[0x4];
    u8 queue[12];
    Obj *target;
    u8 padEC[0x14];
    Handle handle;
};

extern "C" {
/* matching device: these prototypes use the local layouts and differ from the definitions in type names only. */
Handle *func_00238C80(Handle *, u128, Pair *, u128, f32);
s32 func_00238D48(u128, Pair *);
void func_00239494(void *, u32, Message);
void func_0020AF68(Obj *);
void func_0028552C(List *, u128, Obj *, u8, f32);
void func_0044BE94(List *);
s32 func_001651E4(Handle *);
void func_00165220(Handle *);

void func_004F7910(Obj *self)
{
    if (self->timer < 0.0f) {
        List list;
        func_0028552C(&list, self->position, self, 4, self->params->radius);
        for (s32 i = 0; i < list.count; ++i) {
            Obj *target = list.entries[i].target;
            if (target == self)
                continue;
            /* matching device: read the hit part straight into its argument register. */
            register s32 part asm("a2") = list.entries[i].part;
            Vec high = pair(0.0f, 0.0f);
            Hit hit((u128)__builtin_mips5900_ppacw(high, high), self->position, self->params->power, self->params->item, part);
            target->methods->notify(target, self, part, hit);

            self->target = list.entries[i].target;
            Message message;
            u128 position = self->position;
            Vec up = __builtin_mips5900_ppacw(high, pair(1.0f, 0.0f));
            message.owner = self;
            message.position = position;
            message.velocity = (u128)up;
            message.direction = (u128)up;
            func_00239494(self->queue, 2, message);
        }
        Handle out;
        Pair params = self->params->first;
        Vec up = __builtin_mips5900_ppacw(pair(0.0f, 0.0f), pair(1.0f, 0.0f));
        func_00238C80(&out, self->position, &params, (u128)up, self->params->scale);
        params = self->params->second;
        func_00238D48(self->position, &params);
        func_0020AF68(self);
        if (func_001651E4(&self->handle))
            func_00165220(&self->handle);
        func_0044BE94(&list);
    }
}
}
