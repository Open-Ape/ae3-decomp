#include "common.h"
#include "screen_layout.h"

typedef struct Obj {
    u8 pad00[0x10];
    char name[0x20];
    s32 handle;
    s32 state;
} Obj;

extern char D_006E6DF8[];
extern char D_006E6E50[];
extern u8 D_00699D38[];
s32 sprintf(char *, const char *, ...);
s32 func_001E8D68(char *, char *);
s32 func_003704E8(s32);
s32 func_0038AA78(void *, s32);
void entities_setRunningKinds(s32);
void entities_clearRunsAlways(void);
void func_001F0268(s32);

s32 func_004EF700(Obj *self) {
    char buf[0x80];

    if (self->state == 0) {
        sprintf(buf, D_006E6DF8, self->name);
        self->handle = func_001E8D68(D_006E6E50, buf);
        PLACE_LABEL(func_003704E8(self->handle), m2c_ee_vec4_bits(64.0f, 200.0f, 1.0f, 1.0f));
        self->state++;
    } else if (func_0038AA78(D_00699D38, 0) == 5) {
        entities_setRunningKinds(-1);
        entities_clearRunsAlways();
        func_001F0268(func_003704E8(self->handle));
        return 0;
    }
    return 1;
}
