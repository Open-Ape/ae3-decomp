#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036C308();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
                    /* extern */
extern void *D_006AF470[];

typedef struct {
    u8 data[0x30];
} E50D8B4;

typedef struct {
    void **vt;
    u8 pad[0x4C];
    E50D8B4 *begin;
    E50D8B4 *end;
    E50D8B4 *cap;
} S50D8B4;

void func_0050DC60(E50D8B4 *, E50D8B4 *, s32);
void func_0050DC2C(E50D8B4 *, s32);

void func_0050D8B4(S50D8B4 *arg0)
{
  E50D8B4 *new_var;
  E50D8B4 *new_var2;
  arg0->vt = D_006AF470;
  new_var = arg0->begin;
  func_0050DC60(new_var, new_var2 = arg0->end, 0);
  func_0050DC2C(arg0->begin, arg0->cap - (*arg0).begin);
  func_0036C308(arg0);
  func_0041A3B0(arg0);
}
