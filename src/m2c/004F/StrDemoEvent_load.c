#include "common.h"
#include "m2c_macros.h"

void *_Znwj(M2C_UNK);
void music_start();
s32 strDemo_showsBothHeroes();
s32 strDemo_getMusicMode();
void realTimeDemo_load();
void realTimeDemo_markBgmStarted();
void DemoHeroModels_construct();

/* Loads the real-time demo of the event and starts the stage music or leaves it to the demo. */
void StrDemoEvent_load(void *arg0) {
    void *temp_s2;
    s32 temp_v0_2;
    void *temp_v0;

    if ((M2C_FIELD(arg0, void **, 0x40) == NULL) && (strDemo_showsBothHeroes(arg0 + 0x20) != 0)) {
        temp_v0 = _Znwj(8);
        DemoHeroModels_construct(temp_v0);
        M2C_FIELD(arg0, void **, 0x40) = temp_v0;
    }
    temp_s2 = arg0 + 0x20;
    realTimeDemo_load(temp_s2, 0);
    temp_v0_2 = strDemo_getMusicMode(temp_s2);
    M2C_FIELD(arg0, s32 *, 0x10) = temp_v0_2;
    if (temp_v0_2 != 0) {
        if (temp_v0_2 == 1) {
            music_start();
            goto block_6;
        }
    } else {
block_6:
        realTimeDemo_markBgmStarted();
    }
    M2C_FIELD(arg0, _Bool *, 6) = 1;
}
