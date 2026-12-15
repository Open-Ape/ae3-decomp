#include "common.h"
#include "m2c_macros.h"

void func_0016525C(void *, s32);
void func_0031C378(void *);
void func_00334A80(void);
void func_00334B20(void);
void func_003214CC(void *);
void func_00351358(void *);
void _ZdlPv(void *);
extern char D_006B2E88[];
extern char D_006B2EA8[];
extern char D_006B1BC0[];
extern void *D_00697204;
extern void *D_00697CF8;

static inline __attribute__((always_inline)) void destroy(void *self, int release) {
    void *g;

    M2C_FIELD(self, void **, 0) = D_006B2E88;
    g = D_00697204;
    M2C_FIELD(g, s32 *, 0x84) = 0;
    M2C_FIELD(g, s32 *, 0x88) = 0;
    M2C_FIELD(g, s32 *, 0xC4) = 0;
    M2C_FIELD(M2C_FIELD(g, void **, 0xC0), void (**)(void *), 4)((u8 *)g + 0xC0);
    func_00334A80();
    func_00334B20();
    func_0016525C((u8 *)g + 0x104, 1);
    func_0031C378(D_00697CF8);
    M2C_FIELD(self, void **, 0xBC) = D_006B2EA8;
    func_003214CC((u8 *)self + 0xBC);
    M2C_FIELD(self, void **, 0) = D_006B1BC0;
    func_00351358(self);
    if (release)
        _ZdlPv(self);
}

void func_0059BAF4(void *self) {
    destroy(self, 0);
}

void func_0059BB9C(void *self) {
    destroy(self, 1);
}
