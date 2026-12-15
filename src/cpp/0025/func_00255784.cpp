/* Create the named debug object, then register its label with the handle table. */
#include "common.h"

struct Obj;

extern "C" {
extern char D_00649448[2][0x80];
extern Obj *D_00649444;
extern const char D_006EB7E0[];
extern const char D_006EB820[];
extern const char D_006EB830[];
extern const char D_006EB840[];
s32 snprintf(char *dst, u32 n, const char *fmt, ...);
void func_00254E68(Obj *o, const char *name);
void func_0016842C(const char *a, const char *b, const char *c);
void *func_00252E1C(void);
s32 func_00252B8C(void *mgr, const char *name);
void func_00255784(const char *name);
}

void func_00255784(const char *name)
{
    char *buf = D_00649448[0];
    snprintf(buf, 0x80, D_006EB830, name);
    char *label = D_00649448[1];
    Obj *o = (Obj *)operator new(0x40);
    func_00254E68(o, buf);
    D_00649444 = o;
    func_0016842C(buf, buf, D_006EB820);
    snprintf(label, 0x80, D_006EB7E0, buf, D_006EB840);
    func_00252B8C(func_00252E1C(), label);
}
