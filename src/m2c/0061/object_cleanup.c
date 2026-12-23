#include "common.h"
#include "m2c_macros.h"

void func_0027F8B4(s32, void *);
s32 func_00281870();
s32 func_00281994(s32);
void func_00463258(s32, s32, M2C_UNK);
void func_0046328C(s32, s32);
void func_006153A8(void *);
void func_0061579C(s32, s32, M2C_UNK);
void func_006157AC(s32, s32);
extern M2C_UNK Entity_vtable;
extern M2C_UNK SubCameraEntity_vtable;
void _ZdlPv(void *);

void SubCameraEntity_destruct(void *arg0) {
    s32 temp_t6;
    s32 temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &SubCameraEntity_vtable;
    func_0027F8B4(func_00281994(func_00281870()), arg0 + 0x60);
    func_006153A8(arg0 + 0xC8);
    func_00463258(M2C_FIELD(arg0, s32 *, 0xBC), M2C_FIELD(arg0, s32 *, 0xC0), 0);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0xBC);
    func_0046328C(temp_t7, (s32) (M2C_FIELD(arg0, s32 *, 0xC4) - temp_t7) >> 5);
    func_0061579C(M2C_FIELD(arg0, s32 *, 0xB0), M2C_FIELD(arg0, s32 *, 0xB4), 0);
    temp_t6 = M2C_FIELD(arg0, s32 *, 0xB0);
    func_006157AC(temp_t6, ((s32) (M2C_FIELD(arg0, s32 *, 0xB8) - temp_t6) >> 5) * 0xAAAAAAAB);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
}

void SubCameraEntity_delete(void *arg0) {
    s32 temp_t6;
    s32 temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &SubCameraEntity_vtable;
    func_0027F8B4(func_00281994(func_00281870()), arg0 + 0x60);
    func_006153A8(arg0 + 0xC8);
    func_00463258(M2C_FIELD(arg0, s32 *, 0xBC), M2C_FIELD(arg0, s32 *, 0xC0), 0);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0xBC);
    func_0046328C(temp_t7, (s32) (M2C_FIELD(arg0, s32 *, 0xC4) - temp_t7) >> 5);
    func_0061579C(M2C_FIELD(arg0, s32 *, 0xB0), M2C_FIELD(arg0, s32 *, 0xB4), 0);
    temp_t6 = M2C_FIELD(arg0, s32 *, 0xB0);
    func_006157AC(temp_t6, ((s32) (M2C_FIELD(arg0, s32 *, 0xB8) - temp_t6) >> 5) * 0xAAAAAAAB);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    _ZdlPv(arg0);
}
