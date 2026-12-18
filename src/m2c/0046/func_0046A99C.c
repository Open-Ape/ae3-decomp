#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;

void func_00105300(void *);
void func_00105380(char *);
void func_001053C8(void *);
int func_001057F4(void);
s8 func_00203660(void);
void func_00203754(void);
void func_00207F90(s32);
void func_0020AD90(s32 *, s32, s32, s32, s32);
void func_0020AE70(void *, const char *, s32, const Name *, s32);
void func_0020B0C4(s32);
void *func_0022D188(const Name *);
Name func_0035AB88(const char *);

extern u8 D_006A4820;
extern const char D_006BE1D8[], D_006BE1E8[], D_006BE1F8[], D_006BE200[];

void func_0046A99C(void *self)
{
    struct { Name name; s32 handles[2]; } local;
    void *member = self + 0x60;
    void **entry;

    local.name = func_0035AB88(D_006BE1D8);
    func_0020AE70(self, D_006BE1E8, 0xD0, &local.name, 1);
    M2C_FIELD(self, void **, 0) = &D_006A4820;
    func_00105300(member);
    func_00203754();
    func_00203660();
    func_0020AD90(&local.handles[0], 6, 0, 0, 0);
    func_0020B0C4(local.handles[0]);
    func_0020AD90(&local.handles[1], 4, 0, 0, 0);
    func_0020B0C4(local.handles[1]);
    func_00105380(member);
    func_00207F90((s32)member);
    func_001053C8(member);

    if (!func_001057F4())
        local.name = func_0035AB88(D_006BE1F8);
    else
        local.name = func_0035AB88(D_006BE200);
    M2C_FIELD(self, void **, 0xC0) = func_0022D188(&local.name);
    /* matching device: reload the selected entry after storing it. */
    __asm__ volatile("" : : : "memory");
    entry = M2C_FIELD(self, void ***, 0xC0);
    M2C_FIELD(*entry, void (**)(void **), 8)(entry);
}
