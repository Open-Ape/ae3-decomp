#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020AF68();                      /* extern */
extern f32 D_00635488[];

void func_004FB920(void *arg0)
{
  f32 t;
  f32 d;
  f32 a;
  void **new_var;
  f32 b;
  void *temp_t7;
  if ((*((f32 *) (((s8 *) arg0) + 0x5C))) <= (*((f32 *) (((s8 *) arg0) + 0x58)) += D_00635488[0]))
  {
    func_0020AF68(arg0);
    return;
  }
  temp_t7 = *((void **) (((s8 *) arg0) + 0xA4));
  a = *((f32 *) (((s8 *) temp_t7) + 0xD4));
  ;
  *((f32 *) (((s8 *) (*(&arg0))) + 0x64)) = a;
  b = *((f32 *) (((s8 *) temp_t7) + 0xD0));
  *((f32 *) (((s8 *) arg0) + 0x68)) = b;
 dummy_label_286700: ;
  *((f32 *) (((s8 *) arg0) + 0x60)) = ((b - a) * ((*((f32 *) (((s8 *) (*(&arg0))) + 0x58))) / (*((f32 *) (((s8 *) (*(&arg0))) + 0x5C))))) + a;
}
