#include "common.h"
#include "m2c_macros.h"

s32 func_00101584(s32);                             /* extern */
M2C_UNK func_001015D0(s32);                         /* extern */
M2C_UNK func_001C5A14(void *);                      /* extern */
M2C_UNK func_0024D358();                            /* extern */
s32 func_0025C450(s32, s32, s32);                   /* extern */
M2C_UNK func_0035AB88(void *, M2C_UNK);             /* extern */
M2C_UNK func_0036C1F8();                            /* extern */
M2C_UNK func_0036C308(M2C_UNK **);                  /* extern */
M2C_UNK func_0036D5A8();                            /* extern */
M2C_UNK func_0036F150(M2C_UNK, s32, s32);           /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_0042B21C(s32, s32, s32);               /* extern */
s32 func_0044E280(s32);                             /* extern */
s32 func_0044E420(M2C_UNK);                         /* extern */
M2C_UNK func_0049C148(void **);                     /* extern */
M2C_UNK func_004FE580(s32 *, s32 *);                /* extern */
M2C_UNK func_005079D0(void *, s32);                 /* extern */
M2C_UNK func_005094B4(void *, void *);              /* extern */
s32 func_0050AB24(s32, s32, s32, M2C_UNK);          /* extern */
M2C_UNK func_0050AD20(s32);                         /* extern */
M2C_UNK func_0050B6FC(s32);                         /* extern */
M2C_UNK func_0050CC08(s32);                         /* extern */
M2C_UNK func_00626C70(void *);                      /* extern */
M2C_UNK func_00626FB0(s32, s32);                    /* extern */
M2C_UNK func_00627718(s32, s32);                    /* extern */
M2C_UNK func_00627FC0(void *, void *);              /* extern */
void func_0050B42C(void *arg0);                     /* static */
void func_0050B808(u32 arg1, u32 arg2);             /* static */
void func_0050CD18(u32 arg1, u32 arg2);             /* static */
s32 *func_0050D26C(s32 *arg0);                      /* static */
void func_0050DC2C(s32 arg1, s32);                  /* static */
M2C_UNK func_0050DC60(s32, s32, M2C_UNK);           /* static */
extern M2C_UNK D_006A5AC0;
extern M2C_UNK D_006AE290;
extern M2C_UNK D_006AECB0;
extern M2C_UNK D_006AF010;
extern M2C_UNK D_006AF020;
extern M2C_UNK D_006AF088;
extern M2C_UNK D_006AF178;
extern M2C_UNK D_006AF350;
extern M2C_UNK D_006AF370;
extern M2C_UNK D_006AF470;
extern M2C_UNK D_006B01B8;



/*
Decompilation failure in function func_0050DC60:
Cannot find branch target .L0050DC4C
*/


void func_004CE258(s32 arg0, void *arg1)
{
  void *temp_a0;
  void *temp_s0;
  void *var_s1;
  var_s1 = arg1;
  if (arg1 != 0)
  {
    do
    {
      func_004CE258(arg0, *((void **) (((s8 *) var_s1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
#ifdef VERSION_SCPS_15096
      func_006271F8(var_s1 + 0x10);
#else
      func_004CE0BC(var_s1 + 0x10);
#endif
      temp_a0 = var_s1;
      var_s1 = temp_s0;
      func_004CE3C0(temp_a0, 1);
    }
    while (((0, temp_s0)) != 0);
  }
}
