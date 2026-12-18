/* matching device: use -mvu0-use-vf1-vf31 for the position difference. */
#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

typedef float Vec __attribute__((vector_size(16)));

void *_Znwj(u32);
void func_001E0D74(void *, const char *, ...);
void *func_001E11E8(const char *);
int func_0032D214(void);
void func_0035AB88(void *, const char *);
s32 func_003704E8(s32);
void func_00378100(void *, void *);
void func_003781D0(void *, void *);
void func_0037A6DC(f32 *, f32);
f32 func_0037A6E4(f32 *);
void func_0037A738(f32 *, f32);
u128 func_0037A948(void);
s32 func_0037E060(s32, const char *);
f32 func_003843F8(s32, s32 *);
f32 func_004748AC(Vec, Vec);

extern s32 D_00699A00;
extern u8 D_006B6788[], D_006B67C0[];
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
void func_005FC834(void *self)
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

    func_0037A738(timer, 1.0f);
    body = M2C_FIELD(M2C_FIELD(self, void **, 0x14), u8 **, 0x14);
    func_0037A738((f32 *)(body + 0x650), M2C_FIELD(body, f32 *, 0x160));
    if (func_0032D214() != 0) {
        Vec a = M2C_FIELD(func_0032D214(), Vec *, 0x30);
        Vec b = M2C_FIELD(M2C_FIELD(M2C_FIELD(self, void **, 0x14), void **, 0x14), Vec *, 0x30);
        Vec delta = __builtin_mips5900_vsub(15, a, b, a);
        f32 distance = Root(func_004748AC(delta, delta));
        /* matching device: load the context before forming the key address. */
        register s32 context asm("a0") = D_00699A00;
        __asm__ volatile("" : : "r"(context));
        if (distance < func_003843F8(context, &D_0071B2A0)) {
            near = 1;
        }
    }

    body = M2C_FIELD(M2C_FIELD(self, void **, 0x14), u8 **, 0x14);
    if (func_0037E060((s32)(body + 0x864), D_0071B2B8)) {
        object = _Znwj(0x50);
        func_0035AB88(&name, D_0071B2B8);
        func_00378100(object, &name);
        M2C_FIELD(object, u8 **, 0) = D_006B67C0;
        func_0037A6DC((f32 *)(object + 0x40), 0.0f);
        func_0037A6DC((f32 *)(object + 0x44), 0.0f);
        M2C_FIELD(object, _Bool *, 0x48) = 0;
        output = (void *)func_003704E8((s32)func_001E11E8(D_0071B2C0));
        format = D_0071B2C8;
    } else if (near && func_0037A6E4(timer) > 0.2f) {
        object = _Znwj(0x60);
        packed = func_0037A948();
        /* matching device: preserve the packed return across the name construction. */
        __asm__("" : "+r"(packed) : : "memory");
        func_0035AB88(&name, D_0071B320);
        func_00378100(object, &name);
        M2C_FIELD(object, u128 *, 0x40) = packed;
        M2C_FIELD(object, u8 **, 0) = D_006B6788;
        func_0037A6DC((f32 *)(object + 0x50), 0.0f);
        M2C_FIELD(object, f32 *, 0x54) = 0.0f;
        func_0037A6DC((f32 *)(object + 0x58), 0.0f);
        output = (void *)func_003704E8((s32)func_001E11E8(D_0071B2C0));
        format = D_0071B338;
    } else {
        return;
    }
    func_001E0D74(output, format);
    func_003781D0(self, object);
}
