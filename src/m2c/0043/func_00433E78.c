#include "common.h"
#include "m2c_macros.h"

/* Warning: missing "jr $ra" in last block of func_00424578 (.L0042461C). */
/* Warning: missing "jr $ra" in last block of func_00426E38 (.L00426E94). */
/* Warning: missing "jr $ra" in last block of func_00427380 (.L004273F8). */
/* Warning: missing "jr $ra" in last block of func_00428B50 (initial). */
s32 DIntr();                                        /* extern */
M2C_UNK __malloc_lock();                            /* extern */
M2C_UNK __malloc_unlock(s32 *);                     /* extern */
s32 __muldi3(u64, s32);                             /* extern */
M2C_UNK __pack_d(void *, s32, s32, s32, s64);       /* extern */
M2C_UNK __pack_f(void *, s32, s32, s32, s32);       /* extern */
void *__sfp(s32);                                   /* extern */
s32 __sfvwrite(s32, void *, u8 **, s32, s32);       /* extern */
M2C_UNK __sinit(s32 *);                             /* extern */
M2C_UNK __smakebuf(void *);                         /* extern */
s32 __swsetup(void *);                              /* extern */
s64 __umoddi3(u64, s32);                            /* extern */
M2C_UNK _free_r(s32 *, void *);                     /* extern */
void *_malloc_r(s32 *, s32 *);                      /* extern */
M2C_UNK _vfprintf_r(s32, s32, s64 *);               /* extern */
s32 fflush(void *);                                 /* extern */
M2C_UNK free(u32 *);                                /* extern */
u64 func_00422D30(u64, u64);                        /* extern */
s64 func_00423E88(s64, s64);                        /* extern */
u8 *func_00424628(u8 *, void *);                    /* extern */
u8 *func_004246B8(u8, u32, u8 *, void *);           /* extern */
u32 func_00424808(s32);                             /* extern */
u32 func_00424810(s32);                             /* extern */
u32 func_00424818(s32);                             /* extern */
s32 func_00425430(M2C_UNK *, M2C_UNK *, s32);       /* extern */
M2C_UNK func_00425678();                            /* extern */
M2C_UNK func_004258A8(void *, M2C_UNK *, M2C_UNK);  /* extern */
s64 func_00425FB8(void *, M2C_UNK *);               /* extern */
s64 func_00426350(void *, M2C_UNK *);               /* extern */
M2C_UNK func_004268A8();                            /* extern */
void *func_00426F30(s32, u32, void *, u32 *);       /* extern */
s64 func_00427400(s32);                             /* extern */
s32 func_004274D0(u32 *arg0, u32 arg1, u32 arg2);   /* extern */
s32 func_004275C0(u32 *arg0, u32 arg1, u32 arg2);   /* extern */
s64 func_00427918(u32 *, u32);                      /* extern */
void *func_00427C20(u32 *, M2C_UNK *, u32);         /* extern */
M2C_UNK func_004285D8(u32 *, s32 (*)(u32 *, u32, u32), u32 *, u32 *); /* extern */
u32 func_00428B28(s32);                             /* extern */
M2C_UNK func_00429210(s32, M2C_UNK *, s32);         /* extern */
s32 func_00429DA8(s32 *, s16, void *);              /* extern */
s16 func_0042B490(s32, s32, s32, M2C_UNK);          /* extern */
s32 func_0042B710(void *);                          /* extern */
s32 func_0042B9E0(s32);                             /* extern */
s64 func_0042E970(M2C_UNK, M2C_UNK);                /* extern */
s32 func_0042EEE8(void *);                          /* extern */
s32 func_0042FFB0(void *, M2C_UNK *, s64 *);        /* extern */
M2C_UNK func_004318B0(s32, void *, s32, s64 *, s32, s32, M2C_UNK *, s32, s32, s32 *); /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
u32 *malloc(s32);                                   /* extern */
M2C_UNK memcpy(void *, void *, u8);                 /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
s32 strlen(u8 *, u8 *, s32, u8 *);                  /* extern */
void func_00428288(u32 *arg0);                      /* static */
s32 func_00429930(void *arg0, s32 arg1, s32 arg2);  /* static */
extern s32 D_006A1008;
extern s32 *D_006A1300;
extern M2C_UNK D_006A1310;
extern void *D_006A1318;
extern M2C_UNK D_0072A350;
extern M2C_UNK D_0072A400;
extern M2C_UNK D_0072A550;
extern M2C_UNK D_0072B1E8;
extern u8 D_007696D0;
extern s8 D_007696D1;
extern s8 D_007696D2;
extern s8 D_007696D3;
extern s8 D_007696D4;
extern s8 D_007696D5;
extern s8 D_007696D6;
extern s8 D_007696D7;
extern s8 D_007696D8;
extern s8 D_007696D9;
extern s8 D_007696DA;
extern s8 D_007696DB;
extern s8 D_007696DC;
extern s8 D_007696DD;
extern s8 D_007696DE;
extern s8 D_007696DF;
extern s8 D_007696E0;
extern s8 D_007696E1;
extern s8 D_007696E2;
extern s8 D_007696E3;
extern s8 D_007696E4;
extern s8 D_007696E5;
extern s8 D_007696E6;
extern s8 D_007696E7;
extern s8 D_007696E8;
extern s8 D_007696E9;
extern s8 D_007696EA;
extern s8 D_007696EB;
extern s8 D_007696EC;
extern s8 D_007696ED;
extern s8 D_007696EE;
extern s8 D_007696EF;
extern s8 D_007696F0;
extern s8 D_007696F1;
extern s8 D_007696F2;
extern s8 D_007696F3;
extern s8 D_007696F4;
extern s8 D_007696F5;
extern s8 D_007696F6;
extern s8 D_007696F7;
extern s8 D_007696F8;
extern s8 D_007696F9;
extern s8 D_007696FA;
extern s8 D_007696FB;
extern s8 D_007696FC;
extern s8 D_007696FD;
extern s8 D_007696FE;
extern s8 D_007696FF;
extern s8 D_00769700;
extern s8 D_00769701;
extern s8 D_00769702;
extern s8 D_00769703;
extern s8 D_00769704;
extern s8 D_00769705;
extern s8 D_00769706;
extern s8 D_00769707;
extern s8 D_00769708;
extern s8 D_00769709;
extern s8 D_0076970A;
extern s8 D_0076970B;
extern s8 D_0076970C;
extern s8 D_0076970D;
extern s8 D_0076970E;
extern s8 D_0076970F;
extern s8 D_00769710;
extern s8 D_00769711;
extern s8 D_00769712;
extern s8 D_00769713;
extern s8 D_00769714;
extern s8 D_00769715;
extern s8 D_00769716;
extern s8 D_00769717;
extern s8 D_00769718;
extern s8 D_00769719;
extern s8 D_0076971A;
extern s8 D_0076971B;
extern s8 D_0076971C;
extern s8 D_0076971D;
extern s8 D_0076971E;
extern s8 D_0076971F;
extern s8 D_00769720;
extern s8 D_00769721;
extern s8 D_00769722;
extern s8 D_00769723;
extern s8 D_00769724;
extern s8 D_00769725;
extern s8 D_00769726;
extern s8 D_00769727;
extern s8 D_00769728;
extern s8 D_00769729;
extern s8 D_0076972A;
extern s8 D_0076972B;
extern s8 D_0076972C;
extern s8 D_0076972D;
extern s8 D_0076972E;
extern s8 D_0076972F;
extern s8 D_00769730;
extern s8 D_00769731;
extern s8 D_00769732;
extern s8 D_00769733;
extern s8 D_00769734;
extern s8 D_00769735;
extern s8 D_00769736;
extern s8 D_00769737;
extern s8 D_00769738;
extern s8 D_00769739;
extern s8 D_0076973A;
extern s8 D_0076973B;
extern s8 D_0076973C;
extern s8 D_0076973D;
extern s8 D_0076973E;
extern s8 D_0076973F;
extern s8 D_00769740;
extern s8 D_00769741;
extern s8 D_00769742;
extern s8 D_00769743;
extern s8 D_00769744;
extern s8 D_00769745;
extern s8 D_00769746;
extern s8 D_00769747;
extern s8 D_00769748;
extern s8 D_00769749;
extern s8 D_0076974A;
extern s8 D_0076974B;
extern s8 D_0076974C;
extern s8 D_0076974D;
extern s8 D_0076974E;
extern s8 D_0076974F;
extern s8 D_00769750;
extern s8 D_00769751;
extern s8 D_00769752;
extern s8 D_00769753;
extern s8 D_00769754;
extern s8 D_00769755;
extern s8 D_00769756;
extern s8 D_00769757;
extern s8 D_00769758;
extern s8 D_00769759;
extern s8 D_0076975A;
extern s8 D_0076975B;
extern s8 D_0076975C;
extern s8 D_0076975D;
extern s8 D_0076975E;
extern s8 D_0076975F;
extern s8 D_00769760;
extern s8 D_00769761;
extern s8 D_00769762;
extern s8 D_00769763;
extern s8 D_00769764;
extern s8 D_00769765;
extern s8 D_00769766;
extern s8 D_00769767;
extern s8 D_00769768;
extern s8 D_00769769;
extern s8 D_0076976A;
extern s8 D_0076976B;
extern s8 D_0076976C;
extern s8 D_0076976D;
extern s8 D_0076976E;
extern s8 D_0076976F;
extern s8 D_00769770;
extern s8 D_00769771;
extern s8 D_00769772;
extern s8 D_00769773;
extern s8 D_00769774;
extern s8 D_00769775;
extern s8 D_00769776;
extern s8 D_00769777;
extern s8 D_00769778;
extern s8 D_00769779;
extern s8 D_0076977A;
extern s8 D_0076977B;
extern s8 D_0076977C;
extern s8 D_0076977D;
extern s8 D_0076977E;
extern s8 D_0076977F;
extern s32 D_00769784;
extern void *D_00769788;
extern M2C_UNK __sread;
extern M2C_UNK __sseek;
extern M2C_UNK func_0042BF00;
extern M2C_UNK func_0042C088;
extern M2C_UNK func_0042C170;
/*
Decompilation failure in function func_00424F20:
Found jr instruction at _chunk_524.s line 349, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x1140, 0x1144, 0x1148, 0x114c, 0x1150, 0x1154, 0x1158, 0x115c, 0x1160, 0x1164, 0x1168, 0x116c, 0x1170, 0x1174, 0x1178, 0x117c, 0x1180, 0x1184, 0x1188, 0x118c, 0x1190, 0x1194, 0x1198, 0x119c, 0x11a0, 0x11a4, 0x11a8, 0x11ac, 0x11b0, 0x11b4, 0x11b8, 0x11bc, 0x11c0, 0x11c4, 0x11c8, 0x11cc, 0x11f0, 0x11f4, 0x11f8, 0x11fc, 0x1200, 0x1204, 0x1208, 0x120c, 0x1210, 0x1214, 0x1218, 0x121c, 0x1220, 0x1224], gap at: 0x11d0. */
/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x5f0, 0x5f4, 0x5f8, 0x5fc, 0x600, 0x604, 0x608, 0x60c, 0x610, 0x614, 0x618, 0x61c, 0x620, 0x624, 0x628, 0x62c, 0x630, 0x634, 0x638, 0x63c, 0x640, 0x644, 0x648, 0x64c, 0x650, 0x654, 0x658, 0x65c, 0x660, 0x664, 0x668, 0x66c, 0x670, 0x674, 0x678, 0x67c, 0x6a0, 0x6a4, 0x6a8, 0x6ac, 0x6b0, 0x6b4, 0x6b8, 0x6bc, 0x6c0, 0x6c4, 0x6c8, 0x6cc, 0x6d0, 0x6d4], gap at: 0x680. */
/*
Decompilation failure in function func_0042C730:
Found jr instruction at _chunk_524.s line 3498, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/


s16 func_00433E78(s32 *arg0, void *arg1, s32 *arg2)
{
  s16 var_v0;
  s32 var_t4;
  s32 var_t5;
  s32 var_t7;
  s8 temp_t6;
  s8 temp_t7;
  temp_t6 = *((s8 *) (((s8 *) arg1) + 0));
  switch (temp_t6)
  {
    case 0x61:
      var_v0 = 0x108;
      var_t4 = 1;
      var_t5 = 0x208;
      block_8:
    temp_t7 = *((s8 *) (((s8 *) arg1) + 1));

      if (temp_t7 != 0)
    {
      if ((temp_t7 == 0x2B) || ((var_t7 = var_t4 | var_t5, (*((s8 *) (((s8 *) arg1) + 2))) == 0x2B)))
      {
        var_v0 = 0x10;
        var_t4 = 2;
        goto block_12;
      }
    }
    else
    {
      block_12:
      ;

    }
      *arg2 = var_t4 | var_t5;
      return var_v0;

    default:
      if (var_t4)
    {
      *arg0 = 0x16;
      return 0;
    }
    else
    {
      *arg0 = 0x16;
      return 0;
    }

    case 0x77:
      var_v0 = 8;
      var_t4 = 1;
      var_t5 = 0x600;
      goto block_8;

    case 0x72:
      var_v0 = 4;
      var_t4 = 0;
      var_t5 = 0;
      goto block_8;

  }

}
