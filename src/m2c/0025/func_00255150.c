#include "common.h"
#include "m2c_macros.h"

void *func_0036EDAC();     /* extern */
void **func_0041B800();                      /* extern */
extern M2C_UNK D_006AF370;
extern M2C_UNK D_006EB788;

typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
    s32 unkC;
    void *unk10;
    void *unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad24[0x90 - 0x24];
    s32 unk90;
} Obj255150;

void func_00255150(Obj255150 **arg0, M2C_UNK *arg1, s32 arg2, s32 arg3, s32 arg4)
{
  void **new_var;
  Obj255150 *p;
  void *v;
  p = (Obj255150 *) func_0041B800(0xA0);
  p->unk0 = 0;
  v = (void *) func_0036EDAC(arg2, arg1, &D_006EB788);
  *arg0 = p;
  p->unk1C = arg2;
  p->unk20 = arg3;
  p->unk90 = arg4;
  p->unk8 = &D_006AF370;
  p->unk4 = *(new_var = &v);
  p->unkC = 0;
  p->unk10 = v;
  p->unk18 = 0;
  p->unk14 = v;
}
