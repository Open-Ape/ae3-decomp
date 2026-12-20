#include "common.h"
#include "m2c_macros.h"

/* Parameter order inferred from the 48-byte block passed to the query. */
typedef struct {
    s128 position, direction;
    s32 kind;
    f32 distance, angle;
    s32 flags;
} Params;

typedef float Vec __attribute__((vector_size(16)));
extern f32 D_00649790;
extern const s128 D_0070F490;
void *func_0032176C(void);
Vec func_003544E0(void);
/* The caller passes self and saves all four words of the result. */
s128 func_003392F8(void *);
s32 func_003531A4(void *, Params *, s32, u8);
s32 func_00352DA4(void *, s32);

void func_00339314(u8 *self)
{
    f32 time = D_00649790;
    void *mgr = func_0032176C();
    void *obj = M2C_FIELD(*(void **)mgr, void *(**)(void *, s128), 0x18)(mgr, D_0070F490);
    if (M2C_FIELD(self, s32 *, 0xC0) == 1 && time > 0.0f) {
        M2C_FIELD(self, s32 *, 0xC0) = 2;
        M2C_FIELD(*(void **)obj, void (**)(void *, s128), 8)(obj, 0);
    }
    if (M2C_FIELD(self, s32 *, 0xC0) && time > 0.2f)
        M2C_FIELD(self, s32 *, 0xC0) = 0;
    if (!M2C_FIELD(self, s32 *, 0xC0) && time <= 0.2f) {
        Params p;
        s128 dir = (s128)func_003544E0();
        p.position = func_003392F8(self);
        p.direction = dir;
        p.kind = 4;
        p.distance = 350.0f;
        p.angle = 0.05235987157f;
        p.flags = 0;
        func_003531A4(self + 0x9C, &p, 1, 1);
        if (M2C_FIELD(self, s32 *, 0xA4) > 0) {
            void *entry = (void *)func_00352DA4(self + 0x9C, 0);
            if (entry)
                M2C_FIELD(*(void **)obj, void (**)(void *, s128), 8)(obj, M2C_FIELD(entry, s128 *, 0x20));
        }
        M2C_FIELD(self, s32 *, 0xC0) = 1;
    }
}
