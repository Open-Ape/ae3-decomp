#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void func_002037C8();
_Bool func_0020B944();
void func_0020BC3C(s32, s32, f32);
void func_0024BBE4();
s32 func_0024BFF8();
s32 func_00252B8C();
void **func_00252E1C(void);
M2C_UNK func_0026ED90();
void func_00284230();
void func_00289160();
void func_00626C68();
void func_00626C70();
void func_00626D48();
void func_00627FC0();
extern u8 D_0072BFB4;

/* matching device: -fforce-addr keeps the two allocator addresses live. */
void func_00279A64(void *arg0) {
    void *header, *text;
    s32 refs;
    u8 sp[0x10] __attribute__((aligned(16)));
    void **temp_a0;
    void *temp_s0;
    s32 handle_2;
    s32 handle_3;
    void *name;

    s32 handle = M2C_FIELD(arg0, s32 *, 4);
    if (handle != 0) {
        func_0020BC3C(handle, 0, 0.0f);
    }
    handle_2 = M2C_FIELD(arg0, s32 *, 8);
    if (handle_2 != 0) {
        func_0020B944(handle_2);
    }
    handle_3 = M2C_FIELD(arg0, s32 *, 0);
    if (handle_3 != 0) {
        func_0024BFF8(handle_3);
        temp_s0 = M2C_FIELD(arg0, void **, 0);
        if (temp_s0 != 0) {
            func_0024BBE4(temp_s0);
            _ZdlPv(temp_s0);
        }
    }
    if (M2C_FIELD(arg0, u8 *, 0x19) == 0) {
        func_002037C8();
    }
    temp_a0 = func_00252E1C();
    name = M2C_FIELD(arg0, void **, 0x24);
    *(u8 *)(name + M2C_FIELD(name, s32 *, -0xC)) = D_0072BFB4;
    func_00252B8C(temp_a0, M2C_FIELD(arg0, void **, 0x24));
    func_00284230(arg0 + 0x80);
    func_0026ED90();
    func_00289160(arg0 + 0x30);
    func_00626D48(M2C_FIELD(arg0, void **, 0x24) - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(arg0 + 0x24);
    text = M2C_FIELD(arg0, void **, 0x20);
    header = text - 0xC;
    refs = M2C_FIELD(text, s32 *, -4);
    M2C_FIELD(text, s32 *, -4) = refs - 1;
    if (refs <= 0) {
        func_00627FC0(header, sp);
    }
    func_00626C70(sp);
}
