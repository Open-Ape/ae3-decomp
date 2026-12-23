#include "common.h"
#include "m2c_macros.h"
s32 func_0023C8D0(s32, s32, s32, f32);
void *func_00359F44();
void EntityStateMachine_update();
s128 *func_0037A1CC();
void func_00441F40();
typedef float v4sf __attribute__((vector_size(16)));
v4sf *func_00441F70();
extern f32 D_00635488;

void DropableEntity_update(void *arg0)
{
    s128 buffers[20];
    s128 *temp_s0;
    s128 *temp_s0_2;
    s128 *temp_s0_3;
    s128 *temp_s0_4;
    s128 *temp_s4;
    void *temp_s3;
    void *temp_s5;
    void *temp_v0;

    temp_s3 = arg0 + 0x200;
    temp_s4 = arg0 + 0x1C0;
    temp_s5 = arg0 + 0x350;
    M2C_FIELD(arg0, f32 *, 0x414) = (f32)(M2C_FIELD(arg0, f32 *, 0x414) + D_00635488);
    temp_s0 = func_0037A1CC(temp_s3);
    func_00441F40(&buffers[4]);
    func_00441F70(&buffers[4], temp_s4, temp_s0);
    temp_s0_2 = func_0037A1CC(temp_s5);
    func_00441F40(buffers);
    func_00441F70(buffers, &buffers[4], temp_s0_2);
    EntityStateMachine_update(M2C_FIELD(arg0, void ***, 0x410));
    temp_s0_3 = func_0037A1CC(temp_s3);
    func_00441F40(&buffers[8]);
    func_00441F70(&buffers[8], temp_s4, temp_s0_3);
    temp_s0_4 = func_0037A1CC(temp_s5);
    func_00441F40(&buffers[4]);
    func_00441F70(&buffers[4], &buffers[8], temp_s0_4);
    func_00441F40(&buffers[16]);
    temp_v0 = func_00359F44(&buffers[16], buffers);
    buffers[12] = M2C_FIELD(temp_v0, s128 *, 0);
    buffers[13] = M2C_FIELD(temp_v0, s128 *, 0x10);
    buffers[14] = M2C_FIELD(temp_v0, s128 *, 0x20);
    buffers[15] = M2C_FIELD(temp_v0, s128 *, 0x30);
    func_00441F40(&buffers[8]);
    func_00441F70(&buffers[8], &buffers[4], &buffers[12]);
    M2C_FIELD(arg0, s128 *, 0x3D0) = buffers[8];
    M2C_FIELD(arg0, s128 *, 0x3E0) = buffers[9];
    M2C_FIELD(arg0, s128 *, 0x3F0) = buffers[10];
    M2C_FIELD(arg0, s128 *, 0x400) = buffers[11];
    if (M2C_FIELD(arg0, u8 *, 0x3C6) != 0) {
        func_0023C8D0(M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C0), s32 *, 0xFC), 0, 0, D_00635488);
    }
}
