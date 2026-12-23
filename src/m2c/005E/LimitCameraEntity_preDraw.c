#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec row[4]; } Matrix;
void *_Znwj(u32);
void func_001E0D74();
struct SHandle;
struct SHandle *func_001E11E8();
s32 func_0020B498();
void func_0020B8F0();
void func_0028572C();
int func_003216BC();
Matrix *func_00359E74(Matrix *, Vec);
s32 func_003704E8();
s32 MessagePipe_takeText();
void func_00441F40();
s128 func_0044C3C8(s128, f32);
extern M2C_UNK D_006B56F0;
extern s128 D_00719340;
extern char D_00719350;
extern char D_00719360;
extern char D_00719368;
extern char D_00719388;
extern char D_00719398;

void LimitCameraEntity_preDraw(void *self)
{
    /* matching device: align the local storage to a quadword. */
    u8 sp[0xA0] __attribute__((aligned(16)));
    /* matching device: keep the format address in the second argument register. */
    register char *format asm("a1");
    s128 key;
    Vec rotation;
    /* matching device: keep the resolved handle in the first argument register. */
    register s32 handle asm("a0");
    void *child;
    void *owner;
    void *object;
    s128 *position;
    void *rows;
    void *param;
    if ((M2C_FIELD(self, u8 *, 0x128)) == 0)
    {
        M2C_FIELD(self, _Bool *, 0x128) = 1U;
        owner = (void *)func_003216BC();
        object = _Znwj(0xA0);
        *(Name *)sp = *(Name *)(self + 0x60);
        func_0020B498(object, sp);
        M2C_FIELD(object, M2C_UNK **, 0) = &D_006B56F0;
        M2C_FIELD(self, void **, 0x12C) = object;
        M2C_FIELD(object, s128 *, 0x30) = func_0044C3C8(M2C_FIELD(owner, s128 *, 0x30), 1.0f);
        child = M2C_FIELD(self, void **, 0x12C);
        M2C_FIELD(child, s128 *, 0x40) = func_0044C3C8(M2C_FIELD(owner, s128 *, 0x40), 1.0f);
        func_0020B8F0(M2C_FIELD(self, void **, 0x12C));
    }
    key = D_00719340;
    if (MessagePipe_takeText(M2C_FIELD(M2C_FIELD(self, void **, 0), s32 (**)(void *, s128), 8)(self, key), &D_00719350) != 0)
    {
        M2C_FIELD(self, _Bool *, 0x1DB) = 1U;
        param = self + 0x10;
        handle = func_003704E8(func_001E11E8(&D_00719360));
        format = &D_00719368;
        func_001E0D74(handle, format, param);
    }
    else if (MessagePipe_takeText(M2C_FIELD(M2C_FIELD(self, void **, 0), s32 (**)(void *, s128), 8)(self, key), &D_00719388) != 0)
    {
        M2C_FIELD(self, _Bool *, 0x1DB) = 0U;
        param = self + 0x10;
        handle = func_003704E8(func_001E11E8(&D_00719360));
        format = &D_00719398;
        func_001E0D74(handle, format, param);
    }
    if (((M2C_FIELD(self, u8 *, 0x1D8)) != 0) && ((M2C_FIELD(self, u8 *, 0x1DB)) != 0))
    {
        rotation = M2C_FIELD(self, Vec *, 0x100);
        func_00441F40((Matrix *)(sp + 0x60));
        rows = func_00359E74((Matrix *)(sp + 0x60), rotation);
        {
            /* matching device: pin the first matrix row to t7. */
            register typeof(M2C_FIELD(sp, s128 *, 0x20)) value asm("t7") = M2C_FIELD(rows, s128 *, 0);
            /* matching device: constrain scheduling at this point. */
            asm("" : "+r"(value));
            M2C_FIELD(sp, s128 *, 0x20) = value;
        }

        M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(rows, s128 *, 0x10);
        M2C_FIELD(sp, s128 *, 0x40) = M2C_FIELD(rows, s128 *, 0x20);
        position = &(M2C_FIELD(self, s128 *, 0x110));
        M2C_FIELD(sp, s128 *, 0x50) = M2C_FIELD(rows, s128 *, 0x30);
        func_0028572C(1, M2C_FIELD(self, s128 *, 0xF0), &(M2C_FIELD(sp, s128 *, 0x20)), *position, self, 0);
    }
}
