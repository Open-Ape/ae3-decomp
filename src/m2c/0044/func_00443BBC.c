#include "common.h"
#include "m2c_macros.h"
void func_0010D13C(void *, void *, void *, int, int);
void func_0010D1AC(void *, void *);
void func_0010D6D4(void *, void *, void *, int);
void func_0010CD14(void *);
void func_0010CEF4(void *, s32);
void func_0010D098(void *, f32);
extern u8 D_006B81B0;
extern u8 D_006B81C8;
extern u8 D_006B81D8;
extern u8 D_006B81E8;
extern u8 D_006B81F8;
extern u8 D_006B8208;
extern u8 D_006B8228;
extern u8 D_006B8238;
extern u8 D_006B8C98;
extern u8 D_006B8CA8;
extern u8 D_006B8CB8;
extern u8 D_006B8CC8;
extern u8 D_006B8CE8;
extern u8 D_006B8E48;
extern u8 D_006B8E58;
extern u8 D_006B8E68;
extern u8 D_006B8E78;
extern u8 D_006B8E88;
extern u8 D_006B8E98;
extern u8 D_006B8EA8;
extern u8 D_006B8EB8;
extern u8 D_006B8EC8;
extern u8 D_006B8ED8;
extern u8 D_006B8EE8;
extern u8 D_006B8EF8;
extern u8 D_006B8F10;
extern u8 D_006B8F20;
extern u8 D_006B8F30;
extern u8 D_006B8F40;
extern u8 D_006B8F50;
extern u8 D_006B8F68;
extern u8 D_006B8F80;

/* Offset of a field given by its place in the later class. The Japanese class starts with its body, which comes 0x10 bytes
   later in the others, and is 0x20 bytes smaller between 0x184 and 0x1C0. */
#ifdef VERSION_SCPS_15096
#define AT(offset) ((offset) >= 0x1C0 ? (offset) - 0x30 : (offset) - 0x10)
#else
#define AT(offset) (offset)
#endif

void func_00443BBC(u8 *arg0) {
    f32 zero = 0;
    u8 *base = arg0 + AT(0x10);
    u8 *a = arg0 + AT(0x570);
    u8 *b;
#ifdef VERSION_SCPS_15096
    u8 *c;
    register u8 *e asm("$18"); /* matching device: register pin */
#else
    register u8 *c asm("$20"); /* matching device: register pin */
    u8 *e;
#endif
    u8 *d;
    u8 *g;

    func_0010D13C(a, base, &D_006B81B0, 0, 0x10);
    b = arg0 + AT(0x650);
    func_0010D13C(b, base, &D_006B81B0, 0, 0x10);
    c = arg0 + AT(0x730);
#ifndef VERSION_SCPS_15096
    __asm__("" : "+r"(c)); /* matching device: asm use keeps the pin */
#endif
    d = arg0 + AT(0x810);
    func_0010CD14(a);
#ifdef VERSION_SCPS_15096
    g = arg0 + AT(0x17C0);
    func_0010CD14(b);
    e = arg0 + AT(0x1740);
    __asm__("" : "+r"(e)); /* matching device: asm use keeps the pin */
#else
    e = arg0 + AT(0x1740);
    func_0010CD14(b);
    g = arg0 + AT(0x17C0);
#endif
    func_0010D13C(c, base, &D_006B81C8, 0, 0x50);
    func_0010D13C(d, base, &D_006B81D8, 0, 0x50);
    func_0010D13C(arg0 + AT(0xD50), base, &D_006B8238, 0, 0x50);
    func_0010CD14(c);
    func_0010CD14(d);
    func_0010D098(c, zero);
    func_0010D098(d, zero);

    func_0010D13C(arg0 + AT(0xE30), base, &D_006B8E48, 1, 0x10);
    func_0010D13C(arg0 + AT(0x8F0), base, &D_006B81E8, 0, 0x10);
    func_0010D13C(arg0 + AT(0xC70), base, &D_006B81F8, 0, 0x10);
    func_0010D13C(arg0 + AT(0x9D0), base, &D_006B81F8, 1, 1);
    func_0010D13C(arg0 + AT(0xB90), base, &D_006B8228, 1, 1);
    func_0010D13C(arg0 + AT(0xAB0), base, &D_006B8208, 1, 1);
    M2C_FIELD(arg0, f32 *, AT(0x1BC4)) = zero;
    M2C_FIELD(arg0, f32 *, AT(0x1BC8)) = zero;
    M2C_FIELD(arg0, f32 *, AT(0x1BD8)) = zero;
    M2C_FIELD(arg0, f32 *, AT(0x1BDC)) = zero;
    M2C_FIELD(arg0, f32 *, AT(0x1BEC)) = zero;
    M2C_FIELD(arg0, f32 *, AT(0x1BF0)) = zero;
    func_0010D6D4(arg0 + AT(0x1040), base, &D_006B8E58, 1);
    func_0010D6D4(arg0 + AT(0x10C0), base, &D_006B8C98, 1);
    func_0010D6D4(arg0 + AT(0x1140), base, &D_006B8CA8, 1);
    func_0010D6D4(arg0 + AT(0x11C0), base, &D_006B8CB8, 1);
    func_0010D6D4(arg0 + AT(0x1240), base, &D_006B8E68, 1);
    func_0010D6D4(arg0 + AT(0x12C0), base, &D_006B8E78, 1);
    func_0010D6D4(arg0 + AT(0x1340), base, &D_006B8CC8, 1);
    func_0010D6D4(arg0 + AT(0x13C0), base, &D_006B8E88, 1);
    func_0010D6D4(arg0 + AT(0x1440), base, &D_006B8E98, 1);
    func_0010D6D4(arg0 + AT(0x14C0), base, &D_006B8EA8, 1);
    func_0010D6D4(arg0 + AT(0x1540), base, &D_006B8EB8, 1);
    func_0010D6D4(arg0 + AT(0x15C0), base, &D_006B8EC8, 1);
    func_0010D6D4(arg0 + AT(0x1640), base, &D_006B8ED8, 1);
    func_0010D6D4(arg0 + AT(0x16C0), base, &D_006B8CE8, 1);
    func_0010D6D4(e, base, &D_006B8EE8, 0);
    func_0010D6D4(g, base, &D_006B8EF8, 0);
    func_0010D6D4(arg0 + AT(0x1840), base, &D_006B8F10, 0);
    func_0010D6D4(arg0 + AT(0x18C0), base, &D_006B8F20, 0);
    func_0010D6D4(arg0 + AT(0x1940), base, &D_006B8F30, 0);
    func_0010D6D4(arg0 + AT(0x19C0), base, &D_006B8F40, 0);
    func_0010D6D4(arg0 + AT(0x1A40), base, &D_006B8F50, 0);
    func_0010D6D4(arg0 + AT(0x1AC0), base, &D_006B8F68, 0);
    func_0010D6D4(arg0 + AT(0x1B40), base, &D_006B8F80, 0);
    func_0010CEF4(e, 1);
    func_0010CEF4(g, 1);
    M2C_FIELD(arg0, s8 *, AT(0x17BC)) = 1;
    M2C_FIELD(arg0, s8 *, AT(0x183C)) = 1;
    M2C_FIELD(arg0, s8 *, AT(0x123B)) = 1;
    M2C_FIELD(arg0, s8 *, AT(0x14BB)) = 1;
}
