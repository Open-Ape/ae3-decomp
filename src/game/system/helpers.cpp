/*
 * Small things that did not belong anywhere else.
 */
#include "game/system/helpers.h"
#include "game/system/region.h"

extern "C" {
s32 strlen(const char *text);
char *strcpy(char *to, const char *from);
int snprintf(char *out, unsigned int size, const char *format, ...);
}

extern "C" s32 secondsToFrames(f32 seconds)
{
    return (s32)(game_pictureRate * seconds);
}

/* One letter as a number. */
static inline u32 letterAt(const u8 *text, s32 i)
{
    u32 second = text[i * 3 + 1] << 16;
    u32 third = text[i * 3 + 2] << 8;
    return (text[i * 3] << 24) + (third + second);
}

LetterFlags::LetterFlags(const char *text)
{
    const u8 *bytes = (const u8 *)text;

    count = strlen(text) / 3;
    u32 *list = new u32[count];
    letters = list;
    for (s32 i = 0; i < count; i++)
        list[i] = letterAt(bytes, i);
}

LetterFlags::~LetterFlags()
{
    if (letters != 0)
        delete[] letters;
}

/* A letter that is not in the list is ignored. */
extern "C" u32 LetterFlags_parse(LetterFlags *self, const char *text)
{
    s32 length = (u32)strlen(text) / 3;
    u32 flags = 0;
    for (s32 i = 0; i < length; i++) {
        const u8 *bytes = (const u8 *)text + i * 3;
        s32 second = bytes[1] << 16;
        s32 third = bytes[2] << 8;
        s32 letter = (bytes[0] << 24) + (third + second);
        for (s32 bit = 0; bit < self->count; bit++) {
            if (self->letters[bit] == letter) {
                flags |= 1 << bit;
                break;
            }
        }
    }
    return flags;
}

DateText::DateText(int month, int day)
{
    if (month && day) {
#ifdef VERSION_SCPS_15096
        snprintf(text, sizeof(text), "%d/%d", month, day);
#else
        if (!language_isEuropean)
            snprintf(text, sizeof(text), "%d/%d", month, day);
        else
            snprintf(text, sizeof(text), "%d/%d", day, month);
#endif
    } else {
        strcpy(text, "???");
    }
}

/* Lets both counters of the processor begin at 0: the first counts cycles, the second one probably misses of the data cache. Left over
 * from measuring; nothing calls it. */
extern "C" void perfCounters_start()
{
    /* matching device: these registers have no form in C. */
    asm volatile("mtps $0, 0");
    asm volatile("sync.p");
    asm volatile("mtpc $0, 0");
    asm volatile("sync.p");
    asm volatile("mtpc $0, 1");
    asm volatile("sync.p");
    asm volatile("mtps %0, 0" : : "r"(0x8003783E));
    asm volatile("sync.p");
}
