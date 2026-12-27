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

extern int Puppet_setMotion(void *, u8 *, int, int, f32);
extern void Puppet_applyMotions(void *);
extern f32 Puppet_getMotionLength(void *, int, int);
extern void Puppet_setRate(void *, u32, f32);
extern void Puppet_show(void *, int);

static inline s128 transfer(s128 input) {
    /* matching device: reuse t7 for consecutive quadword copies. */
    register s128 value asm("t7") = input;
    __asm__("" : "+r"(value));
    return value;
}

/* Begins the dance with all seven monkeys: one in the middle and six that share the other motion. */
void mgsTitleScreen_startGroupDance(Object *self, Params *params)
{
    int i;
    void *p;
    self->e = params->e;
    self->c = params->c;
    self->d = transfer(params->d);
    self->a = transfer(params->a);
    self->b = params->b;

    p = self->first;
    if (Puppet_setMotion(p, params->name, 1, 0, 0.0f)) Puppet_applyMotions(p);
    Puppet_getMotionLength(p, 0, 0);
    Puppet_setRate(self->first, 0, 0.33f);
    p = self->second;
    if (Puppet_setMotion(p, params->otherName, 1, 0, 0.0f)) Puppet_applyMotions(p);
    Puppet_getMotionLength(p, 0, 0);
    Puppet_setRate(self->second, 0, 0.33f);
    for (i = 0; i < 5; ++i) {
        p = self->others[i];
        if (Puppet_setMotion(p, params->otherName, 1, 0, 0.0f)) Puppet_applyMotions(p);
        Puppet_getMotionLength(p, 0, 0);
        Puppet_setRate(self->others[i], 0, 0.33f);
        Puppet_show(self->others[i], 1);
    }
}
