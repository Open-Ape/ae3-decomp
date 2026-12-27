/* matching device: -fno-schedule-insns -fno-strict-aliasing for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSPlayerEntity.h"

void _ZdlPv(void *);
void setPlayer();
void laserSightApi_delete();
void mgsPlayStatus_storeCurrent();
void mgsTasks_destroy();
void MGSPlayerBody_destruct();
typedef struct { u8 pad[16]; s32 x, y, z, a, b; } Params;
extern Params D_00693A28;
extern s32 D_00693A44;
extern s32 D_00693D28;
extern M2C_UNK Entity_vtable;
extern M2C_UNK MGSPlayerEntity_vtable;

/* Fields that sit lower in the Japanese class; named after their offset in the other versions. */
#ifdef VERSION_SCPS_15096
enum { FIELD_7C7 = 0x7C3, FIELD_800 = 0x7F0 };
#else
enum { FIELD_7C7 = 0x7C7, FIELD_800 = 0x800 };
#endif

void MGSPlayerEntity_delete(MGSPlayerEntity *self) {
    self->vtable = &MGSPlayerEntity_vtable;
    if (M2C_FIELD(self, u8 *, FIELD_7C7) != 0) {
        D_00693A44 = 0xA;
    } else {
        /* matching device: retain the component registers over the stores. */
        register s32 z asm("t6") = self->body.slots[3].amount;
        register s32 x asm("t5") = self->body.slots[1].amount;
        register s32 y asm("t4") = self->body.slots[2].amount;
        __asm__("" : "+r"(z), "+r"(x), "+r"(y));
        D_00693A28.x = x;
        D_00693A28.y = y;
        /* matching device: preserve the neighboring load and store order. */
        __asm__ volatile("" ::: "memory");
        D_00693A28.z = z;
        D_00693A28.a = (s32) self->body.health;
        /* matching device: reuse the component register for the final parameter. */
        register s32 last asm("t6") = self->body.weapon;
        __asm__("" : "+r"(last));
        D_00693A28.b = last;
    }
    mgsPlayStatus_storeCurrent();
    laserSightApi_delete((s32)self->body.line);
    mgsTasks_destroy(M2C_FIELD(self, s32 *, FIELD_800));
    setPlayer(0);
    D_00693D28 = 0;
    MGSPlayerBody_destruct((u8 *)self + 0x70);
    self->vtable = &Entity_vtable;
    _ZdlPv(self);
}
