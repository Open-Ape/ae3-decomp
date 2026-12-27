/* matching device: use -mvu0-use-vf1-vf31 for the position difference. */
#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

typedef float Vec __attribute__((vector_size(16)));

void *_Znwj(u32);
void ScrollConsole_print(void *, const char *, ...);
void *scrollConsoles_find(const char *);
int getGenie(void);
void Octaword_fromText(void *, const char *);
s32 SHandle_h2p(s32);
void EntityState_construct_base(void *, void *);
void EntityState_changeTo(void *, void *);
void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
u128 getPlayerPosition(void);
s32 MessagePipe_takeText(s32, const char *);
f32 TrapConfig_getNumber(s32, s32 *);
f32 Vector_dot(Vec, Vec);

extern s32 D_00699A00;
extern u8 State_including_for_inrange_vtable[], State_warpout_vtable[];
extern s32 D_0071B2A0;
extern char D_0071B2B8[], D_0071B2C0[], D_0071B2C8[], D_0071B320[], D_0071B338[];

/* matching device: preserve the two delay instructions before sqrt.s. */
static inline f32 Root(f32 x)
{
    f32 result;
    __asm__ volatile("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

/* Both paths construct an object from a name, set its fields and attach it to self. */
void State_waiting_for_inrange_onUpdate(void *self)
{
    QuadwordPair name;
    /* matching device: keep the format argument in a1 at the common call. */
    register const char *format asm("a1");
    /* matching device: hold the packed value across the two initialization calls. */
    register u128 packed asm("s1");
    /* matching device: keep the output pointer in a0 before the format call. */
    register void *output asm("a0");
    s32 near = 0;
    u8 *object;
    f32 *timer = &M2C_FIELD(self, f32 *, 0x44);
    u8 *body;

    Timer_advance(timer, 1.0f);
    body = M2C_FIELD(M2C_FIELD(self, void **, 0x14), u8 **, 0x14);
    Timer_advance((f32 *)(body + 0x650), M2C_FIELD(body, f32 *, 0x160));
    if (getGenie() != 0) {
        Vec a = M2C_FIELD(getGenie(), Vec *, 0x30);
        Vec b = M2C_FIELD(M2C_FIELD(M2C_FIELD(self, void **, 0x14), void **, 0x14), Vec *, 0x30);
        Vec delta = __builtin_mips5900_vsub(15, a, b, a);
        f32 distance = Root(Vector_dot(delta, delta));
        /* matching device: load the context before forming the key address. */
        register s32 context asm("a0") = D_00699A00;
        __asm__ volatile("" : : "r"(context));
        if (distance < TrapConfig_getNumber(context, &D_0071B2A0)) {
            near = 1;
        }
    }

    body = M2C_FIELD(M2C_FIELD(self, void **, 0x14), u8 **, 0x14);
    if (MessagePipe_takeText((s32)(body + 0x864), D_0071B2B8)) {
        object = _Znwj(0x50);
        Octaword_fromText(&name, D_0071B2B8);
        EntityState_construct_base(object, &name);
        M2C_FIELD(object, u8 **, 0) = State_warpout_vtable;
        Timer_set((f32 *)(object + 0x40), 0.0f);
        Timer_set((f32 *)(object + 0x44), 0.0f);
        M2C_FIELD(object, _Bool *, 0x48) = 0;
        output = (void *)SHandle_h2p((s32)scrollConsoles_find(D_0071B2C0));
        format = D_0071B2C8;
    } else if (near && Timer_get(timer) > 0.2f) {
        object = _Znwj(0x60);
        packed = getPlayerPosition();
        /* matching device: preserve the packed return across the name construction. */
        __asm__("" : "+r"(packed) : : "memory");
        Octaword_fromText(&name, D_0071B320);
        EntityState_construct_base(object, &name);
        M2C_FIELD(object, u128 *, 0x40) = packed;
        M2C_FIELD(object, u8 **, 0) = State_including_for_inrange_vtable;
        Timer_set((f32 *)(object + 0x50), 0.0f);
        M2C_FIELD(object, f32 *, 0x54) = 0.0f;
        Timer_set((f32 *)(object + 0x58), 0.0f);
        output = (void *)SHandle_h2p((s32)scrollConsoles_find(D_0071B2C0));
        format = D_0071B338;
    } else {
        return;
    }
    ScrollConsole_print(output, format);
    EntityState_changeTo(self, object);
}
