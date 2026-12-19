#include "common.h"

typedef struct {
    u8 pad00[0x94];
    f32 limit;
    u8 pad98[0x28];
} Entry;

extern Entry D_00694170[];

s32 func_0025B1E0(void *);
void func_0025B2AC(void *);
void func_002EBF94(void *, Entry *);
void func_002ED3DC(void *, s32, void *);
void func_002EC0C0(void *);
void func_002EB964(void *);

void func_002ED674(u8 *self, void *arg)
{
    s32 r = func_0025B1E0(arg);

    switch (r) {
    case 0:
        func_002EBF94(self, &D_00694170[*(s32 *)(self + 0x2A4)]);
        func_0025B2AC(arg);
        break;
    case 1:
        {
            f32 ratio = *(f32 *)(*(u8 **)(self + 0x250) + 0x100) / *(f32 *)(self + 0x254);
            if (D_00694170[*(s32 *)(self + 0x2A4)].limit <= ratio)
                func_002ED3DC(self, -1, arg);
        }
        break;
    }
    func_002EC0C0(self);
    func_002EB964(self);
}
