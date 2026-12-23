/* matching device: -Os with the x2.9-991111 compiler */
#include "common.h"

typedef struct {
    unsigned : 4;
    unsigned oldLanguage : 1;
    unsigned : 8;
    unsigned version : 3;
    unsigned language : 5;
    signed timeZone : 11;
} OsdConfig;

int IsT10K(void);
void GetOsdConfigParam(OsdConfig *config);
extern u8 devLanguage __asm__("D_0069A4CC");
extern s16 devTimeZone __asm__("D_0069A4C8");

int sceScfGetLanguage(void)
{
    OsdConfig config;
    GetOsdConfigParam(&config);
    if (IsT10K())
        return devLanguage;
    GetOsdConfigParam(&config);
    if (config.version == 0)
        return config.oldLanguage;
    return config.language;
}

int sceScfGetTimeZone(void)
{
    OsdConfig config;
    if (IsT10K())
        return devTimeZone;
    GetOsdConfigParam(&config);
    return config.version ? config.timeZone : 540;
}
