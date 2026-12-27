/* Create the object's part, bind it to the shared factory's entry and register it; -1 on failure. */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} Part2C5B94;

typedef struct {
    u8 pad0[0x80];
    Part2C5B94 *part;
    s32 unk84;
    s32 unk88;
    u8 pad8C[0x28];
    s32 unkB4;
} Self2C5B94;

/* matching device: a weak declaration makes the load of the factory pointer count as possibly trapping,
   which gives the retail annulled branch around its creation */
extern void *boss_cutinLoader __attribute__((weak));
extern s8 D_0072C798;
extern u8 D_00771530[];
extern u8 D_006FAB80[], D_006FAB98[], D_006FABA8[];

void *_Znwj(u32 size);
s32 LayoutFinder_find(void *factory, void *a, void *b, void *c);
void Layout_setFile(Part2C5B94 *part, s32 src);
void Layout_createSprites(Part2C5B94 *part, s32 v);
void Layout_clearFlags(Part2C5B94 *part, s32 v);
void mgsMemoryCheck_findAnswerTracks(Part2C5B94 *part, void *dst);
void MemoryCard_construct(void *obj);
void MemoryCard_forgetCard(void *obj);

s32 mgsMemoryCheck_loadLayout(Self2C5B94 *self)
{
    Part2C5B94 *part;
    s32 src;

    self->unkB4 = -1;
    self->unk88 = 0;
    self->part = NULL;
    part = _Znwj(sizeof(Part2C5B94));
    part->f0 = 0;
    part->f8 = 0;
    part->f4 = 0;
    part->fC = 0;
    part->f10 = 0;
    part->f14 = 0;
    self->part = part;
    if (part == NULL) {
        return -1;
    }
    {
        if (boss_cutinLoader == NULL) {
            boss_cutinLoader = _Znwj(1);
        }
        src = LayoutFinder_find(boss_cutinLoader, D_006FABA8, D_006FAB80, D_006FAB98);
        if (src == 0) {
            return -1;
        }
        {
            Layout_setFile(part, src);
            Layout_createSprites(part, 0x1B);
            Layout_clearFlags(part, 4);
            mgsMemoryCheck_findAnswerTracks(part, (u8 *)self + 0x20);
            if (D_0072C798 == 0) {
                MemoryCard_construct(D_00771530);
                D_0072C798 = 1;
            }
            MemoryCard_forgetCard(D_00771530);
        }
    }
    return 0;
}
