#include "common.h"

typedef struct {
    s16 timeZone;
    u8 settings[2];
    u8 language;
    u8 settingsTail[3];
} DevKitConfig;

extern DevKitConfig D_0069A4C8;

void sceScfSetT10kConfig(const DevKitConfig *config)
{
    D_0069A4C8 = *config;
}
