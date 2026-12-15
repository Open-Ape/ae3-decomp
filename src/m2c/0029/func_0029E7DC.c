#include "common.h"

typedef struct {
    s32 f0;
    u8 f4;
} State29E;

extern State29E D_006925C8;
extern s32 D_0069260C;
void func_002A36F0(s32 a);
void func_0028419C(void);
void func_002A5CD0(s32 a);
void func_002A73B4(s32 a);
s32 func_002A3AF4(s32 a);
void func_0038BE60(State29E *s, void (*fn)(void));
void func_0029FFB0(void);

void func_0029E7DC(void)
{
    State29E *s = &D_006925C8;

    if (!s->f4) {
        func_002A36F0(D_0069260C);
        s->f4 = 1;
    }
    func_0028419C();
    func_002A5CD0(D_0069260C);
    func_002A73B4(D_0069260C);
    if (func_002A3AF4(D_0069260C))
        func_0038BE60(s, func_0029FFB0);
}
