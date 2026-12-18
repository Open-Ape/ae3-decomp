#include "common.h"
#include "m2c_macros.h"

/* Name and matrix layouts inferred from 16-byte loads and copies. */
typedef struct { s128 a, b; } Name;
typedef struct { s128 a, b, c, d; } Matrix;
typedef struct { unsigned active : 1; } Flags;
/* matching device: enable VU0 subtraction with -mvu0-use-vf1-vf31. */
typedef float v4sf __attribute__((vector_size(16)));

void func_0015DF6C(void *, void *);
void *func_001652A8(void *);
s32 func_002564AC(void *, const Name *, Matrix *);
void *func_002689F8(void *);
void *func_00268AA4(void *);
int func_00285C44(void *, s32, s32, s32);
s32 func_002EB150(void);
void func_00441F40(Matrix *);
f32 func_004748AC(v4sf, v4sf);
void func_0054AFBC(void *);
void func_0054B678(void *, void *, s32);
extern Name D_006FB950;
extern Name D_006FB970;

void func_0054B838(void *self, s32 owner, s128 position)
{
    Name key;
    Matrix first, second;
    v4sf point = (v4sf)position;
    v4sf offset;
    void *model;
    void *otherModel;

    offset = __builtin_mips5900_vsub(15, point, M2C_FIELD(self, v4sf *, 0x70), point);
    if (!(func_004748AC(offset, offset) > 90000.0f)) {
        func_0054AFBC(self);
        func_00285C44(func_002689F8(M2C_FIELD(self, void **, 0xC8)), owner, -1, 0);
        u8 flag = ((Flags *)((u8 *)self + 0xE8))->active;
        /* matching device: retain the low byte test. */
        __asm__("" : "+r"(flag));
        if (flag || func_002EB150() == 2) {
            func_0054B678(self, M2C_FIELD(self, void **, 0xC8), 2);
        } else if (func_002EB150() == 3) {
            func_0054B678(self, M2C_FIELD(self, void **, 0xC8), 1);
        } else {
            func_0054B678(self, M2C_FIELD(self, void **, 0xC8), 0);
        }
        key = D_006FB950;
        model = func_00268AA4(M2C_FIELD(self, void **, 0xC8));
        func_00441F40(&first);
        func_002564AC(model, &key, &first);
        *(Matrix *)self = first;
        func_0015DF6C(func_001652A8((u8 *)self + 0x40), self);
        func_00441F40(&first);
        key = D_006FB970;
        otherModel = func_00268AA4(M2C_FIELD(self, void **, 0xC8));
        func_00441F40(&second);
        func_002564AC(otherModel, &key, &second);
        M2C_FIELD(self, s128 *, 0xA0) = second.d;
        first.a = second.a;
        first.b = second.b;
        first.c = second.c;
        first.d = second.d;
    }
}
