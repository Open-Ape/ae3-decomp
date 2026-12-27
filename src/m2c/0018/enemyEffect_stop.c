#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Info;

s32 EffectHandle_isAlive(void *);
Info *EffectHandle_following(void *);
void EffectHandle_stop(void *, s32);

/* Stops a running effect with its saved mode and reports whether it was alive. */
s32 enemyEffect_stop(void *self) {
    s32 ret;
    if (EffectHandle_isAlive(self) == 0) {
        ret = 0;
    } else {
        EffectHandle_stop(self, EffectHandle_following(self)->b);
        ret = 1;
    }
    return ret;
}
