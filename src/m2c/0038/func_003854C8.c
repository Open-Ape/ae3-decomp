#include "common.h"
#include "m2c_macros.h"

void func_00255BD8(void *, void *);       /* extern */
void func_00255DA4(void *);                  /* extern */
void **func_0041B800(s32);                   /* extern */
extern M2C_UNK D_006B7000;
extern M2C_UNK D_006B7018;
extern M2C_UNK D_006B7030;
extern M2C_UNK D_006B7048;
extern M2C_UNK D_006B7060;
extern M2C_UNK D_006B7078;
extern M2C_UNK D_006B7090;
extern M2C_UNK D_006B70A8;
extern M2C_UNK D_006B70C0;
extern M2C_UNK D_006B70D8;
extern M2C_UNK D_006B70F0;
extern M2C_UNK D_0071CEB8;
extern M2C_UNK D_0071CEC8;
extern M2C_UNK D_0071CED8;
extern M2C_UNK D_0071CEE8;
extern M2C_UNK D_0071CEF8;
extern M2C_UNK D_0071CF08;
extern M2C_UNK D_0071CF18;
extern M2C_UNK D_0071CF28;
extern M2C_UNK D_0071CF40;
extern M2C_UNK D_0071CF60;
extern M2C_UNK D_0071CF78;

void func_003854C8(void) {
    void **p;

    p = func_0041B800(0x30);
    func_00255BD8(p, &D_0071CEB8);
    *p = &D_006B70F0;
    func_00255DA4(p);
    p = func_0041B800(0x30);
    func_00255BD8(p, &D_0071CEC8);
    *p = &D_006B70D8;
    func_00255DA4(p);
    p = func_0041B800(0x30);
    func_00255BD8(p, &D_0071CED8);
    *p = &D_006B70C0;
    func_00255DA4(p);
    p = func_0041B800(0x30);
    func_00255BD8(p, &D_0071CEE8);
    *p = &D_006B7090;
    func_00255DA4(p);
    p = func_0041B800(0x30);
    func_00255BD8(p, &D_0071CEF8);
    *p = &D_006B7078;
    func_00255DA4(p);
    p = func_0041B800(0x30);
    func_00255BD8(p, &D_0071CF08);
    *p = &D_006B7060;
    func_00255DA4(p);
    p = func_0041B800(0x30);
    func_00255BD8(p, &D_0071CF18);
    *p = &D_006B7048;
    func_00255DA4(p);
    p = func_0041B800(0x30);
    func_00255BD8(p, &D_0071CF28);
    *p = &D_006B7018;
    func_00255DA4(p);
    p = func_0041B800(0x30);
    func_00255BD8(p, &D_0071CF40);
    *p = &D_006B7000;
    func_00255DA4(p);
    p = func_0041B800(0x30);
    func_00255BD8(p, &D_0071CF60);
    *p = &D_006B70A8;
    func_00255DA4(p);
    p = func_0041B800(0x30);
    func_00255BD8(p, &D_0071CF78);
    *p = &D_006B7030;
    func_00255DA4(p);
}
