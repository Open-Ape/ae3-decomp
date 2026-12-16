#include "common.h"

extern "C" {
void func_001F0268(s32);
int func_00252B3C(void **, const char *, int, int);
s32 func_00252B8C(void **, const char *);
int func_00252C18(void *);
void **func_00252E1C(void);
void func_0025B5F0(void *);
void func_0026DD4C(void *, s32);
void func_0026DDC8(void *);
void func_0026DF68(void *);
void func_00288530(s32);
s32 func_0035E474(s32);
s32 func_003704E8(s32);
s32 func_0037052C(s32);
int sprintf(char *, const char *, ...);
extern s32 D_00647BD8[];
extern const char D_006E4C88[];
}

struct B_004EA7B4 {
    u8 pad4[0x238 - 4];
    s32 index;
    u8 pad23C[0x250 - 0x23C];
    s32 h250, h254;

    virtual void key();
    virtual ~B_004EA7B4();
};

B_004EA7B4::~B_004EA7B4()
{
    char file[64];
    u8 state[16] __attribute__((aligned(16)));
    if (func_0037052C(h254) & 0xFF)
        func_001F0268(func_003704E8(h254));
    func_0035E474(h250);
    func_00288530(3);
    sprintf(file, D_006E4C88, D_00647BD8[index]);
    void **table = func_00252E1C();
    func_0026DD4C(state, func_00252B3C(table, file, func_00252C18(table), 0));
    func_0026DF68(state);
    func_0026DDC8(state);
    func_00252B8C(func_00252E1C(), file);
    func_0025B5F0(this);
}
