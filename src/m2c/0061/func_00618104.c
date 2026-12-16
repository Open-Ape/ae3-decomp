#include "common.h"
#include "m2c_macros.h"

/* Warning: missing "jr $ra" in last block of func_00625FBC (initial). */
/* Warning: missing "jr $ra" in last block of func_0062702C (initial). */
/* Warning: missing "jr $ra" in last block of func_006270C8 (initial). */
/* Warning: missing "jr $ra" in last block of func_006274EC (initial). */
/* Warning: missing "jr $ra" in last block of func_006277C8 (initial). */
M2C_UNK _ZN8Animator19reservePostureArrayEi(s32, M2C_UNK); /* extern */
M2C_UNK free(void *);                               /* extern */
s32 func_001D1050();                     /* extern */
s32 func_001D1094();                      /* extern */
M2C_UNK func_00207F90();                      /* extern */
M2C_UNK func_0020AD90(); /* extern */
M2C_UNK func_0020AE70();     /* extern */
M2C_UNK func_0020B0E4();                         /* extern */
void **func_0020B130();           /* extern */
void **func_0020B468();                          /* extern */
s32 func_0020B470();                             /* extern */
void **func_00221644();                             /* extern */
s32 func_002216C0();                             /* extern */
s32 func_0023C194();            /* extern */
s32 func_0023CDB4();                             /* extern */
s32 func_0023CE90();                             /* extern */
M2C_UNK func_0023CF80();                         /* extern */
s32 func_00246F88();                  /* extern */
M2C_UNK func_0025F5DC();                 /* extern */
M2C_UNK func_00267F8C();                 /* extern */
M2C_UNK func_0026ED90();                            /* extern */
s32 func_002716BC();                                /* extern */
s32 func_00271710();                                /* extern */
M2C_UNK func_00275460(); /* extern */
s128 *func_00275FF8();                        /* extern */
s32 func_00276148();                          /* extern */
s32 func_00276380(); /* extern */
s32 func_002764E4();                          /* extern */
M2C_UNK func_002767F4();                      /* extern */
s32 func_00276B68(); /* extern */
M2C_UNK func_002773D4();    /* extern */
M2C_UNK func_002782E0();                      /* extern */
void *func_003391EC();                              /* extern */
M2C_UNK func_0035AB88();           /* extern */
s32 func_0035E55C();                         /* extern */
M2C_UNK func_0036252C(); /* extern */
f32 func_0036DA14();                             /* extern */
f32 func_0036DBF4();                             /* extern */
s32 func_003713F8();                     /* extern */
M2C_UNK func_0037D820();                 /* extern */
M2C_UNK func_00385740();              /* extern */
s32 func_00385790();            /* extern */
M2C_UNK func_003885BC();                      /* extern */
M2C_UNK func_0038872C();              /* extern */
M2C_UNK func_003887E8(); /* extern */
M2C_UNK func_00389540();    /* extern */
M2C_UNK func_00389560(); /* extern */
M2C_UNK func_003A02D8();                 /* extern */
M2C_UNK *func_003E5C70();               /* extern */
M2C_UNK func_004159F8();                   /* extern */
M2C_UNK func_00416420();                   /* extern */
M2C_UNK func_004165C0();                   /* extern */
M2C_UNK func_00416640();           /* extern */
void **func_00417998();                    /* extern */
void *func_0041B800();                       /* extern */
s32 func_0041CC80();                   /* extern */
M2C_UNK func_00426670();                         /* extern */
s32 func_00428C48();                             /* extern */
M2C_UNK func_00441F40();                      /* extern */
M2C_UNK func_00441F70();      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32); /* extern */
M2C_UNK func_0044BE04();            /* extern */
void *func_0044E280();                           /* extern */
M2C_UNK func_004748AC();            /* extern */
M2C_UNK func_006197D8();                            /* extern */
M2C_UNK func_0061C6F8();            /* extern */
M2C_UNK func_0061F3B0();       /* extern */
void **func_006223C8();                    /* extern */
void **func_00622430();                    /* extern */
M2C_UNK func_00622A68();     /* extern */
s32 func_00622B08();                /* extern */
s8 func_00623398();                           /* extern */
s32 func_006238C8();                             /* extern */
M2C_UNK func_00623918();                         /* extern */
M2C_UNK func_00626D48();           /* extern */
M2C_UNK func_00627688();        /* extern */
M2C_UNK lua_pushnumber(s32, f32);                   /* extern */
void *malloc(s32);                                  /* extern */
s32 memchr(M2C_UNK *, s8, s32);                     /* extern */
s32 strcmp(s32, M2C_UNK *);                         /* extern */
void func_00619068();                     /* static */
void func_00619BD0(); /* static */
void func_00619C04(); /* static */
void func_00619C3C(); /* static */
void func_00619C70(); /* static */
void *func_00619CB4(); /* static */
void *func_00619CF8(); /* static */
M2C_UNK func_00621798(); /* static */
extern s32 D_00635480;
extern f32 D_00635488;
extern s32 D_006499AC;
extern M2C_UNK D_006B7198;
extern M2C_UNK D_006B71D0;
extern M2C_UNK D_006B71E8;
extern M2C_UNK D_006B7220;
extern M2C_UNK D_006B7238;
extern M2C_UNK D_0071CCC0;
extern M2C_UNK D_0071CDC0;
extern M2C_UNK D_0071CE20;
extern M2C_UNK D_0071D150;
extern M2C_UNK D_0071D168;
extern s128 D_0071D1F0;
extern M2C_UNK D_0071D220;
extern M2C_UNK D_0071D288;
extern M2C_UNK D_0071D340;
extern M2C_UNK D_0071D5C8;
extern M2C_UNK D_0071D5F0;
extern M2C_UNK D_0071D9A0;
extern M2C_UNK D_0071D9B0;
extern M2C_UNK D_0071D9B8;
extern M2C_UNK D_0071D9C8;
extern s128 D_0071D9E0;
extern s128 D_0071D9F0;
extern M2C_UNK D_0071DA00;
extern M2C_UNK D_0071DA20;
extern M2C_UNK D_0071DA40;
extern M2C_UNK D_0071DA50;
extern M2C_UNK D_0071DA60;
extern f32 D_0071DA6C;
extern s128 D_0071DAB0;
extern M2C_UNK D_0071DDB0;
extern M2C_UNK D_0071DDC0;
extern s128 D_0071DE10;
extern M2C_UNK D_0071DE30;
extern f32 D_0071DE48;
extern f32 D_0071DE4C;
extern f32 D_0071DE50;
extern f32 D_0071DE58;
extern M2C_UNK D_0071DE70;
extern s128 D_0071DE90;
extern M2C_UNK D_0071DEA0;
extern f32 D_0071DEC0;
extern f32 D_0071DEC4;
extern f32 D_0071DEC8;
extern f32 D_0071DF70;
extern f32 D_0071DF74;
extern f32 D_0071FCDC;
extern s8 D_00728C28;
extern M2C_UNK D_00728EB8;
extern u8 D_0072BFB4;
extern M2C_UNK D_00772900;
/*
Decompilation failure in function func_00619D70:
Cannot find branch target .L00619D5C
*/
/*
Decompilation failure in function func_00621798:
Found jr instruction at _chunk.s line 8279, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

s32 func_00618104(void *arg0) {
    s32 (***temp_v0)(M2C_UNK);
    s32 var_s0;
    s32 var_v0;
    void **temp_a0;
    void **temp_v0_2;
    void **temp_v0_3;

    temp_a0 = M2C_FIELD(arg0, void ***, 4);
    var_s0 = 1;
    temp_v0 = M2C_FIELD(*temp_a0, s32 (***(**)(void **, s128))(M2C_UNK), 8)(temp_a0, D_0071D9E0);
    if (temp_v0 != NULL) {
        var_s0 = (**temp_v0)(temp_v0) == 0;
    }
    var_v0 = 1;
    if (var_s0 == 0) {
        func_0020B0E4(-1);
        temp_v0_2 = func_00221644();
        temp_v0_3 = M2C_FIELD(*temp_v0_2, void **(**)(void **, s128), 8)(temp_v0_2, D_0071DAB0);
        M2C_FIELD(*temp_v0_3, void (**)(void **, M2C_UNK, M2C_UNK), 8)(temp_v0_3, 0, 0);
        var_v0 = 0;
    }
    return var_v0;
}
