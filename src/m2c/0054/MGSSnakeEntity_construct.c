#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Name;

void *_Znwj(u32);
void Entity_construct_base(void *, const char *, s32, void *, s32);
void func_00275460(void *, void *, s128, s128, Name *, Name *);
void func_00275DD8(void *, Name *);
void func_00275E64(void *, Name *);
Name Octaword_fromText(const char *);
extern u8 MGSSnakeEntity_vtable[];
extern const char D_006FCEB0[], D_006FCEC0[], D_006FCED0[], D_006FCEE0[];

/* The two name buffers and the scale vector are inferred from the constructor calls. */
void MGSSnakeEntity_construct(void *self, void *owner, s128 a, s128 b) {
    Name names[2];
    void *part;

    Entity_construct_base(self, D_006FCEB0, 0x90, owner, 4);
    M2C_FIELD(self, void **, 0) = MGSSnakeEntity_vtable;
    M2C_FIELD(self, s128 *, 0x60) = a;
    M2C_FIELD(self, s128 *, 0x70) = b;
    M2C_FIELD(self, void **, 0x80) = NULL;
    part = _Znwj(0x180);
    names[1] = Octaword_fromText(D_006FCEC0);
    names[0] = Octaword_fromText(D_006FCED0);
    func_00275460(part, self, a, b, &names[1], &names[0]);
    M2C_FIELD(self, void **, 0x80) = part;
    M2C_FIELD(self, s32 *, 0x88) = 0;
    names[1] = Octaword_fromText(D_006FCEE0);
    func_00275DD8(part, &names[1]);
    names[1] = Octaword_fromText(D_006FCEC0);
    func_00275E64(part, &names[1]);
    M2C_FIELD(self, s32 *, 0x84) = 0;

    /* matching device: pack the float pairs before combining the four lanes. */
    v4si lo, hi;
    f32 scale = 1.3f;
    f32 w = 1.0f;
    asm("ppacw %0,%1,%1" : "=r"(lo) : "r"(scale));
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(scale));
    M2C_FIELD(part, v4si *, 0x80) = __builtin_mips5900_ppacw(hi, lo);
    M2C_FIELD(part, _Bool *, 0xA2) = 1;

    /* matching device: delay the return address restore until the final vector store. */
    asm("" : "+r"(part) : : "ra");
    M2C_FIELD(self, s128 *, 0x30) = a;
}
