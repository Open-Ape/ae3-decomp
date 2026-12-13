#include "common.h"

int IsT10K(void);
void getConfig(u32 *value) __asm__("func_00435B90");
void getExtendedConfig(u8 *value, int bytes, int offset) __asm__("func_00435DF0");
extern u8 devDateNotation __asm__("D_0069A4CB");
extern u8 devSummerTime __asm__("D_0069A4CE");
extern u8 devTimeNotation __asm__("D_0069A4CF");
extern u8 devDigitalAudio __asm__("D_0069A4CD");

typedef struct {
    unsigned reserved : 13;
    unsigned version : 3;
    unsigned other : 16;
} OsdConfig;

typedef struct {
    unsigned char reserved : 4;
    unsigned char summerTime : 1;
    unsigned char timeNotation : 1;
    unsigned char dateNotation : 2;
} ExtendedConfig;

int sceScfGetDateNotation(void)
{
    ExtendedConfig extended;
    OsdConfig config;
    int result;
    if (IsT10K()) {
        result = devDateNotation;
    } else {
        register u32 bits __asm__("$3");
        getConfig((u32 *)&config);
        if (!config.version)
            return 0;
        getExtendedConfig((u8 *)&extended, 1, 1);
        bits = *(u8 *)&extended;
        __asm__("" : "+r"(bits));
        result = bits >> 6;
    }
    return result;
}

int sceScfGetSummerTime(void)
{
    ExtendedConfig extended;
    OsdConfig config;
    int result;
    if (IsT10K()) {
        result = devSummerTime;
    } else {
        register u32 bits __asm__("$3");
        getConfig((u32 *)&config);
        if (!config.version)
            return 0;
        getExtendedConfig((u8 *)&extended, 1, 1);
        bits = *(u8 *)&extended;
        __asm__("" : "+r"(bits));
        result = (bits >> 4) & 1;
    }
    return result;
}

int sceScfGetTimeNotation(void)
{
    ExtendedConfig extended;
    OsdConfig config;
    int result;
    if (IsT10K()) {
        result = devTimeNotation;
    } else {
        register u32 bits __asm__("$3");
        getConfig((u32 *)&config);
        if (!config.version)
            return 0;
        getExtendedConfig((u8 *)&extended, 1, 1);
        bits = *(u8 *)&extended;
        __asm__("" : "+r"(bits));
        result = (bits >> 5) & 1;
    }
    return result;
}

int func_003C4BE8(void)
{
    u32 config;
    if (IsT10K())
        return devDigitalAudio;
    getConfig(&config);
    return config & 1;
}
