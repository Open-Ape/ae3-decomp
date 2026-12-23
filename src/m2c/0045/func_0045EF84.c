#include "common.h"

typedef struct {
    u8 pad[0xE0];
    char *owner;
    u8 padE4[0x54];
    void *children[6];
    u8 pad150[0xD20];
    void *state;
} Object;

extern void *_Znwj(u32);
extern int func_0010F894(char *);
extern void boss_LaserGoli2_construct(void *, int, const char *);
extern void func_0010CD14(void **);
extern const char D_006BC778[], D_006BC788[], D_006BC798[];
extern const char D_006BC7A8[], D_006BC7B8[], D_006BC7C8[];

void func_0045EF84(Object *self)
{
    const char *names[6] = {
        D_006BC778, D_006BC788, D_006BC798, D_006BC7A8, D_006BC7B8, D_006BC7C8
    };
    u32 i;
    for (i = 0; i < 6; i++) {
        if (!self->children[i]) {
            void *child = _Znwj(0x4C0);
            boss_LaserGoli2_construct(child, func_0010F894(self->owner), names[i]);
            self->children[i] = child;
        }
    }
    func_0010CD14(&self->state);
}
