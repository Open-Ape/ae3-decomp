#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { s32 kind, index; } Pair;
typedef struct {
    Pair key;
    s128 first, second;
} Input;
extern char D_0071D150[], D_0071D168[];
extern u32 TravelDemoManagerEntity_006B7120_vtable, D_006B7158, D_006B7178;
void Entity_construct_base(void *, const char *, s32, const void *, s32);
void func_002A8A74(void *);
void func_001EE308(void *);
void func_001EDFFC(void *, const char *);
const Pair *func_00385D18(const Pair *);
void func_001EE53C(s32);

/* matching device: pack float pairs with the EE word shuffle. */
static inline v4si vector(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* The paired words and the two aligned vectors follow the input loads. */
void TravelDemoManagerEntity_006B7120_construct_base(void *self, const void *name, const Input *input)
{
    void *part = self + 0x110;
    f32 zero;

    Entity_construct_base(self, D_0071D150, 0x150, name, 5);
    zero = 0.0f;
    /* matching device: keep the shared zero in a float register. */
    __asm__("" : "+f"(zero));
    M2C_FIELD(self, u32 **, 0) = &TravelDemoManagerEntity_006B7120_vtable;
    func_002A8A74(self + 0x58);
    M2C_FIELD(self, s32 *, 0xA4) = -1;
    M2C_FIELD(self, s128 *, 0xC0) = input->first;
    M2C_FIELD(self, s32 *, 0x7C) = 0;
    M2C_FIELD(self, s32 *, 0xA0) = 0;
    M2C_FIELD(self, s128 *, 0xD0) = input->second;
    /* matching device: retain the index across the paired stores. */
    register s32 index asm("t5") = input->key.index;
    /* matching device: retain the kind across the paired stores. */
    register s32 kind asm("t6") = input->key.kind;
    /* matching device: load the two words together. */
    __asm__("" : "+r"(index), "+r"(kind));
    /* matching device: issue the index store first. */
    __asm__("" : "+r"(kind));
    M2C_FIELD(self, s32 *, 0xB4) = index;
    M2C_FIELD(self, s32 *, 0xB0) = kind;
    M2C_FIELD(self, u32 **, 0xFC) = &D_006B7178;
    M2C_FIELD(self, f32 *, 0x70) = zero;
    M2C_FIELD(self, f32 *, 0x74) = zero;
    M2C_FIELD(self, f32 *, 0x78) = zero;
    M2C_FIELD(self, f32 *, 0x80) = zero;
    M2C_FIELD(self, s8 *, 0x84) = 0;
    M2C_FIELD(self, s32 *, 0xE0) = 0;
    M2C_FIELD(self, s32 *, 0xE4) = 0;
    M2C_FIELD(self, s32 *, 0xE8) = 0;
    M2C_FIELD(self, s8 *, 0xEC) = 0;
    M2C_FIELD(self, s8 *, 0xED) = 0;
    M2C_FIELD(self, s32 *, 0xF0) = 0;
    M2C_FIELD(self, s32 *, 0xF4) = 0;
    M2C_FIELD(self, void **, 0x100) = self;
    func_001EE308(part);
    M2C_FIELD(self, void **, 0x140) = self;
    M2C_FIELD(self, u32 **, 0x110) = &D_006B7158;
    func_001EDFFC(part, D_0071D168);
    if (input->key.kind == 3) {
        const Pair *replacement = func_00385D18(&input->key);
        s32 newKind = replacement->kind;
        s32 newIndex = replacement->index;
        M2C_FIELD(self, s32 *, 0xB4) = newIndex;
        M2C_FIELD(self, s32 *, 0xB0) = newKind;
    }
    M2C_FIELD(self, f32 *, 0x8C) = zero;
    M2C_FIELD(self, f32 *, 0x88) = zero;
    M2C_FIELD(self, s32 *, 0x68) = 0;
    M2C_FIELD(self, s32 *, 0x6C) = 0;
    M2C_FIELD(self, v4si *, 0x90) = vector(4.2f, 2.5f, 100.0f, zero);
    func_001EE53C((s32)part);
    M2C_FIELD(self, s8 *, 0xEE) = 0;
}
