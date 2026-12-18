#include "common.h"
#include "m2c_macros.h"

void *func_00101584();                       /* extern */
M2C_UNK func_00221668();                            /* extern */
M2C_UNK func_00234FEC();     /* extern */
s32 func_00271764();                                /* extern */
M2C_UNK func_0035AB88();           /* extern */
s8 func_003713F8();                      /* extern */
M2C_UNK func_00371E38();                         /* extern */
M2C_UNK func_003753C0();                         /* extern */
M2C_UNK func_003753C8();                         /* extern */
M2C_UNK func_003755E0();                         /* extern */
M2C_UNK func_00376E70();                /* extern */
M2C_UNK func_00378304();                     /* extern */
M2C_UNK func_0037A794();                         /* extern */
s32 func_0037A7AC();                                /* extern */
M2C_UNK func_0037D6B8();                            /* extern */
M2C_UNK func_0037D820();                 /* extern */
M2C_UNK func_0037DFD8();                 /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
void **func_0041B800();                      /* extern */
M2C_UNK func_0042B21C();           /* extern */
void *func_0044E280();                       /* extern */
M2C_UNK *func_0044E420();                    /* extern */
M2C_UNK func_0049C150();                      /* extern */
M2C_UNK func_005252B0();           /* extern */
M2C_UNK func_00525304();           /* extern */
M2C_UNK func_00525358();           /* extern */
M2C_UNK func_005CADF0();       /* extern */
M2C_UNK func_005CAF4C();             /* extern */
M2C_UNK func_005CAF8C();                /* extern */
M2C_UNK func_005CEC4C();                /* extern */
M2C_UNK func_005D0174();                /* extern */
M2C_UNK func_005D0664();                /* extern */
M2C_UNK func_005D1090();    /* extern */
M2C_UNK func_005D2844();                /* extern */
M2C_UNK func_005D3228();                    /* extern */
M2C_UNK func_005D3770();                /* extern */
M2C_UNK func_005D3D0C();                /* extern */
M2C_UNK func_005D47D0();                /* extern */
M2C_UNK func_005D7A30();           /* extern */
M2C_UNK func_005D8848();             /* extern */
M2C_UNK func_005D88B8();                /* extern */
M2C_UNK func_005D8B84();           /* extern */
M2C_UNK func_005D95CC();                      /* extern */
M2C_UNK func_005D9660();                         /* extern */
M2C_UNK func_005D9780();           /* extern */
M2C_UNK func_005D99A4();                      /* extern */
M2C_UNK func_005D9BD4();                /* extern */
M2C_UNK func_005DAA88();                /* extern */
M2C_UNK func_005DC7BC();             /* extern */
M2C_UNK func_005DCE18();                /* extern */
M2C_UNK func_005DD1E4();                /* extern */
M2C_UNK func_005DEBC4();                /* extern */
M2C_UNK func_005DFD70();                /* extern */
M2C_UNK func_005E28BC();                /* extern */
M2C_UNK func_005E372C();                /* extern */
M2C_UNK func_005E4674();           /* extern */
M2C_UNK func_005E4FB4();             /* extern */
M2C_UNK func_005E5040();          /* extern */
M2C_UNK func_005E5050();                   /* extern */
M2C_UNK func_005E511C();                      /* extern */
M2C_UNK func_005E529C();                 /* extern */
M2C_UNK func_005E52AC();                      /* extern */
M2C_UNK func_005E52DC();                     /* extern */
M2C_UNK func_005E5474();                /* extern */
M2C_UNK func_005E595C();                /* extern */
M2C_UNK func_005E6B48();                /* extern */
M2C_UNK func_005E8068();             /* extern */
M2C_UNK func_005E8078();                      /* extern */
M2C_UNK func_005E80BC();           /* extern */
M2C_UNK func_005E80CC();            /* extern */
M2C_UNK func_005E81A8();             /* extern */
M2C_UNK func_005E81B8();                      /* extern */
M2C_UNK func_005E8208();           /* extern */
M2C_UNK func_005E8218();            /* extern */
M2C_UNK func_005E8308();             /* extern */
M2C_UNK func_005E8318();                      /* extern */
M2C_UNK func_005E8368();           /* extern */
M2C_UNK func_005E8378();            /* extern */
M2C_UNK func_005E9B78();                /* extern */
M2C_UNK func_005ED9DC();                /* extern */
M2C_UNK func_005F1A40();                /* extern */
M2C_UNK func_005F7808();                /* extern */
M2C_UNK func_006092F8();                /* extern */
M2C_UNK func_0060E6F0();                /* extern */
M2C_UNK func_0060F51C();                /* extern */
M2C_UNK func_00610110();                /* extern */
extern s32 D_006496FC;
extern M2C_UNK D_00649910;
extern s32 D_00699820;
extern void **D_006999F8;
extern M2C_UNK D_006B4F20;
extern M2C_UNK D_006B5648;
extern M2C_UNK D_006B5880;
extern M2C_UNK D_006B5DE0;
extern M2C_UNK D_006B6A38;
extern M2C_UNK D_007194A0;
extern M2C_UNK D_007194A8;
extern M2C_UNK D_00745098;
extern M2C_UNK D_007450B0;
extern void *D_00745158;

void func_003787E8(void **arg0, s32 key, s32 id, s128 pos) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(*arg0, void **, 0x14);
    if (M2C_FIELD(temp_t6, u8 *, 0xA) == 0) {
        M2C_FIELD(M2C_FIELD(temp_t6, void **, 0), void (**)(void *, s32, s32, s128), 0x24)(temp_t6, key, id, pos);
    }
}
