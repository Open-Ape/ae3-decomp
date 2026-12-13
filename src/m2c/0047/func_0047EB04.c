#include "common.h"
#include "m2c_macros.h"

void func_0020B130(void *);
void func_0035AB88(void *, void *);
#include <stdio.h>
extern const char D_006C08D0[];

void func_0047EB04(s32 arg0) {
    struct {
        s128 key[2];
        char name[32];
    } local;

    sprintf(local.name, D_006C08D0, arg0);
    func_0035AB88(local.key, local.name);
    func_0020B130(local.key);
}
