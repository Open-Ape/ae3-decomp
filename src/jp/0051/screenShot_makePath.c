/* Builds the file name of a screen capture: the given name, or the start-up argument with the date and time. */
#ifdef VERSION_SCPS_15096
#include "common.h"

typedef struct {
    u8 stat, second, minute, hour, pad, day, month, year;
} sceCdCLOCK;

extern const char *D_0063526C;

s32 sceCdReadClock(sceCdCLOCK *clock);
s32 sprintf(char *out, const char *format, ...);

static inline const char *startArgument(void) {
    return D_0063526C;
}

static inline const char *ending(u8 highResolution) {
    return highResolution ? "hrs" : "lrs";
}

void screenShot_makePath(char *out, const char *name, u8 highResolution) {
    if (name) {
        sprintf(out, "%s.%s", name, ending(highResolution));
    } else {
        sceCdCLOCK clock;

        sceCdReadClock(&clock);
        sprintf(out, "capture/%s_%02x%02x%02x%02x%02x.%s", startArgument(), clock.month, clock.day, clock.hour, clock.minute,
                clock.second, ending(highResolution));
    }
}
#endif
