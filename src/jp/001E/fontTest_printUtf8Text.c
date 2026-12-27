/* Prints a UTF-8 string with the debug font, which takes EUC-JP. In the finished game nothing shows: DebugText_print is empty. */
#ifdef VERSION_SCPS_15096
#include "common.h"

typedef struct {
    u8 b;
} Dbg;

extern u16 D_JP_00716548[];
extern u8 fontTest_printedText[];
extern u8 D_006DC520[];

u32 strlen(const char *text);
void textCode_fromUtf8(const char *src, s32 size, u16 *dst, s32 capacity);
void textCode_unicodeToEucJp(const u16 *src, u8 *dst);
Dbg *debugText_get(void);
void DebugText_setColor(Dbg *, s32);
void DebugText_setDepth(Dbg *, s32);
void DebugText_print(Dbg *, const char *, ...);

void fontTest_printUtf8Text(const char *text) {
    Dbg d;

    textCode_fromUtf8(text, strlen(text), D_JP_00716548, 0x800);
    textCode_unicodeToEucJp(D_JP_00716548, fontTest_printedText);
    d = *debugText_get();
    DebugText_setDepth(&d, -14);
    DebugText_setColor(&d, 0x80000000);
    DebugText_print(&d, (const char *)D_006DC520, fontTest_printedText);
}
#endif
