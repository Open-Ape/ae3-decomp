#include "common.h"
#include "m2c_macros.h"

/* Warning: missing "jr $ra" in last block of func_00100388 (initial). */
s32 func_00100F7C();                                /* extern */
M2C_UNK func_00101574();                         /* extern */
s32 func_00101AA8();                             /* extern */
void *func_00101B94();                /* extern */
M2C_UNK func_00102608();                   /* extern */
s32 func_00103444();              /* extern */
M2C_UNK func_001070FC();                            /* extern */
s32 func_00107898();                     /* extern */
f32 func_0010C3DC(); /* extern */
M2C_UNK func_0010DA84();                      /* extern */
M2C_UNK func_0010DB3C();          /* extern */
M2C_UNK func_0010DB50();                   /* extern */
M2C_UNK func_0010DE0C();                         /* extern */
M2C_UNK func_0010E024(); /* extern */
M2C_UNK func_0010E2FC();     /* extern */
M2C_UNK func_0010E794();                      /* extern */
s32 func_0010E7F0();                        /* extern */
M2C_UNK func_0010E974();                         /* extern */
M2C_UNK func_0010F89C();                     /* extern */
M2C_UNK func_0010F8AC();                     /* extern */
M2C_UNK func_0010F8BC();                         /* extern */
M2C_UNK func_0010FEDC();                            /* extern */
M2C_UNK func_00111B14();               /* extern */
void *func_001C4F5C();                /* extern */
void *func_001C55B4();                              /* extern */
void *func_001CEBC4();                   /* extern */
s32 func_001CEC08();                      /* extern */
M2C_UNK func_0020AE18(); /* extern */
M2C_UNK func_0020AE70(); /* extern */
M2C_UNK func_0020B0E4();                         /* extern */
void *func_0020B130();                     /* extern */
void *func_0020BA94();                              /* extern */
M2C_UNK func_0020BC18();                            /* extern */
M2C_UNK func_0020BC24();                            /* extern */
M2C_UNK func_0020BD78();     /* extern */
void **func_00221644();                         /* extern */
M2C_UNK func_00234FEC();     /* extern */
M2C_UNK func_002460A0();                 /* extern */
s32 func_00246F88();                  /* extern */
s32 func_002564AC();          /* extern */
s32 func_0025F0CC();                                /* extern */
s32 func_0025F14C();                     /* extern */
M2C_UNK func_0025F5DC();               /* extern */
M2C_UNK func_00267F8C();              /* extern */
s32 func_002689F8();                          /* extern */
s32 func_00268A50();                          /* extern */
s32 func_00268AA4();                             /* extern */
M2C_UNK func_0026CC74();                     /* extern */
M2C_UNK func_00276234();              /* extern */
M2C_UNK func_0027651C();                 /* extern */
M2C_UNK func_00276538();                /* extern */
M2C_UNK func_00285C44(); /* extern */
M2C_UNK func_002ABCA0();           /* extern */
s32 func_002B803C();                             /* extern */
M2C_UNK func_002B81CC();                /* extern */
M2C_UNK func_002B8354();           /* extern */
void **func_0032D214();                             /* extern */
void *func_00359E74();               /* extern */
M2C_UNK func_0035A8D0();         /* extern */
M2C_UNK func_0035AB88();        /* extern */
M2C_UNK func_00364890();          /* extern */
f32 func_0036DA14();                             /* extern */
f32 func_0036DBF4();                             /* extern */
f32 func_0036DEC8();                             /* extern */
M2C_UNK func_003AFC08();                   /* extern */
s32 func_003AFE58();           /* extern */
M2C_UNK func_003B2AE0();            /* extern */
M2C_UNK func_003B76D0();                    /* extern */
s32 func_003B7740();                    /* extern */
M2C_UNK func_003B7798();                    /* extern */
s32 func_003B7A00();                  /* extern */
M2C_UNK func_003BE100();            /* extern */
M2C_UNK func_0041A3B0();                    /* extern */
void ***func_0041B800();                     /* extern */
void ***func_0041B8B0();                         /* extern */
M2C_UNK func_00440258();                            /* extern */
M2C_UNK func_00441F40();          /* extern */
M2C_UNK func_00441F70();      /* extern */
M2C_UNK func_00442060();                      /* extern */
M2C_UNK func_00442150();                    /* extern */
M2C_UNK func_00442374();                    /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);          /* extern */
s128 func_0044BD80(); /* extern */
s128 func_0044C3C8();              /* extern */
M2C_UNK func_0044D264();   /* extern */
void func_0010611C(); /* static */
s128 func_001063EC();                  /* static */
s128 *func_0010647C();              /* static */
f32 func_00106E84();            /* static */
void func_00107948(); /* static */
extern s128 D_0062EBB0;
extern s128 D_0062EBC0;
extern s128 D_0062EBD0;
extern s128 D_0062EBE0;
extern s128 D_0062EBF0;
extern s128 D_0062EC00;
extern s128 D_0062EC10;
extern s32 D_0062F020;
extern s32 D_0062F024;
extern u8 D_0062F028;
extern M2C_UNK D_0062F900;
extern M2C_UNK D_0062FA80;
extern M2C_UNK D_0062FB10;
extern M2C_UNK D_0062FBA0;
extern M2C_UNK D_0062FBE0;
extern M2C_UNK D_006301E0;
extern s8 D_00630234;
extern s32 D_00630238;
extern f32 D_00630240;
extern f32 D_00630244;
extern f32 D_00635488;
extern M2C_UNK D_00649910;
extern M2C_UNK D_006A2E50;
extern void *D_006A2ED0;
extern s64 D_006A2F28;
extern s32 D_006A3318;
extern s32 D_006A331C;
extern M2C_UNK D_006A3400;
extern M2C_UNK D_006A3450;
extern M2C_UNK32 D_006B8110;
extern s128 D_006B8120;
extern M2C_UNK D_006B8130;
extern f32 D_006B8178;
extern M2C_UNK D_006B8278;
extern M2C_UNK D_006B8280;
extern M2C_UNK D_006B8288;
extern M2C_UNK D_006B8290;
extern M2C_UNK D_006B82C0;
extern M2C_UNK D_006B82E0;
extern M2C_UNK D_006B82F0;
extern M2C_UNK D_006B82F8;
extern M2C_UNK D_006B8308;
extern M2C_UNK D_006B8320;
extern M2C_UNK D_006B8338;
extern M2C_UNK D_006B8350;
extern M2C_UNK D_006B8368;
extern M2C_UNK D_006B8380;
extern M2C_UNK D_006B8390;
extern M2C_UNK D_006B83A8;
extern M2C_UNK D_006B83C0;
extern M2C_UNK D_006B83C8;
extern M2C_UNK D_006B83E0;
extern M2C_UNK D_006B83E8;
extern M2C_UNK D_006B83F8;
extern M2C_UNK D_006B8400;
extern M2C_UNK D_006B8408;
extern M2C_UNK D_006B8418;
extern M2C_UNK D_006B8420;
extern M2C_UNK D_006B8428;
extern M2C_UNK D_006B8430;
extern M2C_UNK D_006B8438;
extern M2C_UNK D_006B8448;
extern M2C_UNK D_006B8450;
extern M2C_UNK D_006B8458;
extern M2C_UNK D_006B8460;
extern M2C_UNK D_006B8478;
extern M2C_UNK D_006B8490;
extern M2C_UNK D_006B84A8;
extern M2C_UNK D_006B84C0;
extern M2C_UNK D_006B84D8;
extern M2C_UNK D_006B84F0;
extern M2C_UNK D_006B8508;
extern M2C_UNK D_006B8520;
extern M2C_UNK D_006B8528;
extern M2C_UNK D_006B8530;
extern M2C_UNK D_006B8538;
extern M2C_UNK D_006B8540;
extern M2C_UNK D_006B8548;
extern M2C_UNK D_006B8550;
extern M2C_UNK D_006B8568;
extern M2C_UNK D_006B8580;
extern M2C_UNK D_006B8590;
extern M2C_UNK D_006B8598;
extern M2C_UNK D_006B85A8;
extern M2C_UNK D_006B85C0;
extern M2C_UNK D_006B85D8;
extern M2C_UNK D_006B85F0;
extern M2C_UNK D_006B8608;
extern M2C_UNK D_006B8610;
extern M2C_UNK D_006B8618;
extern M2C_UNK D_006B8630;
extern M2C_UNK D_006B8648;
extern M2C_UNK D_006B8660;
extern M2C_UNK D_006B8678;
extern M2C_UNK D_006B8690;
extern M2C_UNK D_006B86A8;
extern M2C_UNK D_006B86C0;
extern M2C_UNK D_006B86D8;
extern M2C_UNK D_006B86F0;
extern M2C_UNK D_006B8708;
extern M2C_UNK D_006B8720;
extern M2C_UNK D_006B8738;
extern M2C_UNK D_006B8750;
extern M2C_UNK D_006B8768;
extern M2C_UNK D_006B8780;
extern M2C_UNK D_006B8798;
extern M2C_UNK D_006B87B0;
extern M2C_UNK D_006B87C8;
extern M2C_UNK D_006B87E0;
extern M2C_UNK D_006B87F8;
extern M2C_UNK D_006B8810;
extern M2C_UNK D_006B8828;
extern M2C_UNK D_006B8840;
extern M2C_UNK D_006B8858;
extern M2C_UNK D_006B8870;
extern M2C_UNK D_006B8888;
extern M2C_UNK D_006B88A0;
extern M2C_UNK D_006B88B8;
extern M2C_UNK D_006B88D0;
extern M2C_UNK D_006B88E8;
extern M2C_UNK D_006B8900;
extern M2C_UNK D_006B8918;
extern M2C_UNK D_006B8930;
extern M2C_UNK D_006B8948;
extern M2C_UNK D_006B8960;
extern M2C_UNK D_006B8978;
extern M2C_UNK D_006B8990;
extern M2C_UNK D_006B89A0;
extern M2C_UNK D_006B89B0;
extern M2C_UNK D_006B89C8;
extern M2C_UNK D_006B89E0;
extern M2C_UNK D_006B89F8;
extern M2C_UNK D_006B8A10;
extern M2C_UNK D_006B8A28;
extern M2C_UNK D_006B8A40;
extern M2C_UNK D_006B8A58;
extern M2C_UNK D_006B8A70;
extern M2C_UNK D_006B8A88;
extern M2C_UNK D_006B8AA0;
extern M2C_UNK D_006B8AB8;
extern M2C_UNK D_006B8AD0;
extern M2C_UNK D_006B8AE8;
extern M2C_UNK D_006B8B00;
extern M2C_UNK D_006B8B18;
extern M2C_UNK D_006B8B28;
extern M2C_UNK D_006B8B40;
extern M2C_UNK D_006B8B58;
extern f32 D_006B9758;
extern f32 D_006B975C;
extern f32 D_006B9760;
extern f32 D_006B9764;
extern s128 D_006B9850;
extern f32 D_006B9860;
extern f32 D_006B98E8;
extern f32 D_006B98EC;
extern s128 D_006B98F0;
extern s128 D_006B9900;
extern f32 D_006B9918;
extern f32 D_006B991C;
extern f32 D_006B9920;
extern f32 D_006B9924;
extern f32 D_006B9928;
extern f32 D_006B992C;
extern f32 D_006B9930;
extern M2C_UNK D_006B9938;
extern M2C_UNK D_006B9940;
extern M2C_UNK D_006B9950;
extern M2C_UNK D_006B9970;
extern M2C_UNK D_006B9988;
extern M2C_UNK D_006B9990;
extern f32 D_006B999C;
extern f32 D_006B99A0;
extern f32 D_006B99A4;
extern s128 D_006B99B0;
extern f32 D_006B99C0;
extern f32 D_006B99C4;
extern f32 D_006B99C8;
extern s128 D_006B99D0;
extern M2C_UNK D_006B99E8;
extern f32 D_0070C5B8;
extern s32 D_0072D844;
extern s32 D_0072D848;
extern M2C_UNK D_0072D858;
extern s8 D_0072DBDC;
extern s8 D_0072DBE8;
extern s128 D_0072DBF0;
extern s128 D_1FA0000;
extern M2C_UNK D_60000;
/*
Decompilation failure in function func_0010321C:
Found jr instruction at _chunk.s line 770, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void *func_00105A38(void *arg0, s32 arg1, s32 arg2) {
    void *temp_a2;

    temp_a2 = (arg2 << 5) + arg1;
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(temp_a2, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_a2, s128 *, 0x10);
    return arg0;
}
