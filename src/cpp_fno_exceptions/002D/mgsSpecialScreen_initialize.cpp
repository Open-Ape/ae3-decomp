// Sets up the collection display: loads its three models for the given screen format, looks up their parts and counts
// the collected items from the saved values. Returns 0, or -1 when a model is missing.
#include "common.h"

struct Name { u128 a, b; };

struct Model {
    s32 f0, f4, f8, fC, f10, f14, f18;
    Model()
    {
        f0 = 0;
        f8 = 0;
        f4 = 0;
        fC = 0;
        f10 = 0;
        f14 = 0;
    }
};
struct Loader { u8 pad; };
struct Format { const char *folder, *archive; };
struct Formats { Format entry[2]; };
struct Rewards { u8 pad0[0x24]; s32 flags; };

/* Layout inferred from the stores here. */
struct Display {
    u8 pad0[0x20];
    u8 frameParts[0x30];
    u8 itemParts[0x84];
    Model *frame, *title, *items;
    s16 selected;
    u8 padE2[6];
    s32 bits, found, extra;
    s32 reward[3];
    s32 state;
};

extern "C" {
/* matching device: the shared pointer had weak linkage (a static member of a template or inline class), which makes
   its load count as one that may trap. */
extern Loader *boss_cutinLoader __attribute__((weak));
extern const Formats D_006FD180;
extern const char D_006FD190[], D_006FD1A0[], D_006FD1B0[], D_006FD1C8[], D_006FD1D8[], D_006FD1E8[];
extern Rewards D_00693A28;
extern s32 D_00693CD0[3];
s32 LayoutFinder_find(Loader *, const char *, const char *, const char *);
void Layout_setFile(Model *, s32);
void Layout_createSprites(Model *, s32);
void Layout_clearFlags(Model *, s32);
void mgsSpecialScreen_findBorderTracks(Model *, void *);
void mgsSpecialScreen_findListTracks(Model *, void *);
void *getGameValues(void);
Name Octaword_fromText(const char *);
s32 Variables_getNumber(void *, const Name &);
s32 sprintf(char *, const char *, ...);
}

static inline Loader *GetLoader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new Loader;
    return boss_cutinLoader;
}

extern "C" s32 mgsSpecialScreen_initialize(Display *d, s32 format)
{
    Formats formats = D_006FD180;
    d->frame = 0;
    d->items = 0;
    d->title = 0;
    d->selected = -1;

    Model *model = new Model;
    d->frame = model;
    if (!model)
        return -1;
    s32 data = LayoutFinder_find(GetLoader(), D_006FD190, formats.entry[format].folder, formats.entry[format].archive);
    if (!data)
        return -1;
    Layout_setFile(model, data);
    Layout_createSprites(model, 0x1B);
    Layout_clearFlags(model, 4);
    mgsSpecialScreen_findBorderTracks(model, d->frameParts);

    model = new Model;
    d->title = model;
    if (!model)
        return -1;
    data = LayoutFinder_find(GetLoader(), D_006FD1A0, formats.entry[format].folder, formats.entry[format].archive);
    if (!data)
        return -1;
    Layout_setFile(model, data);
    Layout_createSprites(model, 0x21);
    Layout_clearFlags(model, 4);

    model = new Model;
    d->items = model;
    if (!model)
        return -1;
    data = LayoutFinder_find(GetLoader(), D_006FD1B0, formats.entry[format].folder, formats.entry[format].archive);
    if (!data)
        return -1;
    Layout_setFile(model, data);
    Layout_createSprites(model, 0x1B);
    Layout_clearFlags(model, 4);
    mgsSpecialScreen_findListTracks(model, d->itemParts);

    s32 rewards = 0;
    d->bits = 0;
    d->found = 0;
    d->extra = 0;
    d->state = 0;
    d->reward[0] = 0;
    d->reward[1] = 0;
    d->reward[2] = 0;
    u32 value = Variables_getNumber(getGameValues(), Octaword_fromText(D_006FD1C8));
    for (s32 i = 0; i < 32; i++) {
        u32 bit = (value >> i) & 1;
        if (bit)
            d->bits++;
    }
    if (d->bits == 20) {
        if (format == 1)
            D_00693A28.flags |= 2;
        if (D_00693A28.flags & 2) {
            d->reward[0] = D_00693CD0[1];
            rewards = 1;
        }
    }
    for (s32 i = 0; i < 600; i++) {
        /* matching device: the text buffer has the name type so that it takes over the stack slot of the first key. */
        Name text;
        sprintf((char *)&text, D_006FD1D8, i);
        if ((u8)Variables_getNumber(getGameValues(), Octaword_fromText((char *)&text)))
            d->found++;
    }
    if (d->found == 30) {
        if (format == 1)
            D_00693A28.flags |= 4;
        if (D_00693A28.flags & 4) {
            s32 *slot = &d->reward[rewards++];
            *slot = D_00693CD0[2];
        }
    }
    if (!rewards)
        d->reward[0] = D_00693CD0[0];
    d->extra = Variables_getNumber(getGameValues(), Octaword_fromText(D_006FD1E8));
    return 0;
}
