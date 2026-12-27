/* matching device: compile with -Os -G0 -fno-sched-spec to preserve instruction order and register allocation. */
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

s32 *getMotionTable(void);
s32 MotionTable_getEventCount(void **, s32);
s32 MotionTable_getEvent(s32 *, s32, s32, void *, s32 *);
extern f32 game_pictureTime;
extern s128 D_00700190;

/* Called when the motion has changed: notes when the feet touch the ground in it, in seconds. */
void MGSFootSteps_readMotion(void *self)
{
    u8 result[0x10] __attribute__((aligned(16)));
    s32 *count;
    s32 id;
    s32 key;
    /* matching device: reuse the lookup temporary for the stride and loop test. */
    s32 work;
    s32 slot;
    s32 *table;
    s32 total;
    s32 index;
    void *source;

    index = 0;
    table = getMotionTable();
    source = *(void **)self;
    id = M2C_FIELD(source, s32 *, 0xFC);
    M2C_FIELD(self, s32 *, 4) = id;
    M2C_FIELD(self, f32 *, 8) = M2C_FIELD(source, f32 *, 0x100);
    M2C_FIELD(self, s32 *, 0x14) = 0;
    total = MotionTable_getEventCount((void **)table, id);
    if (total > 0) {
loop:
        key = index;
        if (M2C_FIELD(self, s32 *, 0x14) < 2) {
            work = (s32)table;
            /* matching device: keep the first output pointer in a3. */
            register void *entry asm("a3") = result;
            /* matching device: keep the adjacent word in the fifth argument register. */
            register s32 *extra asm("t0") = (s32 *)(result + 4);
            /* matching device: make both result addresses live at the lookup. */
            __asm__("" : "+r"(extra) : "r"(entry));
            index += 1;
            MotionTable_getEvent((s32 *)work, M2C_FIELD(self, s32 *, 4), key, entry, extra);
            /* matching device: end the first argument lifetime at the lookup. */
            __asm__ volatile("" ::: "a0");
            count = (s32 *)((s8 *)self + 0x14);
            /* matching device: load result fields after the lookup. */
            __asm__ volatile("" ::: "memory");
            if (sameName(M2C_FIELD(*(void **)result, s128 *, 0), D_00700190)) {
                slot = *count;
                work = 4;
                M2C_FIELD(self, s32 *, 0x14) = slot + 1;
                M2C_FIELD(self + slot * work, f32 *, 0xC) =
                    M2C_FIELD(*(void **)result, f32 *, 0x10) * game_pictureTime;
            }
            work = index;
            if (work < total) {
                goto loop;
            }
        }
    }
}
