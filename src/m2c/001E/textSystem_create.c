#include "common.h"
#include "m2c_macros.h"

M2C_UNK FontCache_construct();
M2C_UNK FrontFntPkt_onInit();
M2C_UNK TextSystem_onInit();
M2C_UNK TextSystem_construct();
M2C_UNK fontFiles_create();
M2C_UNK FontTest_construct();
M2C_UNK spriteLayers_create();
M2C_UNK *operator_new();
void fontFiles_loadAll();
void fonts_create();
extern M2C_UNK *D_0063F920;
extern u8 D_0063F924;
extern M2C_UNK *D_0063F928;
extern M2C_UNK *D_0063F92C;
extern M2C_UNK *D_0063F930;

/* Sets up everything for writing on the screen and loads the fonts of the language, once at the start of the program. */
void textSystem_create(void) {
    M2C_UNK *temp_v0;
    M2C_UNK *temp_v0_2;
    M2C_UNK *temp_v0_3;
    M2C_UNK *temp_v0_4;

#ifndef VERSION_SCPS_15096
    D_0063F924 = 1;
#endif
    temp_v0 = operator_new(4);
    TextSystem_construct(temp_v0);
    D_0063F920 = temp_v0;
    TextSystem_onInit(temp_v0);
    temp_v0_2 = operator_new(8);
    D_0063F92C = temp_v0_2;
    FrontFntPkt_onInit(temp_v0_2);
    temp_v0_3 = operator_new(4);
    FontCache_construct(temp_v0_3);
    D_0063F930 = temp_v0_3;
    FontCache_onInit(temp_v0_3);
    fonts_create();
    temp_v0_4 = operator_new(0xC);
    D_0063F928 = temp_v0_4;
    FontTest_construct(temp_v0_4);
    fontFiles_create();
    fontFiles_loadAll();
    spriteLayers_create(0xC, 0x40, 0);
}
