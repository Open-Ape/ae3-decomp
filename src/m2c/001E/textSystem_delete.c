#include "common.h"
#include "m2c_macros.h"

M2C_UNK FontCache_destruct();
M2C_UNK FontCache_onExit();
M2C_UNK FrontFntPkt_onExit();
M2C_UNK TextSystem_onExit();
M2C_UNK TextSystem_destruct();
M2C_UNK letterEffects_delete();
M2C_UNK FontTest_destruct();
M2C_UNK spriteLayers_delete();
M2C_UNK operator_delete();
void fonts_delete();
extern M2C_UNK *D_0063F920;
extern M2C_UNK *D_0063F928;
extern M2C_UNK *D_0063F92C;
extern M2C_UNK *D_0063F930;

/* Has textSystem_create set up the text system? The Japanese version has no flag for it. */
#ifdef VERSION_SCPS_15096
#define TEXT_READY 1
#else
extern u8 D_0063F924;
#define TEXT_READY (D_0063F924 != 0)
#endif

/* Takes down everything for writing on the screen at the end of the program, if it was set up. */
void textSystem_delete(void) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s0_2;

    if (TEXT_READY && (D_0063F920 != NULL)) {
        spriteLayers_delete(0xC);
        FontTest_destruct(D_0063F928);
        operator_delete(D_0063F928);
        D_0063F928 = NULL;
        FontCache_onExit(D_0063F930);
        temp_s0 = D_0063F930;
        if (temp_s0 != NULL) {
            FontCache_destruct(temp_s0);
            operator_delete(temp_s0);
        }
        D_0063F930 = NULL;
        FrontFntPkt_onExit(D_0063F92C);
        operator_delete(D_0063F92C);
        D_0063F92C = NULL;
        fonts_delete();
        TextSystem_onExit(D_0063F920);
        temp_s0_2 = D_0063F920;
        if (temp_s0_2 != NULL) {
            TextSystem_destruct(temp_s0_2);
            operator_delete(temp_s0_2);
        }
        D_0063F920 = NULL;
        letterEffects_delete();
    }
}
