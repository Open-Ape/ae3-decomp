#include "common.h"

typedef struct {
    u16 unk0;
    u8 pad2[0xE];
} Entry_00101334;

extern Entry_00101334 *D_0062EB94;
extern u8 *D_0062EB98;
extern s32 D_0062EB9C;
extern s32 D_0062EBA0;
extern s32 DIntr(void);
extern s32 func_0043FBF0(void);

s32 func_00101334(s32 id)
{
    s32 ret = 0;
    s32 st;

    if (D_0062EB9C == 0 || id < 0 || id >= D_0062EBA0) {
        return -1;
    }
    st = DIntr();
    if (*(u16 *)((u8 *)D_0062EB94 + (id << 4)) == 0xFFFF) {
        D_0062EB9C--;
        D_0062EB98[D_0062EB9C] = id;
    } else {
        ret = -1;
    }
    if (st != 0) {
        func_0043FBF0();
    }
    return ret;
}
