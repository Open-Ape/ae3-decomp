/* matching device: enable VU0 position arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

typedef struct { u128 a, b; } Name;
typedef struct { u16 index, generation; } Handle;
/* Layout inferred from the owner, timer, and event initialization. */
typedef struct { u8 pad[0x14]; u8 *data; u8 pad18[0x28]; f32 timer; s32 state; } Task;
typedef struct { void *table; u8 pad[0x3C]; f32 timer; int mode; u8 pad48[8]; } Event;
extern char D_0071C838[], D_006B6D70[];
extern "C" {
Name func_0035AB88(const char *);
void func_00378100(Event *, const Name *);
void func_003781D0(Task *, Event *);
void func_0037A6DC(f32 *, f32);
void func_0037A738(f32 *, f32);
f32 func_0037A6E4(f32 *);
}

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

static inline void notify(Task *self, f32 start)
{
    Event *e = (Event *)operator new(sizeof(Event));
    const Name &key = func_0035AB88(D_0071C838);
    func_00378100(e, &key);
    e->table = D_006B6D70;
    func_0037A6DC(&e->timer, start);
    func_003781D0(self, e);
}

extern char D_0071C888[];
extern "C" {
u128 func_0037A948();
Vec func_00359D08();
f32 func_0044C3A8(Vec);
u128 func_0047DACC(u128, f32);
void func_00165578(Handle *, const Name *, u128);
s32 func_001651E4(Handle *);
void *func_001652A8(u16 *);
s128 func_0044BD3C(f32, f32, f32, f32);

void func_006111E0(Task *self)
{
    func_0037A738(&self->timer, 1.0f);
    u8 *data = self->data;
    FIELD(data, f32, 0x2CC) = -2.8f;
    if (!self->state) {
        if (func_0037A6E4(&self->timer) > 0.2f) {
            u8 *data = self->data;
            (*(void (***)(void *, int))(data + 0x218))[0](data + 0x218, 1);
            self->state = 1;
        }
    } else if (self->state == 1 && func_0037A6E4((f32 *)(data + 0x230)) > 0.1f) {
        u8 *data = self->data;
        f32 zero = 0.0f;
        FIELD(data, f32, 0x2CC) = zero;
        (*(void (***)(void *, int))(data + 0x218))[0](data + 0x218, 0);
        u8 *p = self->data;
        {
            const Name &key = func_0035AB88(D_0071C888);
            Handle id;
            u128 pos = func_0037A948();

            Vec dir = func_00359D08();
            Vec v = __builtin_mips5900_vmulf(15, dir, 5.0f, dir);
            Vec sum = __builtin_mips5900_vadd(15, (Vec)pos, v, v);
            u128 at = func_0047DACC((u128)sum, func_0044C3A8(FIELD(p, Vec, 0xE0)));
            func_00165578(&id, &key, at);
            if (func_001651E4(&id)) {
                u8 *object = (u8 *)func_001652A8(&id.index);
                FIELD(object, s128, 0x40) = func_0044BD3C(1.0f, 1.0f, 1.0f, 0.8f);
            }
        }
        notify(self, zero);
    }
}
}
