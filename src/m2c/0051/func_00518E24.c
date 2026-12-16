#include "common.h"
#include "m2c_macros.h"

s64 __fixunssfdi(f32);                              /* extern */
M2C_UNK free(s32);                                  /* extern */
s32 func_00101674();                /* extern */
s32 func_001DA880();     /* extern */
s32 func_001DAF20();      /* extern */
s32 func_001DB164();               /* extern */
s32 func_001DB428();          /* extern */
s32 func_001DB6A4();                /* extern */
M2C_UNK func_001DB798();                   /* extern */
M2C_UNK func_001DDB60();                      /* extern */
M2C_UNK func_00240E50();                      /* extern */
M2C_UNK func_0026BB98();                      /* extern */
float func_0026FA78();                   /* extern */
M2C_UNK func_0026FAA0();                   /* extern */
M2C_UNK func_0026FAE8();      /* extern */
M2C_UNK func_0026FB24();                   /* extern */
M2C_UNK func_00283F44();                            /* extern */
s32 func_00283F54();                             /* extern */
s32 func_00283FC8();                             /* extern */
M2C_UNK func_002840B0();                     /* extern */
M2C_UNK func_002840E8();                     /* extern */
M2C_UNK func_00284118();                     /* extern */
M2C_UNK func_0035AB88();              /* extern */
M2C_UNK func_0036D498();                         /* extern */
M2C_UNK func_0036D610();         /* extern */
M2C_UNK func_0036DA14();                         /* extern */
M2C_UNK func_0036DBF4();                         /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
M2C_UNK func_0036F150(); /* extern */
M2C_UNK func_0036F178();                            /* extern */
void *func_0036F1EC();                        /* extern */
M2C_UNK func_00371290();                      /* extern */
M2C_UNK func_0037132C();                            /* extern */
M2C_UNK func_00371388();                         /* extern */
s8 func_003713F8();                      /* extern */
M2C_UNK func_00371424();            /* extern */
M2C_UNK func_003714A0();         /* extern */
M2C_UNK func_003714F4();         /* extern */
s32 func_003910F4();                          /* extern */
M2C_UNK func_003AFC08();                      /* extern */
void *func_003AFDD8(); /* extern */
s64 func_003AFE58();           /* extern */
s64 func_003B0A48();          /* extern */
s64 func_003B0B78();            /* extern */
s64 func_003B11D0();         /* extern */
f32 *func_003B1248();              /* extern */
M2C_UNK func_003B76D0();                    /* extern */
u32 func_003B7740();                        /* extern */
M2C_UNK func_003B7798();                    /* extern */
s32 func_003B7820();                             /* extern */
M2C_UNK func_003B7840();                    /* extern */
s32 func_003B7A00();                     /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
s128 *func_0041B800();                       /* extern */
s32 func_0041B8B0();                             /* extern */
M2C_UNK func_0042BDA0(); /* extern */
s32 *func_0044E280();                            /* extern */
s32 func_0044E420();                             /* extern */
M2C_UNK func_0049A688();                        /* extern */
void *func_005140F4();                /* extern */
M2C_UNK func_00516010();                    /* extern */
M2C_UNK func_0051750C();                            /* extern */
M2C_UNK func_00517548();                    /* extern */
s32 func_0051769C();                        /* extern */
M2C_UNK func_00518848();                   /* extern */
s32 *malloc(s32, s32 *);                            /* extern */
M2C_UNK memcpy(s32, void *, M2C_UNK);               /* extern */
M2C_UNK memmove(s32 *, s32, s32);                   /* extern */
M2C_UNK memset(s32, M2C_UNK, M2C_UNK);              /* extern */
s32 scePad2CreateSocket(void *, s32, s32, s32, s32); /* extern */
M2C_UNK scePad2DeleteSocket(s32);                   /* extern */
s8 scePad2GetButtonInfo(s32, void *, s32);          /* extern */
s32 scePad2GetState(s32);                           /* extern */
s32 scePad2Read(s32, void *);                       /* extern */
M2C_UNK sceVibSetActParam(s32, M2C_UNK, s8 *, M2C_UNK); /* extern */
s32 *func_00514630(); /* static */
void func_00515094(); /* static */
void func_005152A4(); /* static */
void func_005154B4(); /* static */
void func_00515698(); /* static */
s32 *func_00515894(); /* static */
s32 *func_005158F8(); /* static */
void *func_0051595C(); /* static */
void *func_005159A8(); /* static */
void func_00515A48(); /* static */
void func_00515A90(); /* static */
void func_00515AD8(); /* static */
void func_00515B24(); /* static */
s128 *func_00515F0C(); /* static */
M2C_UNK func_00516044();           /* static */
s32 func_00516178();    /* static */
M2C_UNK *func_0051627C();  /* static */
void func_005162D8();          /* static */
void func_00516338(); /* static */
M2C_UNK *func_005164DC(); /* static */
void func_00516528(); /* static */
void func_00516560(); /* static */
s32 func_00516D54();                      /* static */
void func_00517394(); /* static */
void *func_005173DC(); /* static */
void *func_00517430(); /* static */
M2C_UNK func_005175BC();           /* static */
void func_005179B0();         /* static */
void func_00518008();           /* static */
void func_00518E94(); /* static */
void func_00519118(); /* static */
void func_005192EC(); /* static */
extern void *D_00649434;
extern u32 D_00649DC4;
extern s32 D_00691FD8;
extern s32 D_00691FDC;
extern f32 D_006ECF00;
extern f32 D_006ECF04;
extern f32 D_006ECF08;
extern f32 D_006ECF0C;
extern f32 D_006ECF10;
extern f32 D_006ECF14;
extern f32 D_006ECF18;
extern f32 D_006ECF1C;
extern f32 D_006ECF20;
extern f32 D_006ECF28;
extern f32 D_006ECF2C;
extern f32 D_006ED0AC;
extern f32 D_006ED0B0;
extern f32 D_006ED0C4;
extern M2C_UNK D_006ED0C8;
extern s128 D_006ED2B8;
extern s128 D_006ED2C8;
extern s128 D_006ED2D8;
extern s128 D_006ED2E8;
extern s128 D_006ED300;
extern s128 D_006ED318;
extern s128 D_006ED338;
extern s128 D_006ED348;
extern s128 D_006ED358;
extern s128 D_006ED370;
extern s128 D_006ED388;
extern s128 D_006ED3A0;
extern s128 D_006ED3B0;
extern s128 D_006ED3F0;
extern s128 D_006ED400;
extern f32 D_006ED580;
extern M2C_UNK D_006ED590;
extern M2C_UNK D_006ED5B0;
extern M2C_UNK D_006ED5D0;
extern M2C_UNK D_006ED5E8;
extern s128 D_006ED720;
extern s8 D_0072C7A0;
extern s8 D_00771798;
/*
Decompilation failure in function func_00514CB8:
Cannot find branch target .L00514CA4
*/
/*
Decompilation failure in function func_00516044:
Cannot find branch target .L00516030
*/
/*
Decompilation failure in function func_005174D8:
Cannot find branch target .L005174C4
*/
/*
Decompilation failure in function func_005175BC:
Cannot find branch target .L005175A8
*/
/*
Decompilation failure in function func_00517E14:
Cannot find branch target func_00517E14
*/
/*
Decompilation failure in function func_00517E34:
Cannot find branch target func_00517E34
*/
/*
Decompilation failure in function func_00517E54:
Cannot find branch target func_00517E54
*/
/*
Decompilation failure in function func_00517E74:
Cannot find branch target func_00517E74
*/

void func_00518E24(void *arg0, s32 arg1, s32 arg2) {
    void (***temp_a0)(void *, s32);

    temp_a0 = M2C_FIELD(arg0, void (****)(void *, s32), 4);
    (**temp_a0)(temp_a0, arg2);
    return;
}
