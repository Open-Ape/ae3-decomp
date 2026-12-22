#include "common.h"
#include "m2c_macros.h"

void *func_00101584();                       /* extern */
M2C_UNK func_001015D0();                         /* extern */
M2C_UNK func_0023CF94();                      /* extern */
s8 func_002445E4();                /* extern */
s8 func_00244608();                /* extern */
s8 func_0024462C();                         /* extern */
s8 func_00244650();                         /* extern */
M2C_UNK *func_00256538();                   /* extern */
M2C_UNK *func_00256554();                   /* extern */
s32 func_00268AA4();                             /* extern */
M2C_UNK func_00268B34();                         /* extern */
M2C_UNK func_00268BB8();                         /* extern */
M2C_UNK func_00268D10();                    /* extern */
M2C_UNK func_0026A4AC();                 /* extern */
s32 func_0026A854();                             /* extern */
M2C_UNK func_0026AFD8();                         /* extern */
M2C_UNK func_0026B01C();                         /* extern */
M2C_UNK func_0026B06C();                         /* extern */
M2C_UNK func_0026B0CC();                         /* extern */
M2C_UNK func_0026B3FC();                    /* extern */
s32 func_002716BC();                                /* extern */
s32 func_00275ED4();                         /* extern */
M2C_UNK func_002767F4();                      /* extern */
M2C_UNK func_002775FC();                    /* extern */
M2C_UNK func_00278E20();                         /* extern */
s32 func_00279350();                                /* extern */
M2C_UNK func_0027A834();                    /* extern */
void **func_0027CCFC();                             /* extern */
M2C_UNK func_0027EBD0();      /* extern */
M2C_UNK func_0027ED78();                         /* extern */
M2C_UNK func_002802F8();                 /* extern */
M2C_UNK func_0028469C();   /* extern */
M2C_UNK func_00284A28();       /* extern */
M2C_UNK func_0035AB88();           /* extern */
s32 func_003713F8();                     /* extern */
s32 func_003AE900();                     /* extern */
s32 func_003AF8F0();                   /* extern */
void *func_003AFDD8();     /* extern */
M2C_UNK func_003B76E8();                    /* extern */
M2C_UNK func_003B76F8();                    /* extern */
M2C_UNK sceGsSyncPath();            /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
void **func_0041B800();                      /* extern */
M2C_UNK memcpy();        /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
void *func_0044E280();                       /* extern */
s32 func_00519EC8();          /* extern */
M2C_UNK func_00519EF8();           /* extern */
M2C_UNK func_0051A448();      /* extern */
M2C_UNK func_0051A51C();           /* extern */
M2C_UNK func_0051A824();       /* extern */
M2C_UNK func_0051B638();           /* extern */
M2C_UNK func_0051B6A0();    /* extern */
M2C_UNK func_0051C9B0();                      /* extern */
M2C_UNK func_0051CD30();                    /* extern */
M2C_UNK func_0051D53C();             /* extern */
M2C_UNK func_0051E4EC();                      /* extern */
M2C_UNK func_0051E60C();                      /* extern */
M2C_UNK func_0051E8F4();               /* extern */
M2C_UNK func_0051EDF0();                   /* extern */
M2C_UNK func_0051F044();           /* extern */
M2C_UNK func_0051FBC8();                         /* extern */
M2C_UNK func_0051FC80();             /* extern */
M2C_UNK func_0051FC90();                      /* extern */
s32 func_00520004();                             /* extern */
M2C_UNK func_00520104();                         /* extern */
s32 func_00520188();                             /* extern */
extern s32 D_0064942C;
extern M2C_UNK D_00649D70;
extern void **D_00649DB0;
extern void *D_00649DC0;
extern s32 D_00649DC4;
extern s32 D_00649DC8;
extern M2C_UNK D_00649DD0;
extern s32 *D_00649DE4;
extern s32 D_0064ADF0;
extern s32 D_0064AE00;
extern M2C_UNK D_0064AEF0;
extern s32 D_0064F6F0;
extern s8 D_0064F6F5;
extern M2C_UNK D_0064F700;
extern s32 D_00650B00;
extern u8 D_00650BA8;
extern M2C_UNK D_00650BB0;
extern M2C_UNK D_006AF758;
extern M2C_UNK D_006EE100;
extern s8 D_0072D4A8;
extern M2C_UNK D_007726B8;
extern s32 D_007726BC;


s32 func_0027A62C(void)
{
  s32 var_v0;
  void *temp_t7;
  temp_t7 = *D_00649DB0;
  if (!(temp_t7 == 0))
  {
#ifdef VERSION_SCPS_15096
    var_v0 = (*((s32 *) (((s8 *) temp_t7) + 8))) == 6;
#else
    var_v0 = (*((s32 *) (((s8 *) temp_t7) + 8))) == 0xA;
#endif
  }
  else
  {
    var_v0 = 1;
  }
  return var_v0 & 0xFF;
}
