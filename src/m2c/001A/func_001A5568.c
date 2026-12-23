#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 part[2]; } Name;
typedef struct { s128 row[4]; } Matrix;
extern Name D_006D38C0, D_00733CF0;
extern s32 D_00698E48;

s32 func_001A2190(Name *, s128, f32);
s32 func_002764E4(void *);
s32 func_00276370(void *);
Matrix *func_00275FF8(void *);
s32 func_0036F508(void *, s32, s32);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, Matrix *, Matrix *);
void *func_0016563C(void *, Name *, Matrix *);
void func_0027651C(void *, s32);
void *func_004A06CC(void);
s32 func_00277D0C(void *, const void *, Matrix *);
s32 func_0020A7C8(void *, s32, s32, s32);
s32 func_00271764(void);
void func_00371424(s32 *, s32, s32);

void func_001A5568(s32 arg0, s32 arg1, void *self) {
    Name name;
    s128 effect[1];
    Name key;
    Matrix matrix;
    void *actor = M2C_FIELD(self, void **, 0x20);
    Matrix *choices = (Matrix *)func_002764E4(actor);
    s32 count = func_00276370(actor);
    Matrix *base;
    s128 position;

    position = M2C_FIELD(actor, s128 *, 0x40);
    name = D_006D38C0;
    func_001A2190(&name, position, 1.0f);
    key = D_00733CF0;
    base = func_00275FF8(actor);
    choices += func_0036F508(&D_00698E48, 0, count);
    func_00441F40(&matrix);
    func_00441F70(&matrix, base, choices);
    /* matching device: pass the local key in a1 after setting up the output pointer. */
    register Name *ptr asm("a1") = &key;
    /* matching device: keep this address in a1 until the call. */
    __asm__("" : "+r"(ptr));
    func_0016563C(effect, ptr, &matrix);
    if (M2C_FIELD(self, s32 *, 0x608) == 0) {
        func_0027651C(actor, 0);
        M2C_FIELD(actor, s8 *, 0xA2) = 0;
        M2C_FIELD(actor, s32 *, 0xA4) = 0;
        M2C_FIELD(self, s8 *, 0x6D8) = 0;
        func_00441F40(&matrix);
        func_00277D0C(actor, func_004A06CC(), &matrix);
        func_0020A7C8(&matrix.row[3], 0, M2C_FIELD(M2C_FIELD(self, void **, 0x1C), s32 *, 0x254), 0);
        func_00371424((s32 *)func_00271764(), M2C_FIELD(self, s32 *, 0x14) + 0x10, 1);
    }
}
