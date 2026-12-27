#include "common.h"

/* The two lookups use the same pair of strings from a three-entry table. */
typedef struct { const char *first, *second; } Pair;
typedef struct { Pair pairs[3]; } Names;
typedef struct {
    s32 a, b, c, d, e, f, g;
} Group;
typedef struct {
    u8 pad[0x20];
    u8 first[0x4E0 - 0x20];
    u8 second[0x540 - 0x4E0];
    s32 field540, field544;
    Group *primary;
    s32 field54C, field550, field554;
    Group *secondary;
    s32 field55C, field560;
    s16 field564;
    s32 index;
#ifdef VERSION_SCPS_15096
    u8 gap[0x61C - 0x56C];
#else
    u8 gap[0x620 - 0x56C];
#endif
    s32 field620;
} State;

extern Names D_006FCCF0;
extern char D_006FCD08[], D_006FCD18[];
/* matching device: preserve the conditional manager reload. */
extern void *boss_cutinLoader __attribute__((weak));
extern void *_Znwj(u32);
extern s32 LayoutFinder_find(void *, const char *, const char *, const char *);
extern void Layout_setFile(Group *, s32);
extern void Layout_createSprites(Group *, s32);
extern void Layout_clearFlags(Group *, s32);
extern void mgsSaveScreen_findBorderTracks(Group *, void *);
extern void mgsSaveScreen_findAnswerTracks(Group *, void *);

/* The six clears precede the caller's null test in both allocation paths. */
static inline Group *makeGroup(void)
{
    Group *g = _Znwj(sizeof(Group));
    g->a = 0;
    g->c = 0;
    g->b = 0;
    g->d = 0;
    g->e = 0;
    g->f = 0;
    return g;
}

static inline void *manager(void)
{
    if (!boss_cutinLoader)
        boss_cutinLoader = _Znwj(1);
    return boss_cutinLoader;
}

/* Sets the start values and loads the bars and the yes/no answers from the archive of title, game or ending; returns
 * -1 if one is missing. */
s32 mgsSaveScreen_initialize(State *s, s32 index)
{
    Names names = D_006FCCF0;
    Group *g;
    s32 data;

    s->field560 = 0;
    /* matching device: copy the name pairs before setting the sentinel. */
    asm("" : "+r"(s) : "m"(names));
    s->field564 = -1;
    s->index = index;
    s->primary = NULL;
    s->field54C = 0;
    s->field550 = 0;
    s->field554 = 0;
    s->secondary = NULL;
    s->field620 = 0;
    s->field540 = 0;

    s->primary = g = makeGroup();
    if (!g)
        return -1;
    data = LayoutFinder_find(manager(), D_006FCD08, names.pairs[index].first, names.pairs[index].second);
    if (!data)
        return -1;
    Layout_setFile(g, data);
    Layout_createSprites(g, 27);
    Layout_clearFlags(g, 4);
    mgsSaveScreen_findBorderTracks(g, s->first);

    s->secondary = g = makeGroup();
    if (!g)
        return -1;
    data = LayoutFinder_find(manager(), D_006FCD18, names.pairs[index].first, names.pairs[index].second);
    if (!data)
        return -1;
    Layout_setFile(g, data);
    Layout_createSprites(g, 27);
    Layout_clearFlags(g, 4);
    mgsSaveScreen_findAnswerTracks(g, s->second);
    return 0;
}
