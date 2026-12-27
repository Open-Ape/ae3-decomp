#include "common.h"

typedef struct {
    s32 a;
    s32 pad04[7];
    s32 b;
    s32 pad24[3];
} Info001019B8;

extern s64 D_00731240;
extern s32 pictureHeight;

s32 mallinfo(Info001019B8 *);
s32 MemoryManager_getSize(void);
s32 MemoryManager_getFreeBytes(void);
void debug_formatFreeMemory(char *, s64, s64);
s64 GetTimerSystemTime(void);
s32 debugConsoles_get(void);
void *DebugConsoles_getConsole(s32, s32);
void Console_moveTo(s32, s32, s32);
s32 screen_isPictureDropped(void);
s32 SoundStream_countHandles(void);
s32 Console_print(s32, const char *, char *, char *, s32, s32, s32);

/* Prints free memory, duration of the last picture in percent of a sixtieth of a second and the number of busy sound
 * streams on the status console, once per picture. */
void debug_printStatus(void) {
    Info001019B8 info;
    char buf1[0x80];
    char buf2[0x80];
    s32 mode;
    s32 pct;
    s64 a;
    s32 n;
    s32 obj;
    u64 now;

    mallinfo(&info);
    a = MemoryManager_getSize();
    debug_formatFreeMemory(buf1, a, MemoryManager_getFreeBytes());
    {
        s64 x = info.a;
        s64 y = info.b;
        debug_formatFreeMemory(buf2, x, y);
    }
    now = GetTimerSystemTime();
    n = (u64)(now - D_00731240) * 4.0649415e-05f;
    D_00731240 = now;
    pct = n < 0x67 ? 100 : n;
    obj = DebugConsoles_getConsole(debugConsoles_get(), 2);
#ifdef VERSION_SCPS_15096
    Console_moveTo(obj, 0xC, 448 - 0x1C); /* the picture height is a constant here */
#else
    Console_moveTo(obj, 0xC, pictureHeight - 0x1C);
#endif
    /* A conditional expression in all versions: with an if, the Japanese version gets other registers. */
    mode = screen_isPictureDropped() ? '*' : ':';
    Console_print(obj, "REGN:%s HEAP:%s SYNC%c%d%% STREAM:%d", buf1, buf2, mode, pct, SoundStream_countHandles());
}
