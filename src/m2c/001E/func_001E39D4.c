#include "common.h"
#include "m2c_macros.h"

s32 func_0010091C();                             /* extern */
s32 func_00100958();     /* extern */
s32 func_001D5E90();                        /* extern */
s32 func_001D68AC();                        /* extern */
s32 func_001D73C8();                        /* extern */
s32 func_001D7B60();                        /* extern */
s32 func_001D8530();                        /* extern */
M2C_UNK func_001D8E18();                   /* extern */
M2C_UNK func_001D8E20();                            /* extern */
M2C_UNK func_001D8FE8();                   /* extern */
M2C_UNK func_001D908C();                   /* extern */
M2C_UNK func_001D92E0();              /* extern */
M2C_UNK func_001D92E8();                   /* extern */
M2C_UNK func_001D92F4();                   /* extern */
M2C_UNK func_001DD010();                         /* extern */
M2C_UNK func_001DE998();                      /* extern */
s32 func_001DFC88();                                /* extern */
M2C_UNK func_001E04DC();                            /* extern */
M2C_UNK func_001E06CC();                            /* extern */
M2C_UNK func_001E0FD4();             /* extern */
M2C_UNK func_001E1728();                            /* extern */
s32 func_001E1FE4();                                /* extern */
s32 func_001E4940();                                /* extern */
M2C_UNK func_001E59AC();                     /* extern */
M2C_UNK func_001E79C4();                            /* extern */
void *func_001E7B80();          /* extern */
M2C_UNK func_001E8380();                      /* extern */
M2C_UNK func_001EF084();                 /* extern */
M2C_UNK func_001EF33C();                      /* extern */
M2C_UNK func_001EF418();                      /* extern */
M2C_UNK func_001EF664();                      /* extern */
s32 func_002716BC();                                /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A508();                  /* extern */
s32 func_002BB0D0();                                /* extern */
M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_0036D5A8();                      /* extern */
M2C_UNK func_0036D610();            /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
s32 func_00370488();                      /* extern */
s32 func_0037052C();                             /* extern */
s32 func_003705AC();                                /* extern */
s8 func_003713F8();                      /* extern */
M2C_UNK func_003AFC08();              /* extern */
s64 func_003B11D0();          /* extern */
M2C_UNK func_003B76D0();                    /* extern */
s32 func_003B7A00();                  /* extern */
M2C_UNK func_004159F8();                   /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK memset();                /* extern */
M2C_UNK func_00438E28(); /* extern */
M2C_UNK func_0049C150();                      /* extern */
M2C_UNK func_004C5C78();           /* extern */
M2C_UNK func_004C5CF4();                    /* extern */
M2C_UNK func_004C6B5C();          /* extern */
M2C_UNK func_004C6B6C();                      /* extern */
M2C_UNK func_004C6C08();          /* extern */
M2C_UNK func_004C7480();         /* extern */
M2C_UNK func_004C8C2C(); /* extern */
M2C_UNK func_004C8C6C();                  /* extern */
M2C_UNK func_004C9964();           /* extern */
M2C_UNK func_004CA9E8();          /* extern */
M2C_UNK func_004CA9F8();                      /* extern */
s32 func_001DA138();            /* static */
s32 func_001DA194();            /* static */
extern s32 D_006354CC;
extern s32 D_0063F7E8;
extern M2C_UNK D_0063F840;
extern M2C_UNK **D_0063F880;
extern void *D_0063F8E4;
extern M2C_UNK **D_0063F8EC;
extern s8 D_0063F934;
extern s32 D_0063F938;
extern void *D_00649434;
extern M2C_UNK D_006496F8;
extern s32 D_006496FC;
extern M2C_UNK D_006AD4A0;
extern M2C_UNK D_006AD508;
extern M2C_UNK D_006AD538;
extern M2C_UNK D_006DB2A8;
extern M2C_UNK D_006DB428;
extern M2C_UNK D_006DBBF0;
extern M2C_UNK D_006DBC00;
extern u8 D_0072BFB4;
extern s8 D_0072C7D8;
extern void *D_0073A050;
extern M2C_UNK D_0073A0A8;
extern M2C_UNK D_00771CC0;
/*
Decompilation failure in function func_001E74CC:
Found jr instruction at _chunk.s line 2172, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/


#ifdef VERSION_SCPS_15096
void func_001E39D4(void *arg0)
{
    u64 color = M2C_FIELD(arg0, u64 *, 0x60);
    M2C_FIELD(arg0, u64 *, 0x80) = color & 0xFF;
    M2C_FIELD(arg0, u64 *, 0x88) = (color >> 8) & 0xFF;
    M2C_FIELD(arg0, u64 *, 0x90) = (color >> 16) & 0xFF;
    /* matching device: keep the 64-bit store before the low-word reload. */
    M2C_FIELD(arg0, volatile u64 *, 0x98) = (color >> 24) & 0xFF;
    M2C_FIELD(arg0, u64 *, 0xA0) = color >> 32;
    M2C_FIELD(arg0, u32 *, 0x6C) = M2C_FIELD(arg0, volatile u32 *, 0x98);
}
#else
void func_001E39D4(void *arg0)
{
  u32 temp_t4;
  u32 temp_t6;
  unsigned char new_var;
  temp_t6 = *((u32 *) (((s8 *) arg0) + 0x5C));
  *((s32 *) (((s8 *) arg0) + 0x88)) = 0x80;
  new_var = (s32) (temp_t6 & 0xFF);
  temp_t4 = temp_t6 >> 0x18;
  *((u32 *) (((s8 *) arg0) + 0x84)) = temp_t4;
  *((s32 *) (((s8 *) arg0) + 0x7C)) = (s32) ((temp_t6 >> 8) & 0xFF);
  *((s32 *) (((s8 *) arg0) + 0x80)) = (s32) ((temp_t6 >> 0x10) & 0xFF);
  *((u32 *) (((s8 *) arg0) + 0x64)) = temp_t4;
  *((s32 *) (((s8 *) arg0) + 0x78)) = new_var;
}
#endif
