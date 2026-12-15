#include "common.h"

extern s32 D_006925C0;
extern u8 D_006925C8[];
void func_0028419C(void);
void func_0038BE60(void *, void (*)(void));
void func_002A0C58(void);
void func_0029DA84(void);

void func_002A0F80(void) {
    switch (D_006925C0) {
    case 1:
        func_0028419C();
        func_0038BE60(D_006925C8, func_002A0C58);
        break;
    case 2:
        func_0028419C();
        func_0038BE60(D_006925C8, func_0029DA84);
        break;
    }
}
