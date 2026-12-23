/* matching device: -Os -G0 -fforce-addr -fno-optimize-sibling-calls preserves instruction ordering and register allocation. */
#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"
void func_002224B4();
void func_00229124();
void func_002A8A74();
void Octaword_fromText(void *, const void *);
void func_003885BC();
extern M2C_UNK D_006AE540;
extern M2C_UNK D_006E58D0;
extern M2C_UNK D_006E58E8;
extern M2C_UNK D_006E58F8;
extern M2C_UNK D_006E5910;
extern M2C_UNK D_006E5928;
extern M2C_UNK D_006E5940;
extern M2C_UNK D_006E5958;
extern M2C_UNK D_006E5960;
extern M2C_UNK D_006E5970;

void func_004EB7AC(void *arg0) {
    /* matching device: reserve the unused quadword slots in the local frame. */
    u128 reserved[1];

    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE540;
    func_002A8A74(arg0 + 0xC);
    func_00229124(arg0 + 0x14);
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 1;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    func_003885BC(arg0 + 0x34);
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    Octaword_fromText(arg0 + 0x60, &D_006E58D0);
    Octaword_fromText(arg0 + 0x80, &D_006E58E8);
    Octaword_fromText(arg0 + 0xA0, &D_006E58F8);
    Octaword_fromText(arg0 + 0xC0, &D_006E5910);
    Octaword_fromText(arg0 + 0xE0, &D_006E5928);
    Octaword_fromText(arg0 + 0x100, &D_006E5940);
    Octaword_fromText(arg0 + 0x120, &D_006E5958);
    Octaword_fromText(arg0 + 0x140, &D_006E5960);
    Octaword_fromText(arg0 + 0x160, &D_006E5970);
    M2C_FIELD(arg0, s128 *, 0x40) = m2c_ee_vec4_bits(64.0f, 280.0f, 1.0f, 1.0f);
    M2C_FIELD(arg0, s128 *, 0x50) = m2c_ee_vec4_bits(0.0f, 36.0f, 0.0f, 0.0f);
    func_002224B4(arg0 + 0x24);
}
