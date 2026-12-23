#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
typedef int v4si __attribute__((vector_size(16)));

void *_Znwj(u32);
void func_001043E8(void *, s32, u8);
void func_00105388(void *, void *);
void *func_0010647C(void *, v4si);
void func_00107374(void *, const char *);
void boss_Util_MotionCamera_construct(void *, void *, s32, void *);
void func_00107E28(void *, s32);
void func_00108990(void *, f32);
s32 func_0010B37C(void *);
void func_0010E4CC(void *, void *, const void *, void *, s32);
void func_0010EFE0(void *, const char *);
void func_0026CD6C(f32);
void func_00275DD8(void *, s32);
void func_00275E64(void *, s32);
Name Octaword_fromText(const char *);
void func_0047CB08(void *);
void func_0047EBD0(void *);

extern M2C_UNK D_00630CB0;
extern M2C_UNK D_00630E70;
extern M2C_UNK D_00631068;
extern M2C_UNK D_006A4F40;
extern const char D_006BFD98[];
extern M2C_UNK D_006C00C8;
extern const char D_006C0118[];
extern const char D_006C0138[];
extern const char D_006C0148[];
extern M2C_UNK D_006C0C10;
extern const char D_006C0C20[];
extern const char D_006C0C28[];

/* matching device: pack the two float pairs in EE register order. */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the upper pair before interleaving the words. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* Names and argument types are inferred from the initialization calls. */
void boss_StartDemoSP1_doUpdate(u8 *self)
{
    struct { Name name; s128 matrix[4]; } work;
    void *partA;
    void *partB;
    void *primary;
    void *item;

    switch (M2C_FIELD(self, s32 *, 0x58)) {
    case 0:
        if (func_0010B37C(self + 0x1C0) != 0) {
            void *matrix = work.matrix;

            func_0047EBD0(self);
            M2C_FIELD(self, void **, 0x124) = 0;
            M2C_FIELD(self, void **, 0x128) = 0;

            item = _Znwj(0xF0);
            boss_Util_MotionCamera_construct(item, &D_006A4F40, 2, &D_006C0C10);
            M2C_FIELD(self, void **, 0x12C) = item;
            func_00107E28(item, 1);
            func_00108990(&D_006C00C8, 0.0f);

            primary = _Znwj(0x1F0);
            work.name = Octaword_fromText(D_006C0C20);
            func_0010E4CC(primary, self, &work.name, &D_00631068, 1);
            M2C_FIELD(self, void **, 0xE0) = primary;
            work.name = Octaword_fromText(D_006C0C20);
            func_00275DD8(M2C_FIELD(self, void **, 0xE0), (s32)&work.name);
            work.name = Octaword_fromText(D_006C0C20);
            func_00275E64(M2C_FIELD(self, void **, 0xE0), (s32)&work.name);
            func_0010EFE0(M2C_FIELD(self, void **, 0xE0), D_006BFD98);

            partA = _Znwj(0x1F0);
            work.name = Octaword_fromText(D_006C0118);
            func_0010E4CC(partA, self, &work.name, &D_00630CB0, 0x1C);
            M2C_FIELD(self, void **, 0x124) = partA;
            func_0010EFE0(partA, D_006BFD98);

            partB = _Znwj(0x1F0);
            work.name = Octaword_fromText(D_006C0138);
            func_0010E4CC(partB, self, &work.name, &D_00630E70, 0x16);
            M2C_FIELD(self, void **, 0x128) = partB;
            work.name = Octaword_fromText(D_006C0148);
            func_00275DD8(M2C_FIELD(self, void **, 0x128), (s32)&work.name);
            work.name = Octaword_fromText(D_006C0148);
            func_00275E64(M2C_FIELD(self, void **, 0x128), (s32)&work.name);
            func_0010EFE0(M2C_FIELD(self, void **, 0x128), D_006BFD98);

            func_0010647C(matrix, Vec4(0, 0, -1, 0));
            func_00105388(self + 0x130, matrix);
            func_00107374(self + 0x190, D_006C0C28);
            M2C_FIELD(self, f32 *, 0x1B4) = 1.0f;
            func_001043E8(self, 1, 1);
            func_0010EFE0(M2C_FIELD(self, void **, 0x128), D_006BFD98);
            func_0010EFE0(M2C_FIELD(self, void **, 0xE0), D_006BFD98);
            func_0026CD6C(0.5f);
        }
        break;
    case 1:
        func_0047CB08(self);
        break;
    }
}
