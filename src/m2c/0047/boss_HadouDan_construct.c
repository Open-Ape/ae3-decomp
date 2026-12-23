#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef struct { s128 a, b; } Name;

void boss_bossBase_construct_base(void *, Name *, s128, s32);
s32 func_0010B1AC(void);
void func_0010CD14(void **);
void func_0010CEF4(char *, int);
void func_0010D0BC(void *, s128);
void func_0010D13C(void *, s32, s32, s32, s32);
void func_0010D3DC(void *);
s32 func_001C2230(void **, s32);
int func_001C2298(void);
s32 func_00246F88(void *, s32);
Name Octaword_fromText(const char *);

extern u8 boss_HadouDan_vtable[];
extern char D_006BE3A8[];
extern char D_006BE3B8[];
extern u8 D_006BEB58[];
extern const char D_006BF730[];

void boss_HadouDan_construct(u8 *self, s128 a, s128 b)
{
    Name name;
    s128 pair;
    s128 vector;
    s32 index;
    char *first;
    char *second;
    void *data;
    register u32 zero asm("t7") = 0; /* matching device: keep the source word in t7. */

    /* matching device: duplicate the low zero word for the packed vector. */
    __asm__("ppacw %0,%1,%1" : "=r"(pair) : "r"(zero));
    first = (char *)self + 0x140;
    name = Octaword_fromText(D_006BF730);
    second = (char *)self + 0x220;
    vector = m2c_ee_ppacw(pair, pair);
    boss_bossBase_construct_base(self, &name, vector, 6);
    M2C_FIELD(self, void **, 0) = boss_HadouDan_vtable;
    func_0010D3DC(first);
    func_0010D3DC(second);

    index = func_00246F88(D_006BEB58, func_001C2298());
    data = (void *)func_001C2230((void **)index, func_0010B1AC());
    M2C_FIELD(self, s32 *, 0x130) = M2C_FIELD(data, s32 *, 0x60);
    M2C_FIELD(self, f32 *, 0x134) = M2C_FIELD(data, f32 *, 0x44);
    func_0010D13C(first, (s32)self, (s32)D_006BE3A8, 0, 0x30);
    func_0010CD14((void **)first);
    func_0010CEF4(first, 1);
    func_0010D13C(second, (s32)self, (s32)D_006BE3B8, 0, 0x30);
    func_0010CEF4(second, 1);

    M2C_FIELD(self, s128 *, 0xF0) = a;
    M2C_FIELD(self, _Bool *, 0x12A) = 1;
    M2C_FIELD(self, s128 *, 0x100) = b;
    func_0010D0BC(first, b);
    M2C_FIELD(self, _Bool *, 0x129) = 0;
    M2C_FIELD(self, _Bool *, 0x128) = 0;
    M2C_FIELD(self, f32 *, 0x124) = 4.0f;
    M2C_FIELD(self, f32 *, 0x12C) = 5.0f;
}
