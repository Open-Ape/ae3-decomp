#include "common.h"

void *languageSelect_createScene(void);
void *LoadScreen_createFirst(void);
void *MemoryCardCheckScene_create(void);
extern u8 D_00635260;
extern u8 language_isEuropean;

/* Makes the scene the game begins with: at power-on the language choice or loading picture, every later time the
 * memory card check, for example after the loading picture or a demo. */
void *startScene_create(void) {
#ifndef VERSION_SCPS_15096
    if (D_00635260 != 0) {
        D_00635260 = 0;
        if (language_isEuropean != 0) {
            return languageSelect_createScene();
        }
        return LoadScreen_createFirst();
    }
#endif
    return MemoryCardCheckScene_create();
}
