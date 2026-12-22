#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();                          /* extern */
M2C_UNK func_00165220();                      /* extern */
M2C_UNK func_001EA018(); /* extern */
M2C_UNK func_002082CC();        /* extern */
M2C_UNK func_0020AE70(); /* extern */
M2C_UNK func_002573CC();                      /* extern */
M2C_UNK func_00257C78();                      /* extern */
M2C_UNK func_0025B550();                            /* extern */
M2C_UNK func_0025B5F0();                  /* extern */
s32 func_0025B758();                       /* extern */
s32 func_002716BC();                                /* extern */
M2C_UNK func_0027242C();      /* extern */
M2C_UNK func_0028E6A4();                         /* extern */
M2C_UNK func_002C3C68();                   /* extern */
M2C_UNK func_002C6108();                            /* extern */
M2C_UNK func_002E68F4();                         /* extern */
M2C_UNK func_002E6B60();                         /* extern */
M2C_UNK func_002E6CFC();                         /* extern */
M2C_UNK func_002E75C4();                         /* extern */
M2C_UNK func_002E9D04();                      /* extern */
M2C_UNK func_002ED3DC();               /* extern */
M2C_UNK func_002F2F78();                            /* extern */
M2C_UNK func_002F4A04();                    /* extern */
M2C_UNK func_0035AB88();        /* extern */
M2C_UNK func_0036D6F4();                         /* extern */
u32 func_0036F444();                       /* extern */
M2C_UNK func_003713F8();              /* extern */
M2C_UNK func_00371424();         /* extern */
M2C_UNK func_0038D9CC();                     /* extern */
M2C_UNK func_0038DA38();           /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
void *func_0041B800();                       /* extern */
M2C_UNK strcpy();              /* extern */
M2C_UNK func_004D998C();             /* extern */
M2C_UNK func_00543A98();           /* extern */
M2C_UNK func_00543B8C();      /* extern */
M2C_UNK func_0054434C();       /* extern */
M2C_UNK func_00548724();                 /* extern */
M2C_UNK func_0054C6B0();       /* extern */
M2C_UNK func_0054F438();                      /* extern */
M2C_UNK func_0055505C(); /* extern */
M2C_UNK func_00555134(); /* extern */
M2C_UNK func_00556560(); /* extern */
M2C_UNK func_005567E8(); /* extern */
M2C_UNK func_005580A4();   /* extern */
M2C_UNK func_00558E4C();       /* extern */
M2C_UNK func_005592AC();            /* extern */
M2C_UNK func_00559324();            /* extern */
M2C_UNK func_00559750();            /* extern */
M2C_UNK func_005597B0();       /* extern */
M2C_UNK func_0055CDA8();       /* extern */
M2C_UNK func_0055CE3C();       /* extern */
M2C_UNK func_0055E1D8();            /* extern */
M2C_UNK func_0055E264();       /* extern */
extern s32 D_00649D60;
extern s32 D_006931C8;
extern void *D_006931D0;
extern M2C_UNK D_006931D8;
extern M2C_UNK D_006931F8;
extern void *D_006939C8;
extern void *D_006939CC;
extern void *D_00693A1C;
extern s8 D_00693A28;
extern s32 D_00693A4C;
extern void *D_00693A58;
extern void *D_00693C88;
extern void *D_00693D24;
extern void *D_00693D28;
extern void *D_00693ED0;
extern M2C_UNK D_00698E48;
extern M2C_UNK D_006B03B8;
extern M2C_UNK D_006B0430;
extern M2C_UNK D_006B04A0;
extern M2C_UNK D_006B0610;
extern M2C_UNK D_006B0648;
extern M2C_UNK D_006B08A8;
extern M2C_UNK D_006B0970;
extern M2C_UNK D_006B0988;
extern M2C_UNK D_006B09B0;
extern M2C_UNK D_006B09D8;
extern M2C_UNK D_006B09E8;
extern M2C_UNK D_006B0AE0;
extern M2C_UNK D_006B0B10;
extern M2C_UNK D_006B0B60;
extern M2C_UNK D_006B0D30;
extern M2C_UNK D_006B0EC0;
extern M2C_UNK D_006F94D8;
extern M2C_UNK D_006FA170;
extern M2C_UNK D_006FA180;
extern M2C_UNK D_006FA190;
extern M2C_UNK D_006FA1A0;
extern M2C_UNK D_006FA1B0;
extern M2C_UNK D_006FA680;
extern M2C_UNK D_006FAF00;
extern M2C_UNK D_006FAF08;
extern M2C_UNK D_006FD850;
extern M2C_UNK D_006FE8C8;
extern M2C_UNK D_006FE8E0;
extern M2C_UNK D_006FE8F0;
extern M2C_UNK D_006FE908;
extern M2C_UNK D_00701790;
extern M2C_UNK D_007028E8;
extern M2C_UNK D_00702AE0;
extern M2C_UNK D_00704418;
extern M2C_UNK D_00704750;
extern M2C_UNK D_007416C0;
extern M2C_UNK D_00741740;


void func_002EA66C(s32 arg0)
{
  int new_var;
  if (D_00693D28 != 0)
  {
    new_var = arg0 & 0xFF;
#ifdef VERSION_SCPS_15096
    *((s8 *) (((s8 *) D_00693D28) + 0x753)) = (s8) new_var;
#else
    *((s8 *) (((s8 *) D_00693D28) + 0x757)) = (s8) new_var;
#endif
  }
}
