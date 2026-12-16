/* matching device: -fforce-addr and -fno-guess-branch-probability preserve the retail instruction order. */
#include "common.h"

typedef struct {
    u8 pad[0x80];
    s128 a, b, c, d, e;
    u8 padD0[0x20];
    void *first, *second, *others[5];
} Object;

typedef struct {
    u8 name[32], otherName[32];
    s128 e, unused, c, d, a, b;
} Params;

extern int func_00276B68(void *, u8 *, int, int, f32);
extern void func_002767F4(void *);
extern f32 func_002773D4(void *, int, int);
extern void func_00277118(void *, u32, f32);
extern void func_0027651C(void *, int);

static inline s128 transfer(s128 input) {
    /* matching device: reuse t7 for consecutive quadword copies. */
    register s128 value asm("t7") = input;
    __asm__("" : "+r"(value));
    return value;
}

void func_002D54D4(Object *self, Params *params)
{
    int i;
    void *p;
    self->e = params->e;
    self->c = params->c;
    self->d = transfer(params->d);
    self->a = transfer(params->a);
    self->b = params->b;

    p = self->first;
    if (func_00276B68(p, params->name, 1, 0, 0.0f)) func_002767F4(p);
    func_002773D4(p, 0, 0);
    func_00277118(self->first, 0, 0.33f);
    p = self->second;
    if (func_00276B68(p, params->otherName, 1, 0, 0.0f)) func_002767F4(p);
    func_002773D4(p, 0, 0);
    func_00277118(self->second, 0, 0.33f);
    for (i = 0; i < 5; ++i) {
        p = self->others[i];
        if (func_00276B68(p, params->otherName, 1, 0, 0.0f)) func_002767F4(p);
        func_002773D4(p, 0, 0);
        func_00277118(self->others[i], 0, 0.33f);
        func_0027651C(self->others[i], 1);
    }
}
