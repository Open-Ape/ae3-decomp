/* matching device: -fno-schedule-insns, and the four devices below. A plain loop over the lines compiles to a shorter one. */
#include "game/screen/subtitle.h"

/* A time between two lines has none. The search stops at the first line that begins later. */
extern "C" s32 SubtitleTrack_findLine(const SubtitleTrack *self, f32 time)
{
    /* matching device: the table twice, in two registers. */
    register const SubtitleTable *first asm("t7") = self->table;
    register const SubtitleTable *table asm("t6") = first;
    s32 i = 0;

    if (first->lineCount > 0) {
        /* matching device: hides that i is 0, so that the offset is calculated. */
        asm("" : "+r"(i));
        register u32 offset asm("t7") = i * sizeof(SubtitleLine);
        for (;;) {
            /* The head of the table is as large as a line: before[1] is line i. */
            const SubtitleLine *before = (const SubtitleLine *)((u32)table + offset);
            /* matching device: keeps the offset until the address is there. */
            asm("" : : "r"(offset));
            if (time < before[1].begin)
                return NO_LINE;
            if (before[1].begin <= time && time <= before[1].end)
                return i;
            s32 count = table->lineCount;
            if (++i >= count)
                break;
            offset = i * sizeof(SubtitleLine);
        }
    }
    return NO_LINE;
}
