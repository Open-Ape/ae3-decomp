/* matching device: -fno-schedule-insns -fno-strict-aliasing for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void func_00221650();
void func_002BFC74();
void func_002C3EFC();
void func_002C5E18();
void func_00551760();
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

void MGSPlayerEntity_delete(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &MGSPlayerEntity_vtable;
    if (M2C_FIELD(arg0, u8 *, FIELD_7C7) != 0) {
        D_00693A44 = 0xA;
    } else {
        /* matching device: retain the component registers over the stores. */
        register s32 z asm("t6") = M2C_FIELD(arg0, s16 *, 0x252);
        register s32 x asm("t5") = M2C_FIELD(arg0, s16 *, 0x246);
        register s32 y asm("t4") = M2C_FIELD(arg0, s16 *, 0x24C);
        __asm__("" : "+r"(z), "+r"(x), "+r"(y));
        D_00693A28.x = x;
        D_00693A28.y = y;
        /* matching device: preserve the neighboring load and store order. */
        __asm__ volatile("" ::: "memory");
        D_00693A28.z = z;
        D_00693A28.a = (s32) M2C_FIELD(arg0, s32 *, 0x77C);
        /* matching device: reuse the component register for the final parameter. */
        register s32 last asm("t6") = M2C_FIELD(arg0, s32 *, 0x778);
        __asm__("" : "+r"(last));
        D_00693A28.b = last;
    }
    func_002C3EFC();
    func_002BFC74(M2C_FIELD(arg0, s32 *, 0x780));
    func_002C5E18(M2C_FIELD(arg0, s32 *, FIELD_800));
    func_00221650(0);
    D_00693D28 = 0;
    func_00551760(arg0 + 0x70);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    _ZdlPv(arg0);
}
