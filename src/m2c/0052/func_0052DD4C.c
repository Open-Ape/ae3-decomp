#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00252E1C())(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
void *func_0029BE74();                              /* extern */
M2C_UNK (***func_002A8FFC(void *, M2C_UNK (**)(M2C_UNK **)))(M2C_UNK); /* extern */
M2C_UNK func_0036EDFC();                   /* extern */
M2C_UNK (***func_003704E8(s32))(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
extern M2C_UNK (**D_006EFDD8)(M2C_UNK *, M2C_UNK *, M2C_UNK);
extern M2C_UNK (*D_006F0A70)(M2C_UNK **);
extern M2C_UNK (*D_006F0A88)(M2C_UNK **);
extern M2C_UNK (*D_006F0DB8)(M2C_UNK **);
extern M2C_UNK (*D_006F0DC8)(M2C_UNK **);
extern M2C_UNK (*D_006F11C0)(M2C_UNK **);
extern M2C_UNK (*D_006F1250)(M2C_UNK **);
extern M2C_UNK (*D_006F1268)(M2C_UNK **);
extern M2C_UNK (*D_006F1280)(M2C_UNK **);
extern M2C_UNK (*D_006F12A0)(M2C_UNK **);
extern M2C_UNK (*D_006F12B8)(M2C_UNK **);
extern M2C_UNK (*D_006F12C8)(M2C_UNK **);
extern M2C_UNK (*D_006F12E0)(M2C_UNK **);
extern M2C_UNK (*D_006F12F8)(M2C_UNK **);
extern M2C_UNK (*D_006F1310)(M2C_UNK **);
extern M2C_UNK (*D_006F1320)(M2C_UNK **);
extern M2C_UNK (*D_006F13A0)(M2C_UNK **);
extern M2C_UNK (*D_006F13B0)(M2C_UNK **);
extern M2C_UNK (*D_006F1580)(M2C_UNK **);
extern M2C_UNK (*D_006F1600)(M2C_UNK **);
extern M2C_UNK (*D_006F1618)(M2C_UNK **);
extern M2C_UNK (*D_006F1630)(M2C_UNK **);
extern M2C_UNK (*D_006F1648)(M2C_UNK **);
extern M2C_UNK (*D_006F1660)(M2C_UNK **);
extern M2C_UNK (*D_006F1678)(M2C_UNK **);
extern M2C_UNK (*D_006F1690)(M2C_UNK **);
extern M2C_UNK (*D_006F16A8)(M2C_UNK **);
extern M2C_UNK (*D_006F16C0)(M2C_UNK **);
extern M2C_UNK (*D_006F16D8)(M2C_UNK **);
extern M2C_UNK (*D_006F16F0)(M2C_UNK **);
extern M2C_UNK (*D_006F17A0)(M2C_UNK **);
extern M2C_UNK D_006F19D0;

typedef struct { s32 f0; u8 f4; u8 f5; } Sfunc_0052DD4CB;
typedef struct { u8 pad[0x30]; Sfunc_0052DD4CB *f30; } Sfunc_0052DD4CA;

void func_0052DD4C(Sfunc_0052DD4CA *arg0)
{
  Sfunc_0052DD4CB *temp_v0;
  Sfunc_0052DD4CA *new_var3;
  int new_var4;
  Sfunc_0052DD4CB *new_var;
  Sfunc_0052DD4CB *new_var2;
  func_0036EDFC(&D_006F19D0);
  temp_v0 = func_0029BE74();
  new_var2 = temp_v0;
  new_var3 = arg0;
  new_var3->f30 = new_var2;
 do { new_var = new_var2; new_var->f5 = 1; } while (new_var4 = 0);
}
