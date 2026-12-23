#include "common.h"

typedef struct {
    u8 data[0x20];
} Value;

void script_getName(Value *, void *, s32, const char *, s32);
f32 script_getNumber(void *, s32, const char *, f32);
void MGSBossProcEntity_create(Value *, Value *, s32);

extern const char D_006E0AB8[];
extern const char D_006E1DF0[];
extern const char D_006E1E00[];

void script_new_ent_MGSBossProc(void *L)
{
    Value a, b;
    script_getName(&a, L, 2, D_006E0AB8, 0);
    script_getName(&b, L, 2, D_006E1DF0, 0);
    MGSBossProcEntity_create(&a, &b, (s32)script_getNumber(L, 2, D_006E1E00, 0.0f));
}
