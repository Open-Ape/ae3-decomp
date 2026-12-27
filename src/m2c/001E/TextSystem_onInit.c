#include "common.h"


#ifdef VERSION_SCPS_15096
extern const char D_006DBC20[];
void Octaword_fromText(s128 *, const char *);
void textFiles_add(const s128 *, s32, s32);
#endif
s32 characterSets_create(s32);
s32 letterMetrics_create(void);
s32 scrollConsoles_create(void);
s32 tasks_create(void);
s32 text_setEntranceRatio(f32);
void *operator_new(s32);
s32 BitmapTagHandler_construct(void *);
s32 StopTagHandler_construct(void *);
s32 StreamTagHandler_construct(void *);
s32 tags_addHandler(void *);

/* Sets up the parts of the text system: character sets, letter widths, text tasks and the commands inside texts;
 * called once at the start. */
void TextSystem_onInit(void)
{
    void *p;
#ifdef VERSION_SCPS_15096
    s128 name[2];
#else
    characterSets_create(1);
    letterMetrics_create();
#endif
    scrollConsoles_create();
    tasks_create();
    text_setEntranceRatio(0.75f);
#ifdef VERSION_SCPS_15096
    Octaword_fromText(name, D_006DBC20);
    textFiles_add(name, 0, 0);
#endif
    p = operator_new(0x30);
    BitmapTagHandler_construct(p);
    tags_addHandler(p);
    p = operator_new(0x30);
    StopTagHandler_construct(p);
    tags_addHandler(p);
    p = operator_new(0x60);
    StreamTagHandler_construct(p);
    tags_addHandler(p);
}
