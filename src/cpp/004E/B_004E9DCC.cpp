#include "common.h"

extern "C" {
s32 func_0037052C(s32) throw();
void func_00362D14(s32, u8) throw();
void func_00362C1C(s32) throw();
void func_0038ADB4(void *) throw();
void func_0038B048(void *, s32) throw();
void func_00288530(s32) throw();
int sprintf(char *, const char *, ...) throw();
void **func_00252E1C() throw();
int func_00252C18(void *) throw();
int func_00252B3C(void **, const char *, int, int) throw();
void func_0026DD4C(void *, int) throw();
void func_0026DF68(void *) throw();
void func_0026DDC8(void *) throw();
s32 func_00252B8C(void **, char *) throw();
void func_0025B5F0(void *) throw();
extern s32 D_00647BD8[];
extern void *D_006A5B08;
extern const char D_006E4C88[];
}

struct B_004E9DCC {
    virtual void key();
    virtual ~B_004E9DCC();
    u8 pad[0x238];
    s32 handle;
    s32 unk240;
    s32 index;
    s32 slot;
};

B_004E9DCC::~B_004E9DCC()
{
    char sp[0x50] __attribute__((aligned(16)));
    if (func_0037052C(handle) & 0xFF)
        func_00362D14(handle, 0);
    if (func_0037052C(handle) & 0xFF)
        func_00362C1C(handle);
    if (!D_006A5B08) {
        void *p = ::operator new(0x1000);
        func_0038ADB4(p);
        D_006A5B08 = p;
    }
    func_0038B048(D_006A5B08, slot);
    func_00288530(3);
    sprintf(sp, D_006E4C88, D_00647BD8[index]);
    void **table = func_00252E1C();
    func_0026DD4C(sp + 0x40, func_00252B3C(table, sp, func_00252C18(table), 0));
    func_0026DF68(sp + 0x40);
    func_0026DDC8(sp + 0x40);
    func_00252B8C(func_00252E1C(), sp);
    func_0025B5F0(this);
}
