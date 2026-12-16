#include "common.h"
#include "m2c_macros.h"

typedef struct {
    f32 f;
    u32 *data;
    u32 n, a, b, c;
} Key;

void func_003AFC08(Key *);
void *func_003B7A00(void *, Key *);
s32 func_003B76D0(void *, void *);
u32 func_003B7740(void *, f32);

s32 *func_0028A31C(void);
s32 func_0028A508(s32 *, const char *);

extern void *D_00649434;
extern u32 D_00699A04;
extern void *D_00699A08;
extern const char D_0071CE58[];

void func_003847AC(void)
{
    u32 data[2];
    data[0] = data[1] = 0;
    Key key __attribute__((aligned(16)));
    void *table = M2C_FIELD(D_00649434, void **, 0x28);
    data[0] = func_0028A508(func_0028A31C(), D_0071CE58);
    func_003AFC08(&key);
    key.data = (u32 *)data;
    key.n = 2;
    key.f = 1500.0f;
    D_00699A08 = func_003B7A00(table, &key);
    func_003B76D0(table, D_00699A08);
    D_00699A04 = func_003B7740(table, 0.0f);
}
