#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK LoadExecPS2(M2C_UNK *, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK free(s32);                                  /* extern */
s32 func_001008E0();        /* extern */
s32 func_0010091C();                        /* extern */
s32 func_00100958();        /* extern */
s32 func_00100994();                        /* extern */
s32 func_00100A88();                        /* extern */
s32 func_00100AD4();                        /* extern */
s32 func_00100B24();                   /* extern */
s32 func_00100B64();                   /* extern */
s32 func_00100BBC();                        /* extern */
s32 func_00100BD4();                        /* extern */
s32 func_00101674();                    /* extern */
s32 func_0015DB58();                             /* extern */
M2C_UNK func_001D8E18();                       /* extern */
M2C_UNK func_001D92E0();                  /* extern */
M2C_UNK func_001D92F4();                       /* extern */
M2C_UNK func_001D9A4C();                            /* extern */
void **func_001DA1D4();                      /* extern */
M2C_UNK func_001DA1E8();                     /* extern */
s32 func_001DD6F8();                            /* extern */
M2C_UNK func_001DE998();                      /* extern */
M2C_UNK func_001DEA58();            /* extern */
M2C_UNK func_001DEEA4();            /* extern */
M2C_UNK func_001EDFFC();           /* extern */
M2C_UNK func_001EE308();                            /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A508();                  /* extern */
M2C_UNK func_002BB3BC(); /* extern */
M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_0036D5A8();                      /* extern */
void *func_0036EDAC();     /* extern */
M2C_UNK func_0036EDE8();                      /* extern */
s32 func_003C5A70();                    /* extern */
M2C_UNK func_004159F8();                   /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK func_0042BDA0(); /* extern */
M2C_UNK func_00435D60(); /* extern */
s32 func_00435E80();                          /* extern */
void *func_00435EA0();               /* extern */
M2C_UNK func_004363D8();                 /* extern */
s32 func_004388F8();                         /* extern */
void *func_00438E28();  /* extern */
M2C_UNK func_00439240();                            /* extern */
M2C_UNK func_0043C100();                        /* extern */
M2C_UNK func_0043DF08();                      /* extern */
M2C_UNK func_0043EA78();            /* extern */
s32 func_0043ECE0();                   /* extern */
M2C_UNK func_0043FBF0();              /* extern */
M2C_UNK *func_0044E280();                    /* extern */
M2C_UNK *func_0044E420();                    /* extern */
M2C_UNK func_0049A688();                     /* extern */
M2C_UNK func_004C594C();                      /* extern */
M2C_UNK func_004C5B1C(); /* extern */
M2C_UNK func_004C5C78();           /* extern */
M2C_UNK func_004C5CF4();                    /* extern */
M2C_UNK func_004C5D14();         /* extern */
M2C_UNK func_004C5D6C();             /* extern */
M2C_UNK *malloc(M2C_UNK);                           /* extern */
M2C_UNK memcpy(void *, void *, s32);                /* extern */
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */
s32 sceCdGetError();                                /* extern */
M2C_UNK sceCdInit(M2C_UNK);                         /* extern */
s32 sceCdRead(void *, s32, void *, s8 *);           /* extern */
s32 sceCdReadIOPm(void *, s32, void *, s8 *);       /* extern */
M2C_UNK sceCdSync(M2C_UNK);                         /* extern */
M2C_UNK sceClose(s8 *);                             /* extern */
M2C_UNK sceDclose(s32);                             /* extern */
s32 sceDopen(s32);                                  /* extern */
s32 sceDread(s32, void *);                          /* extern */
s32 sceLseek(s8 *, s32, M2C_UNK);                   /* extern */
s32 sceOpen(s8 *, s32, s32);                        /* extern */
s32 sceRead(s8 *, s32, s32);                        /* extern */
M2C_UNK sceSifAddCmdHandler(s32, void (*)(void *, void *), void *); /* extern */
void *sceSifAllocSysMemory(M2C_UNK, s32, M2C_UNK);  /* extern */
s32 sceSifGetOtherData(M2C_UNK *, void *, void *, s32); /* extern */
M2C_UNK sceSifInitRpc(M2C_UNK);                     /* extern */
s32 sceWrite(s32, s32, s32);                        /* extern */
s32 strchr(M2C_UNK);                                /* extern */
s32 strcmp(s32, s32);                               /* extern */
M2C_UNK strcpy(s32, s32);                           /* extern */
s32 strlen(s32);                                    /* extern */
s32 strncmp(M2C_UNK *, M2C_UNK *, M2C_UNK);         /* extern */
s32 func_001DA194();            /* static */
s32 func_001DA880(); /* static */
s32 func_001DA940(); /* static */
s32 func_001DAC20(); /* static */
s32 func_001DAF20(); /* static */
s32 func_001DB164(); /* static */
s32 func_001DB428(); /* static */
s32 func_001DB6A4(); /* static */
s32 func_001DB798();           /* static */
s32 func_001DD010();                      /* static */
extern u8 *D_00635268;
extern s32 D_0063526C;
extern s32 D_00635474;
extern s32 D_0063F6D0;
extern u32 D_0063F6D8;
extern s32 D_0063F6DC;
extern s32 D_0063F6E0;
extern void *D_0063F6F0;
extern s32 D_0063F6F4;
extern M2C_UNK D_0063F6F8;
extern s32 D_0063F7E8;
extern M2C_UNK D_0063F800;
extern M2C_UNK D_0063F840;
extern M2C_UNK **D_0063F880;
extern M2C_UNK D_006AD4A0;
extern M2C_UNK D_006AD508;
extern M2C_UNK D_006AD518;
extern M2C_UNK D_006DB078;
extern M2C_UNK D_006DB080;
extern M2C_UNK D_006DB088;
extern M2C_UNK D_006DB090;
extern M2C_UNK D_006DB098;
extern M2C_UNK D_006DB0A8;
extern M2C_UNK D_006DB0B8;
extern M2C_UNK D_006DB0C8;
extern M2C_UNK D_006DB0D8;
extern M2C_UNK D_006DB0F0;
extern M2C_UNK D_006DB110;
extern M2C_UNK D_006DB138;
extern M2C_UNK D_006DB288;
extern M2C_UNK D_006DB290;
extern M2C_UNK D_006DB298;
extern M2C_UNK D_006DB2A8;
extern M2C_UNK D_006DB2F8;
extern M2C_UNK D_006DB380;
extern M2C_UNK D_006DB3C0;
extern M2C_UNK D_006DB428;
extern M2C_UNK D_006DB430;
extern M2C_UNK D_006DB448;
extern M2C_UNK D_006DB450;
extern M2C_UNK D_006DB458;
extern M2C_UNK D_006DB460;
extern M2C_UNK D_006DB478;
extern M2C_UNK D_006DB490;
extern u8 D_0072BFB4;
extern s8 D_0072C7A0;
extern s8 D_0072C7D8;
extern M2C_UNK D_00734070;
extern void *D_00771798;
extern s32 D_00771CC0;
extern s32 D_00771CC8;
extern s32 D_00771CCC;

u8 func_001DA138(s32 arg0, u8 *arg1, s8 *arg2) {
    s32 n;
    u8 *p;

    n = 0;
    while (*arg2 != 0) {
        arg2++;
        n++;
    }
    arg1[8] = 0;
    p = arg1 + 0x48;
    while (n != 0) {
        *--p = *--arg2;
        if (((s8 *)arg1)[8] != 0) {
            return 0;
        }
        n--;
    }
    *(u8 **)arg1 = p;
    return 1;
}
