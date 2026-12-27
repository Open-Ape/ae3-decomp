/*
 * Four things that show something on the screen, in the order of the executable:
 *
 *   NamedLayout    a layout whose parts are called by their names; many menus use it
 *   TextMessage    a place for one text after another
 *   GadgetButtons  the display of the four buttons and their gadgets in a stage, with the quick change of a gadget
 *   warpGate_...   the screen of the warp gate in the travel station, where the player chooses the next stage
 */
#include "game/menus/gadget_buttons.h"
#include "demo_disc.h"
#include "name_compare.h"
#include "screen_layout.h"
#include "text_message.h"

typedef float Floats __attribute__((vector_size(16)));

/* matching device: the register of the vector unit that always has (0, 0, 0, 1). */
register Floats vf0 asm("vf0");

/* The one object that finds layouts in the files; it is made when it is needed first. */
struct LayoutLoader {
    u8 pad;
};

extern "C" {
extern LayoutLoader *boss_cutinLoader;

void *_Znwj(u32);
void _ZdlPv(void *);
s32 snprintf(char *, u32, const char *, ...) throw();
s32 sprintf(char *, const char *, ...) throw();
s32 strcmp(const char *, const char *) throw();
f32 sinf(f32) throw();
f32 cosf(f32) throw();
void Octaword_fromText(simd::Octaword *, const char *);
u128 quadword_fromText(const char *text);   /* the first 16 letters as a number */

/* layouts, see UiLayout */
void *LayoutFinder_find(LayoutLoader *, const char *name, const char *folder, const char *group);
void Layout_setFile(UiLayout *, void *data);
void Layout_clear(UiLayout *);
void Layout_createSprites(UiLayout *, s32 layer);
void Layout_setFlags(UiLayout *, s32 flags);
void Layout_setPictureFlags(UiLayout *, s32 part, s32 flags);
void Layout_clearFlags(UiLayout *, s32 flags);
void Layout_clearPictureFlags(UiLayout *, s32 part, s32 flags);
void Layout_setOpacity(UiLayout *, f32 opacity, u8 scaled);
void Layout_setPictureOpacity(UiLayout *, s32 part, u8 scaled, f32 opacity);
void Layout_setPictureColor(UiLayout *, s32 part, u8 scaled, f32 r, f32 g, f32 b);
void Layout_setTextureMode(UiLayout *, s32 blend);
void Layout_setPictureGrowPoint(UiLayout *, s32 part, f32 x, f32 y);         /* the center of the scale */
void Layout_setPicturePriority(UiLayout *, s32 part, s32 priority);
s32 Layout_findPictureOrFirst(UiLayout *, const char *name);
UiPartData *Layout_getPicture(UiLayout *, s32 part);
UiPictureKey *Layout_getTextureKey(UiLayout *, s32 part, f32 time);    /* the part of the texture at a time */
void Layout_setOffset(UiLayout *, f32 x, f32 y);
void Layout_setPictureOffset(UiLayout *, s32 part, f32 x, f32 y);
void Layout_setPictureTexturePart(UiLayout *, s32 part, f32 u0, f32 v0, f32 u1, f32 v1);
s128 Layout_getPicturePoint(UiLayout *, s32 part, s32 corner);
void Layout_setFrame(UiLayout *, f32 time);
void Layout_setPictureFrame(UiLayout *, s32 part, f32 time);             /* sets all animations of a part to a time */
void Layout_setPlaceFrame(UiLayout *, f32 time);
void Layout_setPicturePlaceFrame(UiLayout *, s32 part, f32 time);
void Layout_setOpacityFrame(UiLayout *, f32 time);
void Layout_setPictureOpacityFrame(UiLayout *, s32 part, f32 time);
void Layout_setTextureFrame(UiLayout *, f32 time);
void Layout_setPictureTextureFrame(UiLayout *, s32 part, f32 time);
void Layout_insetPictureTexture(UiLayout *, s32 part, f32 top, f32 bottom, f32 left, f32 right); /* cuts off pixels at the edges */
void Layout_setScaleFrame(UiLayout *, f32 time, f32 x, f32 y);
void Layout_setPictureScaleFrame(UiLayout *, s32 part, f32 time, f32 x, f32 y);
void Layout_setPictureScale(UiLayout *, s32 part, f32 x, f32 y);
void Layout_stretchHeight(UiLayout *, f32 progress, f32 height);       /* its parts are drawn out in height until progress is 1 */

static inline LayoutLoader *layoutLoader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = (LayoutLoader *)_Znwj(sizeof(LayoutLoader));
    return boss_cutinLoader;
}

/* ---- NamedLayout: a layout whose parts are called by name ------------------------------------------------------------- */

/* The bytes of a name that are zero become 0xFF, all others 0. */
static inline u128 zeroBytes(u128 name)
{
    u128 bytes;
    /* matching device: compare with the register $0; the builtin would load a zero first. */
    asm("pceqb %0,%1,$0" : "=r"(bytes) : "r"(name));
    return bytes;
}

/* 1 if all 16 bytes are ones. */
static inline s32 isAllOnes(u64 same)
{
    s32 all;
    /* matching device: two statements, so that other instructions can stand between them. */
    asm("nor %0,%1,$0" : "=r"(same) : "r"(same));
    asm("sltiu %0,%1,1" : "=r"(all) : "r"(same));
    return all;
}

/* Does the name begin with this text? Only the letters of the text are compared. */
static inline s32 beginsWith(u128 name, u128 text)
{
    u128 letters = zeroBytes(zeroBytes(text));
    return isAllOnes(equalWords((u128)__builtin_mips5900_pand((m2c_ee_v2di)name, (m2c_ee_v2di)letters), text));
}

/* matching device: the same comparison with each instruction as a statement, which gives another order of instructions. */
static inline u64 equalLetters(u128 name, u128 text)
{
    u128 letters = zeroBytes(zeroBytes(text));
    u64 same;
    asm("pand %0,%1,%2" : "=r"(name) : "r"(name), "r"(letters));
    asm("pceqw %0,%1,%2" : "=r"(name) : "r"(name), "r"(text));
    asm("ppach %0,$0,%1" : "=r"(same) : "r"(name));
    return same;
}

/* The first 16 letters of the name of a part. */
static inline u128 partName(NamedLayout *self, s32 part)
{
    simd::Octaword name;
    Octaword_fromText(&name, Layout_getPicture(self, part)->name);
    return name.lo;
}

/* matching device: the number of the part is still needed after the test, so the loop increases it behind the branch. */
#define KEEP_NUMBER(begins, i) asm("" : "+r"(begins) : "r"(i))

/* Finds the layout in the files of a folder and makes its sprites in a layer. Its time stands still at 0; nothing is
 * drawn before draw. */
void NamedLayout_load(NamedLayout *self, const char *folder, const char *name, s32 layer)
{
    if (!self->isLoaded) {
        self->isPlaying = 0;
        self->time = 0;
        self->hiddenParts = 0;
        self->speed = 1.0f;
        self->loops = true;
        self->stillTracks = 0;
        Layout_setFile(self, LayoutFinder_find(layoutLoader(), name, folder, "ui"));
        Layout_createSprites(self, layer);
        Layout_clearFlags(self, SPRITE_SHOWN);
        self->isLoaded = true;
        f32 length = self->data->length;
        self->end = length;
        self->loopEnd = length;
    }
}

/* Frees the sprites and the data. Afterwards the layout can be loaded again. */
void NamedLayout_free(NamedLayout *self)
{
    if (self->isLoaded) {
        Layout_clear(self);
        self->isLoaded = false;
    }
}

/* The next two and holdPart and releasePart act on the first part of the layout if there is no part with this name: that is
 * what Layout_findPictureOrFirst then returns. */
void NamedLayout_hidePart(NamedLayout *self, const char *part)
{
    if (self->isLoaded) {
        s32 i = Layout_findPictureOrFirst(self, part);
        if (i >= 0)
            self->hiddenParts |= 1ull << i;
    }
}

/* Shows a part again that hidePart has hidden. */
void NamedLayout_showPart(NamedLayout *self, const char *part)
{
    if (self->isLoaded) {
        s32 i = Layout_findPictureOrFirst(self, part);
        if (i >= 0)
            self->hiddenParts &= ~(1ull << i);
    }
}

/* Hides all parts whose names begin with this text. */
void NamedLayout_hidePartsLike(NamedLayout *self, const char *part)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts; ++i) {
            s32 begins = beginsWith(partName(self, i), text);
            KEEP_NUMBER(begins, i);
            if (begins)
                self->hiddenParts |= 1ull << i;
        }
    }
}

/* Shows all parts whose names begin with this text. */
void NamedLayout_showPartsLike(NamedLayout *self, const char *part)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts;) {
            u128 name = partName(self, i);
            u64 bit = 1ull << i;
            /* matching device: the number is increased between the comparison and its test, the bit inverted behind it. */
            s64 different;
            asm("nor %0,%1,$0" : "=r"(different) : "r"(equalLetters(name, text)));
            asm("" : "+r"(i) : "r"(different));
            ++i;
            s32 begins;
            asm("sltiu %0,%1,1" : "=r"(begins) : "r"(different), "r"(i));
            asm("" : "+r"(bit) : "r"(begins));
            if (begins)
                self->hiddenParts &= ~bit;
        }
    }
}

/* Leaves a part out of the animations that go part by part (trackByPart). */
void NamedLayout_holdPart(NamedLayout *self, const char *part)
{
    if (self->isLoaded) {
        s32 i = Layout_findPictureOrFirst(self, part);
        if (i >= 0)
            self->stillParts |= 1ull << i;
    }
}

/* The part takes part in all animations again. */
void NamedLayout_releasePart(NamedLayout *self, const char *part)
{
    if (self->isLoaded) {
        s32 i = Layout_findPictureOrFirst(self, part);
        if (i >= 0)
            self->stillParts &= ~(1ull << i);
    }
}

/* holdPart for all parts whose names begin with this text. */
void NamedLayout_holdPartsLike(NamedLayout *self, const char *part)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts; ++i) {
            s32 begins = beginsWith(partName(self, i), text);
            KEEP_NUMBER(begins, i);
            if (begins)
                self->stillParts |= 1ull << i;
        }
    }
}

/* releasePart for all parts whose names begin with this text. */
void NamedLayout_releasePartsLike(NamedLayout *self, const char *part)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts;) {
            u128 name = partName(self, i);
            u64 bit = 1ull << i;
            /* matching device: the number is increased between the comparison and its test, the bit inverted behind it. */
            s64 different;
            asm("nor %0,%1,$0" : "=r"(different) : "r"(equalLetters(name, text)));
            asm("" : "+r"(i) : "r"(different));
            ++i;
            s32 begins;
            asm("sltiu %0,%1,1" : "=r"(begins) : "r"(different), "r"(i));
            asm("" : "+r"(bit) : "r"(begins));
            if (begins)
                self->stillParts &= ~bit;
        }
    }
}

/* The next functions change one part, the first whose name begins with the text, or with Like in their name all of them. */
void NamedLayout_setPicture(NamedLayout *self, const char *part, f32 time)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts; ++i) {
            if (beginsWith(partName(self, i), text)) {
                Layout_setPictureTextureFrame(self, i, time);
                return;
            }
        }
    }
}

/* setPicture for all parts whose names begin with this text. */
void NamedLayout_setPicturesLike(NamedLayout *self, const char *part, f32 time)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts; ++i) {
            s32 begins = isAllOnes(equalLetters(partName(self, i), text));
            KEEP_NUMBER(begins, i);
            if (begins)
                Layout_setPictureTextureFrame(self, i, time);
        }
    }
}

/* Sets the scale animation of the first part whose name begins with this text to a time in frames. */
void NamedLayout_setScaleTime(NamedLayout *self, const char *part, f32 time)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts; ++i) {
            if (beginsWith(partName(self, i), text)) {
                Layout_setPictureScaleFrame(self, i, time, 1.0f, 1.0f);
                return;
            }
        }
    }
}

/* Sets the opacity animation of all parts whose names begin with this text to a time in frames. */
void NamedLayout_setOpacityTimesLike(NamedLayout *self, const char *part, f32 time)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts; ++i) {
            s32 begins = isAllOnes(equalLetters(partName(self, i), text));
            KEEP_NUMBER(begins, i);
            if (begins)
                Layout_setPictureOpacityFrame(self, i, time);
        }
    }
}

/* The point of the picture that stays where it is when the part is scaled; 0.5 and 0.5 is the middle. */
void NamedLayout_setScaleCenter(NamedLayout *self, const char *part, f32 x, f32 y)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts; ++i) {
            if (beginsWith(partName(self, i), text)) {
                Layout_setPictureGrowPoint(self, i, x, y);
                return;
            }
        }
    }
}

/* Scales a part around that point. */
void NamedLayout_setScale(NamedLayout *self, const char *part, f32 x, f32 y)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts; ++i) {
            if (beginsWith(partName(self, i), text)) {
                Layout_setPictureScale(self, i, x, y);
                return;
            }
        }
    }
}

/* Tints a part: red, green and blue from 0 to 1. */
void NamedLayout_setColor(NamedLayout *self, const char *part, f32 r, f32 g, f32 b)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts; ++i) {
            if (beginsWith(partName(self, i), text)) {
                Layout_setPictureColor(self, i, true, r, g, b);
                return;
            }
        }
    }
}

/* setColor for all parts whose names begin with this text. */
void NamedLayout_setColorsLike(NamedLayout *self, const char *part, f32 r, f32 g, f32 b)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts;) {
            simd::Octaword name;
            /* matching device: the second argument is made first. */
            const char *letters = Layout_getPicture(self, i)->name;
            asm("" : : "r"(letters));
            Octaword_fromText(&name, letters);
            u128 first = name.lo;
            s32 current = i++;
            s64 different;
            asm("nor %0,%1,$0" : "=r"(different) : "r"(equalLetters(first, text)) : "a0");
            /* matching device: the layout is in its register for the call before the comparison is tested. */
            register NamedLayout *layout asm("a0") = self;
            s32 begins;
            asm("sltiu %0,%1,1" : "=r"(begins) : "r"(different), "r"(layout) : "a2");
            if (begins)
                Layout_setPictureColor(layout, current, true, r, g, b);
        }
    }
}

/* Moves a part away from its place in the layout, by parts of the screen. */
void NamedLayout_movePart(NamedLayout *self, const char *part, f32 x, f32 y)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts; ++i) {
            if (beginsWith(partName(self, i), text)) {
                Layout_setPictureOffset(self, i, x, y);
                return;
            }
        }
    }
}

/* Without such a part the place is the vector (0, 0, 0, 1). */
s128 NamedLayout_getCorner(NamedLayout *self, const char *part, s32 corner)
{
    /* matching device: vf0 always has (0, 0, 0, 1); it is read twice. */
    s128 nowhere = (s128)vf0;
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        s32 i;
        for (i = 0; i < self->data->parts; ++i) {
            if (beginsWith(partName(self, i), text))
                goto found;
        }
        return (s128)vf0;
found:
        return Layout_getPicturePoint(self, i, corner);
    }
    return nowhere;
}

/* Gives a part another piece of its texture. */
void NamedLayout_setTextureRect(NamedLayout *self, const char *part, f32 u0, f32 v0, f32 u1, f32 v1)
{
    if (self->isLoaded) {
        u128 text = quadword_fromText(part);
        for (s32 i = 0; i < self->data->parts; ++i) {
            if (beginsWith(partName(self, i), text)) {
                Layout_setPictureTexturePart(self, i, u0, v0, u1, v1);
                return;
            }
        }
    }
}

/* matching device: functions, because the compiler would turn a test of a bit in place into a shift. */
static inline u64 partBit(u64 bits, s32 part)
{
    return bits & (1ull << part);
}

static inline u64 trackBits(u64 bits, LayoutTrack track)
{
    return bits & track;
}
/* Shows the parts that are not hidden and puts all of them where the animation has them at the present time, for each track
 * either the whole layout at once or part by part, without those that are held. */
void NamedLayout_draw(NamedLayout *self)
{
    s32 i;
    if (self->isLoaded && self->isShown) {
        if (self->data->parts) {
            i = 0;
            do {
                if (partBit(self->hiddenParts, i))
                    Layout_clearPictureFlags(self, i, SPRITE_ONCE);
                else
                    Layout_setPictureFlags(self, i, SPRITE_ONCE);
                i++;
            } while (i < self->data->parts);
        }
        if (!trackBits(self->stillTracks, TRACK_PLACE)) {
            if ((u8)trackBits(self->trackByPart, TRACK_PLACE)) {
                for (i = 0; i < self->data->parts; i++) {
                    if (!partBit(self->stillParts, i))
                        Layout_setPicturePlaceFrame(self, i, self->time);
                }
            } else {
                Layout_setPlaceFrame(self, self->time);
            }
        }
        if (!trackBits(self->stillTracks, TRACK_OPACITY)) {
            if (trackBits(self->trackByPart, TRACK_OPACITY)) {
                for (i = 0; i < self->data->parts; i++) {
                    if (!partBit(self->stillParts, i))
                        Layout_setPictureOpacityFrame(self, i, self->time);
                }
            } else {
                Layout_setOpacityFrame(self, self->time);
            }
        }
        if (!trackBits(self->stillTracks, TRACK_PICTURE)) {
            if (trackBits(self->trackByPart, TRACK_PICTURE)) {
                for (i = 0; i < self->data->parts; i++) {
                    if (!partBit(self->stillParts, i))
                        Layout_setPictureTextureFrame(self, i, self->time);
                }
            } else {
                Layout_setTextureFrame(self, self->time);
            }
        }
        if (!trackBits(self->stillTracks, TRACK_SCALE)) {
            if (trackBits(self->trackByPart, TRACK_SCALE)) {
                for (i = 0; i < self->data->parts; i++) {
                    if (!partBit(self->stillParts, i))
                        Layout_setPictureScaleFrame(self, i, self->time, 1.0f, 1.0f);
                }
            } else {
                Layout_setScaleFrame(self, self->time, 1.0f, 1.0f);
            }
        }
    }
}

/* Moves the time on. At the end it goes back to loopStart, or stops at the last picture. */
void NamedLayout_advance(NamedLayout *self)
{
    if (self->isLoaded && self->isPlaying == 1) {
        self->time += self->speed;
        if (self->loops) {
            if (self->time >= self->loopEnd)
                self->time = self->loopStart + self->time - self->loopEnd;
        } else {
            if (self->time >= self->end) {
                self->isPlaying = 0;
                self->time = self->end - 1.0f;
            }
        }
    }
}

/* Goes through the parts and does nothing with them; some menus call it when they have loaded a layout. Probably it wrote the
 * names of the parts for the developers. */
void NamedLayout_visitParts(NamedLayout *self)
{
    if (self->isLoaded) {
        for (s32 i = 0; i < self->data->parts; i++) {
        }
    }
}

/* 1 if the time stands still: the animation has come to its end, or was never started. */
s32 NamedLayout_hasEnded(NamedLayout *self)
{
    return self->isPlaying == 0;
}
}

/* ---- TextMessage ----------------------------------------------------------------------------------------------------- */

extern "C" {
/* texts, see TextLabel in text_panel.h */
s32 SHandle_isAlive(s32 handle);
TextLabel *SHandle_h2p(s32 handle);
void CTask_kill(TextLabel *);                        /* removes it */
s32 text_create(const char *file, const char *key, const simd::Octaword &style);
s32 text_createUtf8(const char *style, const char *text);
void TextLabel_allowMoving(TextLabel *);
void TextLabel_setScale(TextLabel *, s128 size);
void TextLabel_setStays(TextLabel *, s32 stays);
void TextLabel_setFadesIn(TextLabel *, s32 fadesIn);
void TextLabel_setInstant(TextLabel *, s32 instant);
void TextLabel_setCentred(TextLabel *, s32 centred);
f32 TextLabel_setOpacity(TextLabel *, f32 opacity);
void TextLabel_fadeTint(TextLabel *, f32 r, f32 g, f32 b, f32 a, f32 seconds, u32);  /* a tint of the letters */
void TextLabel_fadeShade(TextLabel *, f32 r, f32 g, f32 b, f32 a, f32 seconds, u32);  /* the same for their second color */
u8 TextLabel_mute(TextLabel *);
void TextLabel_setShowsNextPage(TextLabel *, s32 shown);             /* the mark for the next page */

static inline TextLabel *label(TextMessage *self)
{
    return SHandle_h2p(self->handle);
}

static inline bool hasLabel(TextMessage *self)
{
    return (u8)SHandle_isAlive(self->handle);
}

/* The first pair is packed first. */
static inline s128 packVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}


struct TextStyleName {
    char text[0x20];

    TextStyleName &operator=(const char *name)
    {
        snprintf(text, sizeof(text), name);
        return *this;
    }
};

/* A new message: its texts stay, are there at once and have the style "conte", the one of the story scenes. */
static inline void constructMessage(TextMessage &message)
{
    message.handle = 0;
    message.opacity = 1.0f;
    message.stays = true;
    message.instant = true;
    message.fadesIn = false;
    message.visible = true;
    message.showsNextPage = true;
    message.place = packVector(0.0f, 0.0f, 0.0f, 1.0f);
    message.size = packVector(1.0f, 1.0f, 1.0f, 1.0f);
    message.centred = false;
    *(TextStyleName *)message.styleName = "conte";
}

/* The constructor, which the compiler made twice. */
void TextMessage_construct_base(TextMessage *self)
{
    constructMessage(*self);
}

/* The second copy. */
void TextMessage_construct(TextMessage *self)
{
    constructMessage(*self);
}

static inline void removeLabel(TextMessage *self)
{
    if (hasLabel(self))
        CTask_kill(label(self));
}

/* The destructor, also twice: it removes the text. */
void TextMessage_destruct_base(TextMessage *self)
{
    removeLabel(self);
}

/* The second copy. */
void TextMessage_destruct(TextMessage *self)
{
    removeLabel(self);
}

/* The style of the texts to come. */
void TextMessage_setStyle(TextMessage *self, const char *name)
{
    snprintf(self->styleName, sizeof(self->styleName), "%s", name);
}

/* The value goes by reference, so that the caller does not end with a jump to the last function. */
static inline void showNextPageMark(TextLabel *text, const s32 &shown)
{
    TextLabel_setShowsNextPage(text, shown);
}

static inline void applySettings(TextMessage *self)
{
    PLACE_LABEL(label(self), self->place);
    TextLabel_setScale(label(self), self->size);
    TextLabel_setStays(label(self), self->stays);
    TextLabel_setFadesIn(label(self), self->fadesIn);
    TextLabel_setInstant(label(self), self->instant);
    TextLabel_setCentred(label(self), self->centred);
    TextLabel_setOpacity(label(self), self->opacity);
}

/* Shows the text of a file that has this key, instead of the one before. */
void TextMessage_showKey(TextMessage *self, const char *file, const char *key)
{
    simd::Octaword unused, style;
    removeLabel(self);
    Octaword_fromText(&style, self->styleName);
    f32 level = 1.0f;
    self->handle = text_create(file, key, style);
    TextLabel_allowMoving(label(self));
    applySettings(self);
    TextLabel *text = label(self);
    if (!self->visible)
        level = 0;
    /* matching device: the last number has a register of its own, although the next call has the same. */
    register f32 atOnce asm("$f16") = 0;
    TextLabel_fadeTint(text, level, level, level, level, (f32)atOnce, 2);
    TextLabel_fadeShade(text, level, level, level, level, 0.0f, 2);
    TextLabel_mute(label(self));
    TextLabel_setShowsNextPage(label(self), self->showsNextPage);
}

/* Shows any text, given as UTF-8. The style of the message does not count here: the text gets the one named "dummy". */
void TextMessage_showText(TextMessage *self, const char *letters)
{
    removeLabel(self);
    f32 level = 1.0f;
    self->handle = text_createUtf8("dummy", letters);
    applySettings(self);
    TextLabel *text = label(self);
    f32 atOnce = 0.0f;
    if (!self->visible)
        level = atOnce;
    TextLabel_fadeTint(text, level, level, level, level, atOnce, 2);
    TextLabel_fadeShade(text, level, level, level, level, 0.0f, 2);
    TextLabel_mute(label(self));
    showNextPageMark(label(self), self->showsNextPage);
}

/* Removes the text that is shown, if there is one. */
void TextMessage_remove(TextMessage *self)
{
    removeLabel(self);
}

/* Chooses between a text that goes on page by page and one that stays. In the later versions the letters of the first come one
 * by one, and those of the second at once. Also changes the text that is shown. */
void TextMessage_setPaged(TextMessage *self, s32 paged)
{
    u8 isPaged = paged;
    if (isPaged) {
        self->stays = false;
#ifndef VERSION_SCPS_15096
        self->instant = false;
#endif
        self->showsNextPage = true;
    } else {
        self->showsNextPage = false;
        self->stays = true;
#ifndef VERSION_SCPS_15096
        self->instant = true;
#endif
    }
    if (hasLabel(self)) {
        TextLabel_setStays(label(self), self->stays);
#ifndef VERSION_SCPS_15096
        TextLabel_setInstant(label(self), self->instant);
#endif
        TextLabel_setShowsNextPage(label(self), self->showsNextPage);
    }
}
}

/* ---- GadgetButtons --------------------------------------------------------------------------------------------------- */

/* A whole turn in radians. The angles run downwards and start here again. */
#define TURN 6.28f

/* How visible the display is while the player wears a costume. */
#define COSTUME_OPACITY 0.4f

/* Its layer of sprites, and the usual way of blending. */
enum { LAYER_BUTTONS = 9, MODE_NORMAL = 5 };

/* The pictures of the sign beside a lost gadget. */
enum { SIGN_MONKEY_HAS_IT = 0, SIGN_LIES_IN_AREA = 1 };

/* What statusValues_get returns (StatusValues, status_energy.h), as far as it is used here: the player owns a costume, or the story
 * is at "castle". */
struct FormValues {
    u8 unknown_00[2];
    bool canTransform;
};

/* matching device: the compiler does not move loads and stores past this. */
#define ORDER_STORES() asm("" : : : "memory")

/* matching device: a name as words, which the compiler copies in one go. */
struct NameBlock {
    s32 words[8];
} __attribute__((aligned(16)));

struct NamedValues;                     /* parts.h */

extern "C" {
/* how far each button moves aside while the reel is open */
extern f32 gadgetButtons_reelOffsetsX[BUTTONS], gadgetButtons_reelOffsetsY[BUTTONS];
/* by place in the reel, from left to right; between two gadgets the values go over into those of the next place */
extern f32 gadgetButtons_reelSizes[REEL_PICTURES + 1], gadgetButtons_reelOpacities[REEL_PICTURES + 1];
extern s32 gadgetButtons_reelPriorities[REEL_PICTURES + 1];
extern const simd::Octaword NAME_gadgetButtons_turn;            /* "COM2_SYS_GaChaMeka_Change" */
extern const NameBlock NAME_gadgetButtons_open;                 /* "COM3_NSYS_Biscuit_Break_L" */
extern const simd::Octaword NAME_gadgetButtons_zero_a;          /* "zero_a": the stage after the choice of the character */
extern const simd::Octaword NAME_gadgetButtons_drop_net_monkey, NAME_gadgetButtons_drop_net_area;
extern const simd::Octaword NAME_gadgetButtons_drop_clb_monkey, NAME_gadgetButtons_drop_clb_area;
extern u8 gameRandom[];                                         /* the random numbers */

/* sprites */
s32 spriteLayers_create(s32 layer, s32 textures, s32 sprites);
void spriteLayers_delete(s32 layer);
s32 spriteLayers_addTexture(s32 layer, const char *texture);
s32 spriteLayers_findTexture(s32 layer, const char *texture);
UiSprite *spriteLayers_newSprite(s32 layer);
void Sprite_setRect(UiSprite *, f32 left, f32 top, f32 right, f32 bottom);
void Sprite_setTexture(UiSprite *, s32 texture, s32, s32);
void Sprite_setPriority(UiSprite *, s32 priority, u8);

FormValues *statusValues_get();
f32 getFrameScale();                    /* 59.94 / frames for each second: how much a frame counts */
s32 Random_nextPositive(void *random);        /* a random number, 0 or more */
s32 sound_play(const simd::Octaword &sound);
const simd::Octaword *stage_getAreaName();  /* the name of the stage */
NamedValues *getStageValues();           /* the values that last as long as a stage (probably) */
NamedValues *getGameValues();
s32 Variables_getNumber(NamedValues *, const simd::Octaword &);                /* a number, 0 without one (probably) */
simd::Octaword Variables_getText(NamedValues *, const simd::Octaword &);      /* a text */

/* In which picture of the texture the gadget with this number is, counted from 0 as the pictures. */
s32 gadgetPicture(s32 gadget)
{
    s32 picture = gadget;
    switch (gadget) {
    case 4:
        picture = 5;
        break;
    case 5:
        picture = 6;
        break;
    case 6:
        picture = 4;
        break;
    }
    return picture;
}

/* The gadget after this one in the reel; after the last one comes the first. */
s32 GadgetButtons_nextGadget(GadgetButtons *self, s32 gadget)
{
    if (gadget == GADGETS)
        return 1;
    return gadget + 1;
}

/* How many gadgets the reel has to pass from this one on to come to one that the player has. */
s32 GadgetButtons_countStepsToOwned(GadgetButtons *self, s32 gadget)
{
    s32 steps = 0;
    while (true) {
        if (self->gadgets[gadget] == ITEM_OWNED)
            break;
        gadget = gadget != GADGETS ? gadget + 1 : 1;
        steps++;
    }
    return steps;
}
}

static inline void setSize(UiSprite *sprite, f32 x, f32 y)
{
    sprite->scaleX = x;
    sprite->scaleY = y;
}

static inline void setSizeCenter(UiSprite *sprite, f32 x, f32 y)
{
    sprite->scaleCenterX = x;
    sprite->scaleCenterY = y;
}

static inline void setColor(UiSprite *sprite, u32 color)
{
    sprite->colors[0] = color;
    sprite->colors[1] = color;
    sprite->colors[2] = color;
    sprite->colors[3] = color;
}

static inline void setTextureRect(UiSprite *sprite, f32 u0, f32 v0, f32 u1, f32 v1)
{
    sprite->v1 = v1;
    sprite->u0 = u0;
    sprite->v0 = v0;
    sprite->u1 = u1;
}

/* A layout without data, as its constructor leaves it. */
struct NewLayout : UiLayout {
    void clear()
    {
        data = 0;
        parts = 0;
        partData = 0;
        pad0C[0] = 0;
        pad0C[1] = 0;
        pad0C[2] = 0;
    }
};

static inline s32 selectedButton(const PlayerStatus &player)
{
    return player.selected;
}

/* Loads the layout, finds its parts and makes the sprites of the reel: the pictures from the texture of the first gadget, and
 * the numbers for gadgets that are missing. */
GadgetButtons::GadgetButtons()
{
    s32 i;
    s32 texture;
    UiPartData *part;
    NewLayout *loading;

    spriteLayers_create(LAYER_BUTTONS, 16, 16);
    loading = (NewLayout *)_Znwj(sizeof(NewLayout));
    loading->clear();
    layout = loading;
    Layout_setFile(loading, LayoutFinder_find(layoutLoader(), "rgcs", "/static", "ui_static"));
    Layout_createSprites(loading, LAYER_BUTTONS);
    Layout_clearFlags(layout, SPRITE_SHOWN);
    Layout_setTextureMode(layout, MODE_NORMAL);
    bases[0] = Layout_findPictureOrFirst(layout, "base_ci");
    bases[1] = Layout_findPictureOrFirst(layout, "base_cr");
    bases[2] = Layout_findPictureOrFirst(layout, "base_sq");
    bases[3] = Layout_findPictureOrFirst(layout, "base_tr");
    frames[0] = Layout_findPictureOrFirst(layout, "f_ci");
    frames[1] = Layout_findPictureOrFirst(layout, "f_cr");
    frames[2] = Layout_findPictureOrFirst(layout, "f_sq");
    frames[3] = Layout_findPictureOrFirst(layout, "f_tr");
    pictures[0] = Layout_findPictureOrFirst(layout, "gm_ci");
    pictures[1] = Layout_findPictureOrFirst(layout, "gm_cr");
    pictures[2] = Layout_findPictureOrFirst(layout, "gm_sq");
    pictures[3] = Layout_findPictureOrFirst(layout, "gm_tr");
    signs[0] = Layout_findPictureOrFirst(layout, "sa_ci");
    signs[1] = Layout_findPictureOrFirst(layout, "sa_cr");
    signs[2] = Layout_findPictureOrFirst(layout, "sa_sq");
    signs[3] = Layout_findPictureOrFirst(layout, "sa_tr");
    pulse = 0;
    part = Layout_getPicture(layout, pictures[0]);
    spriteLayers_addTexture(LAYER_BUTTONS, part->texture);
    texture = spriteLayers_findTexture(LAYER_BUTTONS, part->texture);
    for (i = 0; i < REEL_PICTURES; i++) {
        reelPictures[i] = spriteLayers_newSprite(LAYER_BUTTONS);
        Sprite_setTexture(reelPictures[i], texture, -1, -1);
        reelPictures[i]->flags &= ~0xE;
        Sprite_setPriority(reelPictures[i], 1, 1);
        reelPictures[i]->mode = MODE_NORMAL;
        setSizeCenter(reelPictures[i], 0.5f, 0.5f);
        setColor(reelPictures[i], 0x80808080);
        setSize(reelPictures[i], part->scaleX, part->scaleY);
        reelPictures[i]->scaleZ = 1.0f;
        Sprite_setRect(reelPictures[i], part->left, part->top, part->right, part->bottom);
        setTextureRect(reelPictures[i], part->u0 + 0.004f, part->v0 + 0.004f, part->u1 - 0.004f, part->v1 - 0.004f);
    }
    spriteLayers_addTexture(LAYER_BUTTONS, "ui_cs_timelarge_pach");
    texture = spriteLayers_findTexture(LAYER_BUTTONS, "ui_cs_timelarge_pach");
    for (i = 0; i < REEL_PICTURES; i++) {
        reelNumbers[i] = spriteLayers_newSprite(LAYER_BUTTONS);
        Sprite_setTexture(reelNumbers[i], texture, -1, -1);
        reelNumbers[i]->flags &= ~0xE;
        Sprite_setPriority(reelNumbers[i], 0, 1);
        reelNumbers[i]->mode = MODE_NORMAL;
        setSize(reelNumbers[i], 0.5f, 0.5f);
        reelNumbers[i]->scaleZ = 1.0f;
        Sprite_setRect(reelNumbers[i], 0.0f, 0.0f, 0.046875f, 0.0714285671710968f);
        setTextureRect(reelNumbers[i], 0.0f, 0.0f, 0.09375f, 1.0f);
    }
    opacity = 1.0f;
    opacityTarget = 1.0f;
    opacitySpeed = 0.0f;
    isFading = false;
    for (i = 0; i < BUTTONS; i++) {
        basePlaces[i] = Layout_getPicturePoint(layout, bases[i], 4);
        sizes[i] = 1.0f;
    }
    for (i = 0; i < BUTTONS; i++) {
        f32 angle = Random_nextPositive(gameRandom) % 314;

        picturePlaces[i] = Layout_getPicturePoint(layout, pictures[i], 4);
        offsetsX[i] = 0;
        offsetsY[i] = 0;
        anglesX[i] = angle * 0.01f;
        anglesY[i] = anglesX[i] + 1.57f;
    }
    frameAngle = 0;
    frameSize = 0;
    for (i = 0; i < BUTTONS; i++) {
        framePlaces[i] = Layout_getPicturePoint(layout, frames[i], 4);
        Layout_insetPictureTexture(layout, frames[i], 0.0f, 1.0f, 0.0f, 0.0f);
    }
    reelOpenness = 0.0f;
    reel = REEL_CLOSED;
    pulseFrames = 0;
    selected = selectedButton(playerStatus);
    costume = playerStatus.items.costume;
}

extern "C" {
/* Frees the layout and the sprites. */
void GadgetButtons_destruct_base(GadgetButtons *self)
{
    Layout_clear(self->layout);
    UiLayout *layout = self->layout;
    if (layout) {
        Layout_clear(layout);
        _ZdlPv(layout);
    }
    spriteLayers_delete(LAYER_BUTTONS);
}

/* The same once more; the compiler made two copies. */
void GadgetButtons_destruct(GadgetButtons *self)
{
    Layout_clear(self->layout);
    UiLayout *layout = self->layout;
    if (layout) {
        Layout_clear(layout);
        _ZdlPv(layout);
    }
    spriteLayers_delete(LAYER_BUTTONS);
}

/* Takes the present costume as known, so that update does not fade the display for it. */
void GadgetButtons_readCostume(GadgetButtons *self)
{
    /* matching device: flag and address share one register, one after the other. */
    register s32 canTransform asm("t7") = statusValues_get()->canTransform;
    if (canTransform) {
        register const PlayerStatus *player asm("t7") = &playerStatus;
        asm("" : "+r"(player));
        self->costume = player->items.costume;
    }
}

/* Lets the selected button and its gadget jump to a larger size, from which they go back. */
void GadgetButtons_pulseSelected(GadgetButtons *self)
{
    /* matching device: the barriers keep the order of the stores. */
    self->pulseFrames = 0;
    Button button = playerStatus.selected;
    self->sizeSpeeds[button] = 0.23f;
    ORDER_STORES();
    self->sizes[button] = 1.6f;
    ORDER_STORES();
    self->pulse = 1.36f;
}

/* The reel opens: the buttons go aside to make room for it. */
void GadgetButtons_updateReelOpening(GadgetButtons *self)
{
    s32 i;
    s32 button = self->reelButton;
    f32 left = -0.04f;

    if (button != 0)
        left = 0.0f;
    f32 openness = self->reelOpenness;
    for (i = 0; i < BUTTONS; i++) {
        self->offsetsX[i] = (gadgetButtons_reelOffsetsX[i] + left) * openness;
        self->offsetsY[i] = gadgetButtons_reelOffsetsY[i] * openness;
    }
    if (button != playerStatus.selected)
        GadgetButtons_closeReel(self, 0);
    openness = self->reelOpenness * 1.56f;
    self->reelOpenness = openness;
    if (openness >= 1.0f) {
        self->reelOpenness = 1.0f;
        self->reelTurn = 0;
        self->reelSizeSpeed = 0.23f;
        self->reel = REEL_OPEN;
        ORDER_STORES();
        self->reelSize = 2.0f;
    }
}

/* The reel is open: it turns until it stands at the gadget that turnReel has chosen. Each gadget that passes makes a sound,
 * grows and lights up. */
void GadgetButtons_updateReelTurning(GadgetButtons *self)
{
    s32 i;
    f32 left = -0.04f;

    if (self->reelButton != 0)
        left = 0.0f;
    f32 openness = self->reelOpenness;
    for (i = 0; i < BUTTONS; i++) {
        self->offsetsX[i] = (gadgetButtons_reelOffsetsX[i] + left) * openness;
        self->offsetsY[i] = gadgetButtons_reelOffsetsY[i] * openness;
    }

    if (self->isTurning) {
        self->reelTurn *= 1.92f;
        if (self->reelTurn >= 1.0f) {
            simd::Octaword sound = NAME_gadgetButtons_turn;
            sound_play(sound);
            self->reelTurn = 0.0f;
            self->reelGadget = GadgetButtons_nextGadget(self, self->reelGadget);
            s32 steps = self->reelSteps;
            if (steps == 0) {
                self->isTurning = false;
            } else {
                self->reelTurn = 0.05f;
                self->reelSize = 2.0f;
                self->glow = 1.0f;
                self->reelSizeSpeed = 0.23f;
                self->reelSteps = steps - 1;
            }
        }
    }

    if (self->reelSize > 1.0f)
        self->reelSize -= self->reelSizeSpeed;
    else if (self->reelSize < 1.0f)
        self->reelSize += self->reelSizeSpeed;
    self->reelSizeSpeed *= 0.88f;
    self->glow *= 0.23f;
    if (self->glow <= 0.0001f)
        self->glow = 0.0f;
}

/* The reel closes: the buttons come back to their places. */
void GadgetButtons_updateReelClosing(GadgetButtons *self)
{
    s32 i;
    f32 left = -0.04f;

    if (self->reelButton != 0)
        left = 0.0f;
    f32 openness = self->reelOpenness;
    for (i = 0; i < BUTTONS; i++) {
        self->offsetsX[i] = (gadgetButtons_reelOffsetsX[i] + left) * openness;
        self->offsetsY[i] = gadgetButtons_reelOffsetsY[i] * openness;
    }
    f32 rest = openness * 0.56f;
    self->reelOpenness = rest;
    if (rest <= 0.0001f) {
        self->reelOpenness = 0.0f;
        self->reel = REEL_CLOSED;
    }
}

/* Every frame: moves everything on by one frame. Once the player can transform, a change of the costume fades the display: pale
 * with a costume, 1 without. */
void GadgetButtons_update(GadgetButtons *self)
{
    s32 i;
    PlayerStatus *player = &playerStatus;

    if (self->selected != player->selected)
        GadgetButtons_pulseSelected(self);
    s32 selected = player->selected;
    self->selected = selected;

    switch (self->reel) {
    case REEL_OPENS:
        GadgetButtons_updateReelOpening(self);
        break;
    case REEL_OPEN:
        GadgetButtons_updateReelTurning(self);
        break;
    case REEL_CLOSES:
        GadgetButtons_updateReelClosing(self);
        break;
    }

    for (i = 0; i < BUTTONS; i++) {
        if (self->sizes[i] > 1.0f)
            self->sizes[i] -= self->sizeSpeeds[i];
        else if (self->sizes[i] < 1.0f)
            self->sizes[i] += self->sizeSpeeds[i];
        self->sizeSpeeds[i] *= 0.88f;
    }
    for (i = 0; i < BUTTONS; i++) {
        self->anglesX[i] -= 0.018f;
        if (self->anglesX[i] <= 0.0f)
            self->anglesX[i] += TURN;
        self->anglesY[i] -= 0.036f;
        if (self->anglesY[i] <= 0.0f)
            self->anglesY[i] += TURN;
    }

    if (self->pulseFrames >= 4)
#ifdef VERSION_SCPS_15096
        self->pulse *= 0.64f;
#else
        self->pulse = self->pulse * (1.0f - (getFrameScale() - 1.0f)) * 0.64f;
#endif
    else
        self->pulseFrames++;
    if (self->pulse <= 0.0f)
        self->pulse = 0.0f;

    self->frameAngle -= 0.36f;
    if (self->frameAngle <= 0.0f)
        self->frameAngle += TURN / 2;
    self->frameSize = sinf(self->frameAngle) * 0.2f;

    if (self->isFading) {
        if ((s32)(self->opacityTarget * 100.0f) == (s32)(self->opacity * 100.0f)) {
            self->isFading = false;
        } else if (self->opacityTarget <= self->opacity) {
            self->opacity -= self->opacitySpeed;
            if (self->opacity <= self->opacityTarget)
                self->opacity = self->opacityTarget;
        } else {
            self->opacity = self->opacityTarget <? self->opacity + self->opacitySpeed;
        }
    }

    if (statusValues_get()->canTransform) {
        s32 costume = player->items.costume;
        if (self->costume != costume) {
            if (costume) {
                self->isFading = true;
                self->opacityTarget = COSTUME_OPACITY;
            } else {
                self->isFading = true;
                self->opacityTarget = 1.0f;
            }
        }
        self->costume = costume;
    }
}

inline Coordinate::operator f32() const
{
    u128 moved;
    f32 number;
    /* matching device: moves the wanted number to the low end of the register, and reads that as a float. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(moved) : "r"(axis * 4), "r"(*(u128 *)place));
    asm("sll %0,%1,0" : "=r"(number) : "r"(moved));
    return number;
}

/* matching device: as sameName, but the result of the comparison is packed in its own register. */
static inline s32 sameHalf(u128 a, u128 b)
{
    s32 same;
    u128 equal = m2c_ee_pceqw(a, b);
    asm("ppach %0,$0,%0" : "+r"(equal));
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(~(s64)equal));
    return same;
}

static inline bool isSame(const simd::Octaword &a, simd::Octaword b)
{
    return sameHalf(a.lo, b.lo) && sameHalf(a.hi, b.hi);
}

/* Variables_getNumber returns 0 for a name that does not exist, so this is false only for a number below 0. */
static inline bool hasNumber(NamedValues *values, simd::Octaword name)
{
    return Variables_getNumber(values, name) >= 0;
}

static inline simd::Octaword nameValue(NamedValues *values, simd::Octaword name)
{
    return Variables_getText(values, name);
}

static inline void setPartSize(GadgetButtons *self, s32 part, f32 size)
{
    Layout_setPictureScale(self->layout, part, size, size);
}

static inline s32 gadgetOf(const PlayerItems &items, s32 button)
{
    return items.buttons[button];
}

static inline void drawOnce(UiSprite *sprite)
{
    sprite->blend = 0;
    sprite->flags |= SPRITE_SHOWN;
}

/* Every frame: puts all parts to their places and shows them. The gadgets float a little around the middle of their buttons. In
 * the reel, places 0 to 5 go from left to right, 0.06 apart; the gadget in place 2 is the chosen one, and while the reel turns
 * all go one place to the left. A gadget that the player does not have is a dark picture with its number. */
void GadgetButtons_draw(GadgetButtons *self)
{
    ScreenPlace places[BUTTONS];
    s32 i, j;
    PlayerStatus *player = &playerStatus;

    for (i = 0; i < BUTTONS; i++) {
        ScreenPlace &place = places[i];
        place = Layout_getPicturePoint(self->layout, self->bases[i], 4);
    }
    Layout_setFlags(self->layout, SPRITE_ONCE);
    Layout_setOpacity(self->layout, self->opacity, 0);
    for (i = 0; i < BUTTONS; i++) {
        Layout_setPictureOffset(self->layout, self->bases[i], self->offsetsX[i], self->offsetsY[i]);
        setPartSize(self, self->bases[i], self->sizes[i] - self->reelOpenness * 0.2f);
        Layout_setPictureOpacity(self->layout, self->bases[i], 0, self->opacity * (1.0f - self->reelOpenness * 0.56f));
    }

    if (self->reel == REEL_OPEN) {
        Layout_clearPictureFlags(self->layout, self->pictures[self->reelButton], SPRITE_ONCE);
        Layout_getTextureKey(self->layout, self->pictures[0], gadgetOf(player->items, self->reelButton) - 1);
        f32 floatX = sinf(self->anglesX[self->reelButton]) * 0.006f;
        f32 floatY = cosf(self->anglesY[self->reelButton]) * 0.008f;
        s32 gadget;
        UiPartData *part = Layout_getPicture(self->layout, self->pictures[0]);

        for (i = 0; i < REEL_PICTURES; i++) {
            drawOnce(self->reelPictures[i]);
            Sprite_setRect(self->reelPictures[i],
                          part->left - self->picturePlaces[0][0] + places[self->reelButton][0] +
                              floatX - self->reelTurn * 0.06f - (0.12f - i * 0.06f),
                          part->top - self->picturePlaces[0][1] + places[self->reelButton][1] + floatY,
                          part->right - self->picturePlaces[0][0] + places[self->reelButton][0] +
                              floatX - self->reelTurn * 0.06f - (0.12f - i * 0.06f),
                          part->bottom - self->picturePlaces[0][1] + places[self->reelButton][1] + floatY);
            f32 size = gadgetButtons_reelSizes[i + 1] +
                       (gadgetButtons_reelSizes[i] - gadgetButtons_reelSizes[i + 1]) * self->reelTurn;
            self->reelPictures[i]->scaleZ = 1.0f;
            setSize(self->reelPictures[i], size, size);
            if (self->reelTurn <= 0.0f)
                Sprite_setPriority(self->reelPictures[i], gadgetButtons_reelPriorities[i + 1], 1);
            else
                Sprite_setPriority(self->reelPictures[i], gadgetButtons_reelPriorities[i], 1);
            s32 color = 0x808080;
            if (self->reelTurn <= 0.0f)
                color += (s32)(gadgetButtons_reelOpacities[i + 1] * self->opacity * 127.0f) << 24;
            else
                color += (s32)(gadgetButtons_reelOpacities[i] * self->opacity * 127.0f) << 24;
            setColor(self->reelPictures[i], color);

            gadget = self->reelGadget;
            gadget = gadget + i - 2;
            if (gadget < 2)
                gadget += GADGETS;
            if (gadget >= GADGETS + 1)
                gadget -= GADGETS;
            UiPictureKey *picture;
            if (self->gadgets[gadget] != ITEM_OWNED)
                picture = Layout_getTextureKey(self->layout, self->pictures[0], PICTURE_MISSING);
            else
                picture = Layout_getTextureKey(self->layout, self->pictures[0], gadgetPicture(gadget - 1));
            setTextureRect(self->reelPictures[i], picture->u0 + 0.004f, picture->v0 + 0.004f, picture->u1 - 0.004f,
                           picture->v1 - 0.004f);

            bool isStage = !isSame(*stage_getAreaName(), NAME_gadgetButtons_zero_a);
            bool showsNumber;
            /* matching device: the assignment inside the condition keeps the answer in a register of one byte. */
            if (showsNumber = self->gadgets[gadget] == ITEM_OWNED ? false : isStage) {
                drawOnce(self->reelNumbers[i]);
                setColor(self->reelNumbers[i], color);
                setSize(self->reelNumbers[i], 0.6f, 0.6f);
                self->reelNumbers[i]->scaleZ = 1.0f;
                Sprite_setRect(self->reelNumbers[i],
                              places[self->reelButton][0] + 0.0078f + floatX - self->reelTurn * 0.06f - (0.12f - i * 0.06f),
                              places[self->reelButton][1] + 0.0089f + floatY,
                              places[self->reelButton][0] + 0.046875f + 0.0078f +
                                  floatX - self->reelTurn * 0.06f - (0.12f - i * 0.06f),
                              places[self->reelButton][1] + 0.0714285671710968f + 0.0089f + floatY);
                setTextureRect(self->reelNumbers[i], gadget * 0.09375f, 0.0f, (gadget + 1) * 0.09375f, 1.0f);
            }
        }

        /* the gadget in the middle, or the one that comes there, is larger after a turn */
        if (self->reelTurn <= 0.0f) {
            f32 size = gadgetButtons_reelSizes[3] + (gadgetButtons_reelSizes[2] - gadgetButtons_reelSizes[3]) * self->reelTurn +
                       (self->reelSize - 1.0f);
            self->reelPictures[2]->scaleZ = 1.0f;
            setSize(self->reelPictures[2], size, size);
        } else {
            f32 size = gadgetButtons_reelSizes[4] + (gadgetButtons_reelSizes[3] - gadgetButtons_reelSizes[4]) * self->reelTurn +
                       (self->reelSize - 1.0f);
            self->reelPictures[3]->scaleZ = 1.0f;
            setSize(self->reelPictures[3], size, size);
        }
        gadget = self->reelGadget + 1;
        if (gadget < 2)
            gadget += GADGETS;
        if (gadget >= GADGETS + 1)
            gadget -= GADGETS;
        if ((self->glow > 0.0f) & (self->gadgets[gadget] == ITEM_OWNED)) {
            s32 color = 0x80808080;
            color += (s32)(self->glow * 32.0f) << 24;
            if (self->reelTurn <= 0.0f) {
                self->reelPictures[2]->blend = 1;
                setColor(self->reelPictures[2], color);
            } else {
                self->reelPictures[3]->blend = 1;
                setColor(self->reelPictures[3], color);
            }
        }
    }

    for (j = 0; j < BUTTONS; j++) {
        f32 floatX = sinf(self->anglesX[j]) * 0.006f;
        f32 floatY = cosf(self->anglesY[j]) * 0.008f;
        Layout_setPictureOffset(self->layout, self->pictures[j], places[j][0] - self->picturePlaces[j][0] + floatX,
                      places[j][1] - self->picturePlaces[j][1] + floatY);
        const PlayerItems *items = &player->items;
        if (items->buttons[j] == 0)
            Layout_clearPictureFlags(self->layout, self->pictures[j], SPRITE_SHOWN);
        else
            Layout_setPictureTextureFrame(self->layout, self->pictures[j], gadgetPicture(items->buttons[j] - 1));
        if (j == player->selected) {
            Layout_setPicturePriority(self->layout, self->pictures[j], 0);
            f32 size = self->pulse + 1.24f;
            Layout_setPictureScale(self->layout, self->pictures[j], size, size);
        } else {
            Layout_setPictureOpacity(self->layout, self->pictures[j], 0, self->opacity * (1.0f - self->reelOpenness * 0.46f));
            Layout_setPicturePriority(self->layout, self->pictures[j], 1);
            f32 size = 0.74f - self->reelOpenness * 0.2f;
            Layout_setPictureScale(self->layout, self->pictures[j], size, size);
        }
    }

    for (j = 0; j < BUTTONS; j++) {
        if (j == player->selected) {
            Layout_setPictureOffset(self->layout, self->frames[j], places[j][0] - self->framePlaces[j][0],
                          places[j][1] - self->framePlaces[j][1]);
            f32 size = self->frameSize + 1.4f;
            Layout_setPictureScale(self->layout, self->frames[j], size, size);
            Layout_setPictureOpacity(self->layout, self->frames[j], 0, self->opacity * (1.0f - self->reelOpenness * 0.78f));
        } else {
            Layout_clearPictureFlags(self->layout, self->frames[j], SPRITE_ONCE);
        }
    }

    for (j = 0; j < BUTTONS; j++) {
        Layout_setPicturePriority(self->layout, self->signs[j], 0);
        f32 floatX = sinf(self->anglesX[j]) * 0.006f;
        f32 floatY = cosf(self->anglesY[j]) * 0.008f;
        Layout_setPictureOffset(self->layout, self->signs[j], places[j][0] - self->picturePlaces[j][0] + floatX,
                      places[j][1] - self->picturePlaces[j][1] + floatY);
        if (j == player->selected) {
            f32 size = 1.0f - self->reelOpenness * 0.2f;
            Layout_setPictureScale(self->layout, self->signs[j], size, size);
            Layout_setPictureOpacity(self->layout, self->signs[j], 0, self->opacity);
        } else {
            f32 size = 1.0f - self->reelOpenness * 0.5f;
            Layout_setPictureScale(self->layout, self->signs[j], size, size);
            Layout_setPictureOpacity(self->layout, self->signs[j], 0, self->opacity - self->reelOpenness * 0.43f);
        }
        const PlayerItems *items = &player->items;
        s32 gadget = items->buttons[j];
        if (gadget == GADGET_NET) {
            if (hasNumber(getStageValues(), NAME_gadgetButtons_drop_net_monkey)) {
                Layout_setPictureTextureFrame(self->layout, self->signs[j], SIGN_MONKEY_HAS_IT);
            } else {
                simd::Octaword area = nameValue(getStageValues(), NAME_gadgetButtons_drop_net_area);
                if (strcmp("", (const char *)&area) == 0)
                    Layout_clearPictureFlags(self->layout, self->signs[j], SPRITE_ONCE);
                else
                    Layout_setPictureTextureFrame(self->layout, self->signs[j], SIGN_LIES_IN_AREA);
            }
        } else if (gadget == GADGET_CLUB) {
            if (hasNumber(getStageValues(), NAME_gadgetButtons_drop_clb_monkey)) {
                Layout_setPictureTextureFrame(self->layout, self->signs[j], SIGN_MONKEY_HAS_IT);
            } else {
                simd::Octaword area = nameValue(getStageValues(), NAME_gadgetButtons_drop_clb_area);
                if (strcmp("", (const char *)&area) == 0)
                    Layout_clearPictureFlags(self->layout, self->signs[j], SPRITE_ONCE);
                else
                    Layout_setPictureTextureFrame(self->layout, self->signs[j], SIGN_LIES_IN_AREA);
            }
        } else {
            Layout_clearPictureFlags(self->layout, self->signs[j], SPRITE_ONCE);
        }
    }
}

/* One of ReelState. */
s32 GadgetButtons_getReelState(GadgetButtons *self)
{
    return self->reel;
}

}

/* matching device: other types for the same bytes, so that the compiler orders the loads and stores as it did: the state of the
 * gadgets 1 to 10 as a row of eight and two more, the gadgets on the buttons as an enum. */
struct FirstStates {
    s32 first[8];
};
struct GadgetStates : FirstStates {
    s32 ninth, tenth;
};

struct ItemsView {
    u8 pad00[0x34];
    GadgetStates gadgets;           /* PlayerItems::gadgets from number 1 on */
    s32 pad5C;
    Gadget buttons[BUTTONS];
};

struct StatusView {
    u8 pad00[0x0C];
    ItemsView items;
    s32 selected;
};

struct ReelView {
    u8 pad000[0x148];
    s32 reel;
    u8 pad14C[0x16C - 0x14C];
    f32 reelOpenness;
    u8 pad170[0x178 - 0x170];
    s32 reelButton;
    Gadget reelGadget;
    Gadget buttonsBefore[BUTTONS];
    u8 isTurning;
    u8 pad191[0x198 - 0x191];
    GadgetStates gadgets;           /* GadgetButtons::gadgets from number 1 on */
};

static inline void takeGadgets(ReelView *self, Gadget chosen, s32 gadget1, s32 gadget2, s32 gadget3, s32 gadget4, s32 gadget5,
                               s32 gadget6, s32 gadget7, s32 gadget8, s32 gadget9, s32 gadget10)
{
    self->gadgets.tenth = gadget10;
    self->reelGadget = chosen;
    self->gadgets.first[0] = gadget1;
    self->gadgets.first[1] = gadget2;
    self->gadgets.first[2] = gadget3;
    self->gadgets.first[3] = gadget4;
    self->gadgets.first[4] = gadget5;
    self->gadgets.first[5] = gadget6;
    self->gadgets.first[6] = gadget7;
    self->gadgets.first[7] = gadget8;
    self->gadgets.ninth = gadget9;
}

extern "C" {
/* Opens the reel at the button of the selected gadget, and remembers what the player has and where it was. */
void GadgetButtons_openReel(GadgetButtons *buttons)
{
    ReelView *self = (ReelView *)buttons;
    const StatusView *player = (const StatusView *)&playerStatus;
    const ItemsView *items;

    self->reel = REEL_OPENS;
    self->reelOpenness = 0.03f;
    for (s32 i = 0; i < BUTTONS; i++) {
        items = &player->items;
        self->buttonsBefore[i] = items->buttons[i];
    }

    s32 button = player->selected;
    takeGadgets(self, items->buttons[button], player->items.gadgets.first[0], player->items.gadgets.first[1],
                player->items.gadgets.first[2], player->items.gadgets.first[3], player->items.gadgets.first[4],
                player->items.gadgets.first[5], player->items.gadgets.first[6], player->items.gadgets.first[7],
                player->items.gadgets.ninth, player->items.gadgets.tenth);

    NameBlock sound(NAME_gadgetButtons_open);
    self->reelButton = button;
    self->isTurning = false;
    sound_play((const simd::Octaword &)sound);
}

/* Starts to turn the reel to the next gadget that the player has. Returns 0 if it is still turning. */
s32 GadgetButtons_turnReel(GadgetButtons *self)
{
    s32 isStarted = 0;
    if (!self->isTurning) {
        self->reelTurn = 0.05f;
        self->isTurning = true;
        self->reelSteps = GadgetButtons_countStepsToOwned(self, GadgetButtons_nextGadget(self, self->reelGadget));
        isStarted = 1;
        self->glow = 1.0f;
        self->reelSize = 2.0f;
        self->reelSizeSpeed = 0.23f;
    }
    return isStarted;
}

/* Closes the reel. If its new gadget is on another button too, all buttons get back the gadgets that they had before,
    and the button
 * that had the gadget already becomes the selected one. The second argument is 0 or 1, but is not used. */
void GadgetButtons_closeReel(GadgetButtons *self, s32)
{
    s32 i, j;
    s32 now[BUTTONS];
    PlayerStatus *player = &playerStatus;
    s32 selected = player->selected;
    PlayerItems *items;

    self->reel = REEL_CLOSES;
    for (i = 0; i < BUTTONS; i++) {
        items = &player->items;
        now[i] = items->buttons[i];
    }

    bool isTwice = false;
    for (i = 0; i < BUTTONS; i++) {
        for (j = 0; j < BUTTONS; j++) {
            if (i != j && ((now[i] == now[j]) & (now[i] != 0))) {
                isTwice = true;
                break;
            }
        }
    }
    if (isTwice) {
        for (i = 0; i < BUTTONS; i++) {
            if (i != selected && now[selected] == now[i])
                now[i] = self->buttonsBefore[selected];
        }
        for (i = 0; i < BUTTONS; i++) {
            s32 gadget = self->buttonsBefore[i];
            items->buttons[i] = gadget;
            if (gadget == now[selected])
                player->selected = (Button)i;
        }
    }
}

/* The gadget to which turnReel turns the reel. */
s32 GadgetButtons_findNextGadget(GadgetButtons *self)
{
    s32 gadget = self->reelGadget;
    gadget = GadgetButtons_nextGadget(self, gadget);
    gadget += GadgetButtons_countStepsToOwned(self, gadget);
    if (gadget >= GADGETS + 1)
        gadget -= GADGETS;
    return gadget;
}

/* Fades the display to an opacity; with a costume it never becomes more than pale. */
void GadgetButtons_fadeTo(GadgetButtons *self, f32 opacity, f32 speed)
{
    self->opacityTarget = opacity;
    self->isFading = true;
    self->opacitySpeed = speed;
    if (playerStatus.items.costume != 0 && opacity >= COSTUME_OPACITY)
        self->opacityTarget = COSTUME_OPACITY;
}

/* Sets the opacity in one frame, without the limit for a costume. */
void GadgetButtons_setOpacity(GadgetButtons *self, f32 opacity)
{
    self->opacityTarget = opacity;
    self->isFading = true;
    ORDER_STORES();
    self->opacitySpeed = 1.0f;
}
}
/* ---- The warp gate --------------------------------------------------------------------------------------------------- */

struct Entity;
struct ApproachDemo;

/* The part of the entity "CDemo" with which this screen talks to it. The word for it is "stationDemoIF". */
struct StationDemo {
    struct Functions {
        s32 (*hasClosed)(StationDemo *);
        s32 (*answer)(StationDemo *);           /* 0 yes, 1 no: does the player want to learn how to use it? */
        StationDemo *(*unused)(StationDemo *, s128);
        void (*start)(StationDemo *);
    } *functions;
};

/* The entity: it shows a new gadget or costume and asks the question. */
struct TravelDemo {
    struct Functions {
        void *unused[2];
        StationDemo *(*interface)(TravelDemo *, s128 name);
    } *functions;
};

/* What is shown. */
struct TravelDemoItem {
    s32 kind;                                   /* 0 a gadget, 1 a costume */
    s32 number;
    simd::Octaword unknown_10;                  /* empty here */
};

enum { ITEM_GADGET = 0, ITEM_COSTUME = 1 };

extern "C" {
extern StageClearMark *warpGate_clearMark;
extern StageRow *warpGate_stageRow;
extern MonkeyCount *warpGate_monkeyCount;
extern StageTitle *warpGate_stageTitle;
extern BestTime *warpGate_bestTime;
extern StageModeHelp *warpGate_modeHelp;
extern StageArrows *warpGate_arrows;
extern WarpGatePreview *warpGate_preview;

extern bool warpGate_isFinished;                /* the screen can be closed */
extern s32 warpGate_newGadget, warpGate_newCostume;
extern bool warpGate_startsTimeAttack, warpGate_startsFreePlay;
extern bool warpGate_isApproaching;
extern s32 warpGate_isEntering;                 /* the camera flies into the gate */
extern f32 warpGate_cameraForward, warpGate_cameraUp;   /* how fast it does */
extern simd::Octaword warpGate_tutorial;        /* the tutorial that comes before the stage, or empty */
extern bool warpGate_isGadget;                  /* the new item is a gadget and not a costume */
extern f32 warpGate_itemOpacity, warpGate_itemSpeed;    /* of enterAfterItem */
extern s32 warpGate_itemFrames;
extern f32 warpGate_enterOpacity, warpGate_enterSpeed;  /* of enterStage */
extern s32 warpGate_enterFrames;
extern f32 warpGate_leaveOpacity, warpGate_chooseOpacity;
extern s32 warpGate_chooseUnused;
extern bool warpGate_stageChanged;              /* the displays of the stage have to start again */
extern ApproachDemo *warpGate_approachDemo;
extern const void *WarpGateScreen_vtable[];

extern MenuPad menuKeys[2];
extern struct StageStatus *D_006A3318;          /* another display of the stage, which fades like GadgetButtons */

/* sounds */
extern const simd::Octaword NAME_warpGate_warp_in_after_item, NAME_warpGate_warp_in;        /* both "COM2_SYS_Warp_in2" */
extern const simd::Octaword NAME_warpGate_buzzer_round2, NAME_warpGate_buzzer_boss6, NAME_warpGate_buzzer_boss4,
    NAME_warpGate_buzzer_boss_done;
extern const simd::Octaword NAME_warpGate_ok, NAME_warpGate_ok_time_attack, NAME_warpGate_ok_free_play, NAME_warpGate_cancel;
extern const simd::Octaword NAME_warpGate_cursor_left, NAME_warpGate_cursor_right;
/* named values */
extern const simd::Octaword NAME_warpGate_stage_progress, NAME_warpGate_stage_progress_time_attack,
    NAME_warpGate_stage_progress_free_play;
extern const simd::Octaword NAME_warpGate_next_stage_choice;
extern const s128 NAME_warpGate_stationDemoIF;
extern const simd::Octaword NAME_warpGate_camera;

/* steps, see UiStep */
void StepRunner_construct(UiStep *);                                   /* constructor */
void StepRunner_destruct(UiStep *);                                   /* destructor */
void StepRunner_change(UiStep *, void (*run)());
f32 StepRunner_increase(UiStep *, f32 value, f32 speed, f32 end);
f32 StepRunner_decrease(UiStep *, f32 value, f32 speed, f32 end);

void stageFiles_preloadDirectory(const char *folder);                         /* makes the files of a folder ready (probably) */
void music_fadeTo(f32 volume, f32 seconds);                    /* fades the music (probably) */
void screenFade_toWhite(f32 seconds);                                /* the picture fades to white */
void stageCommand_enterNorma(const simd::Octaword &stage, s32 mode);      /* starts a stage: a StageMode */
void stageCommand_enterTutorial(const simd::Octaword &stage, s32);           /* starts a tutorial */
s32 MenuKeys_get(MenuPad *, s32 repeat);
/* Variables_getText once more, with the place for the result as an argument */
void readName(simd::Octaword *text, NamedValues *, const simd::Octaword *name) asm("Variables_getText");
void Variables_setText(NamedValues *, const simd::Octaword *name, const simd::Octaword *text);
void findNewEquipment(NewItem *, const simd::Octaword *stage);     /* finds what the player gets before this stage */
void giveNewEquipment(NewItem *);                                  /* gives it to the player */
s32 stage_countMonkeys(const StageNames *, u8);                      /* how many monkeys there are */
s32 stage_countCaughtMonkeys(const StageNames *, u8);                      /* how many are caught */

TravelDemo *entities_find(const simd::Octaword &name);
TravelDemo *TravelDemoManagerEntity_create(const simd::Octaword &name, const TravelDemoItem &);
void cameras_add(WarpGateCamera *);                           /* adds it to the entities (probably) */

void StatusEnergy_fadeTo(StageStatus *, f32 opacity, f32 speed);
/* a story scene that is played only once in a saved game */
void StationCommentSlot_construct(ApproachDemo *);                             /* constructor */
void StationCommentSlot_destruct(ApproachDemo *);                             /* destructor */
s32 StationCommentSlot_startIfNew(ApproachDemo *, const char *name);            /* starts it */
s32 StationCommentSlot_isRunning(ApproachDemo *);                              /* is it still running? */
void StationCommentSlot_update(ApproachDemo *);                             /* every frame */

void StageClearMark_draw(StageClearMark *);
void StageRow_scroll(StageRow *, u8 atOnce);
void StageRow_draw(StageRow *, f32 opacity);
void MonkeyCount_draw(MonkeyCount *);
void MonkeyCount_slideIn(MonkeyCount *);
void BestTime_draw(BestTime *);
void BestTime_slideIn(BestTime *);
void StageModeHelp_place(StageModeHelp *, f32 opacity);
void StageModeHelp_draw(StageModeHelp *);
void StageArrows_draw(StageArrows *);
void WarpGateCamera_construct(WarpGateCamera *, const simd::Octaword *name);

void warpGate_choose();
void warpGate_initStatics(s32 isConstruction, s32 priority);
}

/* 1 if this half of a name is empty. */
static inline s32 isEmptyHalf(u128 half)
{
    /* matching device: the operands of nor stand in the other order than in isAllOnes. */
    u64 same = equalWords(half, 0);
    s32 all;
    asm("nor %0,$0,%1" : "=r"(same) : "r"(same));
    asm("sltiu %0,%1,1" : "=r"(all) : "r"(same));
    return all;
}

static inline bool isEmpty(const simd::Octaword &name)
{
    return isEmptyHalf(name.lo) && isEmptyHalf(name.hi);
}

/* How many frames a start takes from the moment that the pictures are nearly gone, and what happens on the way. */
enum {
    ENTER_FRAMES = 120,
    ENTER_MUSIC_OFF = 60,
    ENTER_SOUND = 55,
    ENTER_SOUND_AFTER_ITEM = 50,
    ENTER_WHITE = 40
};

extern "C" {
/* Step: enters the stage after a new gadget or costume was shown, by way of its tutorial if the player wants it. The camera flies
 * into the gate faster and faster, the picture becomes white, and the stage starts. */
void warpGate_enterAfterItem()
{
    UiStep *step = &warpGate_step;
    if (!step->isStarted) {
        stageFiles_preloadDirectory("/etc/norma");
        warpGate_itemOpacity = 1.0f;
        warpGate_itemSpeed = 0.1f;
        warpGate_itemFrames = ENTER_FRAMES;
        warpGate_isEntering = 1;
        warpGate_cameraForward = 0.0f;
        warpGate_cameraUp = 0.0f;
        step->isStarted = true;
    }
    if (warpGate_itemOpacity <= 0.0f)
        warpGate_itemOpacity = 0.0f;
    if (warpGate_itemFrames <= 0) {
        simd::Octaword stage;
        char text[32];
        simd::Octaword name;
        sprintf(text, "%s_a", (const char *)&warpGate_stages[warpGate_stage]);
        Octaword_fromText(&name, text);
        stage = name;
        if (!isEmpty(warpGate_tutorial))
            stageCommand_enterTutorial(warpGate_tutorial, 1);
        else
            stageCommand_enterNorma(stage, STAGE_NORMAL);
        warpGate_isFinished = true;
        warpGate_isEntering = 0;
    }
    if (warpGate_itemFrames == ENTER_MUSIC_OFF)
        music_fadeTo(0.0f, 0.5f);
    if (warpGate_itemFrames == ENTER_SOUND_AFTER_ITEM) {
        simd::Octaword sound = NAME_warpGate_warp_in_after_item;
        sound_play(sound);
    }
    if (warpGate_itemFrames == ENTER_WHITE)
        screenFade_toWhite(0.3f);
    if (warpGate_itemOpacity <= 0.4f) {
        warpGate_itemFrames--;
        warpGate_cameraForward = warpGate_itemSpeed;
        warpGate_cameraUp = warpGate_itemSpeed;
        warpGate_itemSpeed *= 1.08f;
    }
    warpGate_itemOpacity = StepRunner_decrease(&warpGate_step, warpGate_itemOpacity, 0.06f, 0.0f);
}

/* Step: shows the new gadget and asks whether the player wants the tutorial. */
void warpGate_showGadget()
{
    simd::Octaword name;
    TravelDemoItem item;
    UiStep *step = &warpGate_step;

    if (!step->isStarted)
        step->isStarted = true;
    Octaword_fromText(&name, "CDemo");
    TravelDemo *demo = entities_find(name);
    if (demo) {
        StationDemo *station = demo->functions->interface(demo, NAME_warpGate_stationDemoIF);
        if (station->functions->hasClosed(station)) {
            if (station->functions->answer(station)) {
                StepRunner_change(step, warpGate_enterAfterItem);
                name.lo = 0;
                name.hi = 0;
                /* matching device: volatile, so that the zeros are not copied from the other name. */
                *(volatile u128 *)&warpGate_tutorial.lo = 0;
                warpGate_tutorial.hi = 0;
            } else {
                StepRunner_change(step, warpGate_enterAfterItem);
            }
        }
    } else {
        item.kind = ITEM_GADGET;
        item.number = warpGate_newGadget;
        item.unknown_10.lo = 0;
        item.unknown_10.hi = 0;
        Octaword_fromText(&name, "CDemo");
        demo = TravelDemoManagerEntity_create(name, item);
        StationDemo *station = demo->functions->interface(demo, NAME_warpGate_stationDemoIF);
        if (station)
            station->functions->start(station);
    }
}

/* Step: the same for a new costume. */
void warpGate_showCostume()
{
    simd::Octaword name;
    TravelDemoItem item;
    UiStep *step = &warpGate_step;

    if (!step->isStarted)
        step->isStarted = true;
    Octaword_fromText(&name, "CDemo");
    TravelDemo *demo = entities_find(name);
    if (demo) {
        StationDemo *station = demo->functions->interface(demo, NAME_warpGate_stationDemoIF);
        if (station->functions->hasClosed(station)) {
            if (station->functions->answer(station)) {
                StepRunner_change(step, warpGate_enterAfterItem);
                name.lo = 0;
                name.hi = 0;
                /* matching device: volatile, so that the zeros are not copied from the other name. */
                *(volatile u128 *)&warpGate_tutorial.lo = 0;
                warpGate_tutorial.hi = 0;
            } else {
                StepRunner_change(step, warpGate_enterAfterItem);
            }
        }
    } else {
        item.kind = ITEM_COSTUME;
        /* matching device: keeps the number in this register while the kind is stored. */
        register s32 number asm("t6") = warpGate_newCostume;
        asm("" : "+r"(number));
        item.number = number;
        item.unknown_10.lo = 0;
        item.unknown_10.hi = 0;
        Octaword_fromText(&name, "CDemo");
        demo = TravelDemoManagerEntity_create(name, item);
        StationDemo *station = demo->functions->interface(demo, NAME_warpGate_stationDemoIF);
        if (station)
            station->functions->start(station);
    }
}

/* Step: the player gets something new before the stage. */
void warpGate_beginItem()
{
    UiStep *step = &warpGate_step;

    if (!step->isStarted)
        step->isStarted = true;
    if (warpGate_isGadget)
        StepRunner_change(step, warpGate_showGadget);
    else
        StepRunner_change(step, warpGate_showCostume);
}

/* Step: enters the chosen stage: as enterAfterItem, but the row of the stages fades out as well, and the stage can be started for
 * a time attack or for free play. */
void warpGate_enterStage()
{
    UiStep *step = &warpGate_step;
    if (!step->isStarted) {
        stageFiles_preloadDirectory("/etc/norma");
        warpGate_enterOpacity = 1.0f;
        warpGate_enterSpeed = 0.1f;
        warpGate_enterFrames = ENTER_FRAMES;
        warpGate_isEntering = 1;
        warpGate_cameraForward = 0.0f;
        warpGate_cameraUp = 0.0f;
        step->isStarted = true;
    }
    if (warpGate_enterOpacity <= 0.0f)
        warpGate_enterOpacity = 0.0f;
    if (warpGate_enterFrames <= 0) {
        simd::Octaword stage;
        char text[32];
        simd::Octaword name;
        sprintf(text, "%s_a", (const char *)&warpGate_stages[warpGate_stage]);
        Octaword_fromText(&name, text);
        stage = name;
        if (!isEmpty(warpGate_tutorial))
            stageCommand_enterTutorial(warpGate_tutorial, 1);
        else if (warpGate_startsTimeAttack)
            stageCommand_enterNorma(stage, STAGE_TIME_ATTACK);
        else if (warpGate_startsFreePlay)
            stageCommand_enterNorma(stage, STAGE_FREE_PLAY);
        else
            stageCommand_enterNorma(stage, STAGE_NORMAL);
        warpGate_isFinished = true;
        warpGate_isEntering = 0;
    }
    if (warpGate_enterFrames == ENTER_MUSIC_OFF)
        music_fadeTo(0.0f, 0.5f);
    if (warpGate_enterFrames == ENTER_SOUND) {
        simd::Octaword sound = NAME_warpGate_warp_in;
        sound_play(sound);
    }
    if (warpGate_enterFrames == ENTER_WHITE)
        screenFade_toWhite(0.3f);
    if (warpGate_enterOpacity <= 0.4f) {
        warpGate_enterFrames--;
        warpGate_cameraForward = warpGate_enterSpeed;
        warpGate_cameraUp = warpGate_enterSpeed;
        warpGate_enterSpeed *= 1.08f;
    }
    StageRow_draw(warpGate_stageRow, warpGate_enterOpacity);
    StageRow_scroll(warpGate_stageRow, 0);
    StageClearMark_draw(warpGate_clearMark);
    Layout_setOpacity(warpGate_clearMark->layout, warpGate_enterOpacity, 0);
    warpGate_enterOpacity = StepRunner_decrease(&warpGate_step, warpGate_enterOpacity, 0.06f, 0.0f);
}

/* Step: the player goes away from the gate. The row of the stages fades out, and the displays of the stage come back. */
void warpGate_leave()
{
    UiStep *step = &warpGate_step;

    if (!step->isStarted) {
        warpGate_leaveOpacity = 1.0f;
        step->isStarted = true;
    }
    f32 speed = 0.08f;
    StageRow_draw(warpGate_stageRow, warpGate_leaveOpacity);
    StageRow_scroll(warpGate_stageRow, 0);
    StageClearMark_draw(warpGate_clearMark);
    Layout_setOpacity(warpGate_clearMark->layout, warpGate_leaveOpacity, 0);
    f32 opacity = StepRunner_decrease(&warpGate_step, warpGate_leaveOpacity, speed, 0.0f);
    warpGate_leaveOpacity = opacity;
    if (opacity <= 0.0f) {
        StatusEnergy_fadeTo(D_006A3318, 1.0f, speed);
        GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, speed);
        warpGate_isFinished = true;
    }
}
}

/* Goes to the stage before or after, with a sound. */
static inline __attribute__((always_inline)) void changeStage(simd::Octaword &sound, const simd::Octaword *name, s32 step,
                            bool changed)
{
    s32 next = warpGate_stage + step;
    /* matching device: both directions share the end of this function; for that the first half of the name has to be in t5 and its
     * address in t6, and the stores come after the load of the second half. */
    register u128 lo asm("t5") = name->lo;
    register const simd::Octaword *address asm("t6") = name;
    u128 hi;
    asm("lq %0,16(%3)" : "=r"(hi), "+r"(next), "+r"(lo) : "r"(address), "m"(address->hi), "m"(warpGate_stageChanged) : "a0");
    warpGate_stage = next;
    warpGate_stageChanged = changed;
    sound.lo = lo;
    sound.hi = hi;
}

extern "C" {
/* Step: the player chooses a stage. LEFT and RIGHT go through the stages up to the newest one (not in the demo version), CROSS
 * or CIRCLE enters the stage, START enters it for a time attack, SELECT for free play, TRIANGLE
 * or SQUARE leaves the gate.
 *
 * CROSS only makes a buzzer sound for the stages with one opponent that is beaten already, and for those that are not open yet.
 * START works for all stages but the newest one, after the end of the story for that too (except specter2 as long
 * as it is not beaten); SELECT works after the end of the story
 * for the stages in which all monkeys are caught. */
void warpGate_choose()
{
    simd::Octaword progress, result, key, name;
    NewItem item;
    UiStep *step = &warpGate_step;
    if (!step->isStarted) {
        warpGate_chooseUnused = 0;
        warpGate_chooseOpacity = 0.0f;
        warpGate_stageChanged = true;
        StageRow_scroll(warpGate_stageRow, 1);
        step->isStarted = true;
    }

    StageRow_draw(warpGate_stageRow, warpGate_chooseOpacity);
    StageRow_scroll(warpGate_stageRow, 0);
    StageClearMark_draw(warpGate_clearMark);
    Layout_setOpacity(warpGate_clearMark->layout, warpGate_chooseOpacity, 0);
    MonkeyCount_draw(warpGate_monkeyCount);
    MonkeyCount_slideIn(warpGate_monkeyCount);

    /* matching device: the title stays in one register. */
    register StageTitle *title asm("s0") = warpGate_stageTitle;
    Layout_setFlags(title->layout, SPRITE_ONCE);
    Layout_setFrame(title->layout, warpGate_stage);
    title = warpGate_stageTitle;
    Layout_stretchHeight(title->layout, 1.0f - title->closed, 3.0f);
    Layout_setOpacity(title->layout, 1.0f - title->closed, 0);
    title->closed *= 0.56f;
    BestTime_draw(warpGate_bestTime);
    BestTime_slideIn(warpGate_bestTime);
    StageModeHelp_draw(warpGate_modeHelp);
    StageModeHelp_place(warpGate_modeHelp, warpGate_chooseOpacity);
    StageArrows_draw(warpGate_arrows);
    StageArrows *arrows = warpGate_arrows;
    if (arrows->lastFrame <= arrows->frame)
        arrows->frame = 0;
    else
        arrows->frame += 1.0f;
    f32 speed = 0.08f;
    f32 opacity = StepRunner_increase(&warpGate_step, warpGate_chooseOpacity, speed, 1.0f);
    warpGate_chooseOpacity = opacity;

    if (MenuKeys_get(menuKeys, 0) == MENU_ACCEPT) {
        NamedValues *values = getGameValues();
        simd::Octaword *valueName = &key;
        simd::Octaword *value = &result;
        key = NAME_warpGate_stage_progress;
        readName(value, values, valueName);
        progress = result;
        if (strcmp((const char *)&progress, "round2") == 0) {
            if ((warpGate_stage == STAGE_BOSS6) | (warpGate_stage == STAGE_SPECTER1)) {
                key = NAME_warpGate_buzzer_round2;
                sound_play(key);
                return;
            }
        }
        switch (warpGate_stage) {
        case STAGE_BOSS6:
            if (strcmp((const char *)&progress, "boss6") != 0) {
                key = NAME_warpGate_buzzer_boss6;
                sound_play(key);
                return;
            }
            break;
        case STAGE_BOSS4:
            if ((strcmp((const char *)&progress, "boss4") != 0) & (strcmp((const char *)&progress, "round2") != 0)) {
                key = NAME_warpGate_buzzer_boss4;
                sound_play(key);
                return;
            }
            /* fall through */
        case STAGE_BOSS1:
        case STAGE_BOSS2:
        case STAGE_BOSS3:
        case STAGE_BOSS5:
        case STAGE_SPECTER1:
        case STAGE_SPECTER2:
            if (stage_countMonkeys(&warpGate_stages[warpGate_stage], 0) == stage_countCaughtMonkeys(&warpGate_stages[warpGate_stage], 0)) {
                key = NAME_warpGate_buzzer_boss_done;
                sound_play(key);
                return;
            }
            break;
        }

        key.hi = NAME_warpGate_ok.hi;
        key.lo = NAME_warpGate_ok.lo;
        sound_play(key);
        sprintf((char *)&result, "%s_a", (const char *)&warpGate_stages[warpGate_stage]);
        Octaword_fromText(&name, (char *)&result);
        key = name;
        findNewEquipment(&item, &key);
        if (item.gadget) {
            warpGate_newGadget = item.gadget;
            giveNewEquipment(&item);
            warpGate_isGadget = true;
            warpGate_tutorial = item.tutorial;
            StepRunner_change(&warpGate_step, warpGate_beginItem);
        } else if (item.costume) {
            warpGate_newCostume = item.costume;
            if (playerStatus.items.costumeEnergy < 100.0f)
                playerStatus.items.costumeEnergy = 100.0f;
            giveNewEquipment(&item);
            warpGate_tutorial = item.tutorial;
            warpGate_isGadget = false;
            StepRunner_change(&warpGate_step, warpGate_beginItem);
        } else {
            warpGate_startsTimeAttack = false;
            warpGate_startsFreePlay = false;
            StepRunner_change(&warpGate_step, warpGate_enterStage);
            name.lo = 0;
            name.hi = name.lo;
            warpGate_tutorial = name;
        }
    } else if (MenuKeys_get(menuKeys, 0) == MENU_START) {
        NamedValues *values = getGameValues();
        result.hi = NAME_warpGate_stage_progress_time_attack.hi;
        result.lo = NAME_warpGate_stage_progress_time_attack.lo;
        readName(&key, values, &result);
        name = key;
        const char *text = (const char *)&name;
        if ((strcmp(text, "round2") == 0) & (warpGate_stage == STAGE_SPECTER2) &
            (stage_countCaughtMonkeys(&warpGate_stages[STAGE_SPECTER2], 0) == 0)) {
            goto refresh;
        }
        if ((strcmp(text, "round2") == 0) | (warpGate_stage != warpGate_newestStage)) {
            warpGate_startsTimeAttack = true;
            warpGate_startsFreePlay = false;
            StepRunner_change(&warpGate_step, warpGate_enterStage);
            key = NAME_warpGate_ok_time_attack;
            sound_play(key);
            key.lo = 0;
            key.hi = 0;
            warpGate_tutorial = key;
        }
    } else if (MenuKeys_get(menuKeys, 0) == MENU_SELECT) {
        NamedValues *values = getGameValues();
        result = NAME_warpGate_stage_progress_free_play;
        readName(&key, values, &result);
        name = key;
        if (stage_countMonkeys(&warpGate_stages[warpGate_stage], 0) == stage_countCaughtMonkeys(&warpGate_stages[warpGate_stage], 0) &&
            strcmp((const char *)&name, "round2") == 0) {
            warpGate_startsFreePlay = true;
            warpGate_startsTimeAttack = false;
            StepRunner_change(&warpGate_step, warpGate_enterStage);
            key = NAME_warpGate_ok_free_play;
            sound_play(key);
            key.lo = 0;
            key.hi = 0;
            warpGate_tutorial = key;
        }
    } else if (MenuKeys_get(menuKeys, 0) == MENU_CANCEL) {
        name = NAME_warpGate_cancel;
        sound_play(name);
        NamedValues *values = getGameValues();
        name = NAME_warpGate_next_stage_choice;
        Variables_setText(values, &name, &warpGate_stages[warpGate_stage].name);
        StepRunner_change(&warpGate_step, warpGate_leave);
    } else {
        /* matching device: one value for both directions. */
        bool changed = true;
        if (MenuKeys_get(menuKeys, 4) == MENU_LEFT) {
            if (isDemo())
                return;
            if (warpGate_stage != 0) {
                changeStage(name, &NAME_warpGate_cursor_left, -1, changed);
                sound_play(name);
            }
        } else if (MenuKeys_get(menuKeys, 4) == MENU_RIGHT) {
            if (isDemo())
                return;
            if (warpGate_stage < warpGate_newestStage) {
                changeStage(name, &NAME_warpGate_cursor_right, 1, changed);
                sound_play(name);
            }
        }
    }
refresh:
    if (warpGate_stageChanged) {
        StageClearMark *mark = warpGate_clearMark;
        mark->slides[0] = 0.30f;
        mark->slides[1] = 0.34f;
        mark->slides[2] = 0.38f;
        MonkeyCount *count = warpGate_monkeyCount;
        for (int i = 0; i < 6; ++i) {
            /* matching device: the address is the sum of the start and the bytes, in this order. */
            asm("" : "+r"(i));
            *(f32 *)((u32)count->slides + (i << 2)) = i * 0.10f + 0.54f;
        }
        count->isSpecter = false;
        warpGate_stageTitle->closed = 1.0f;
        warpGate_arrows->frame = 0.0f;
        BestTime *time = warpGate_bestTime;
        for (int i = 0; i < 10; ++i)
            time->slides[i] = i * 0.10f + 0.70f;
        time->frames = 0;
        time->unknown_04 = 1.0f;
        time->opacity = 1.0f;
        warpGate_stageChanged = false;
    }
}

/* The first step: the story scene of the first visit, once in a saved game. The displays of the stage fade out. */
void warpGate_approach()
{
    UiStep *step = &warpGate_step;
    if (!step->isStarted) {
        f32 opacity = 0.0f;
        f32 speed = 0.08f;
        ApproachDemo *demo = (ApproachDemo *)_Znwj(4);
        StationCommentSlot_construct(demo);
        warpGate_approachDemo = demo;
        StationCommentSlot_startIfNew(demo, "approach_warpgate");
        StatusEnergy_fadeTo(D_006A3318, opacity, speed);
        GadgetButtons_fadeTo(gadgetButtons_instance, opacity, speed);
        step->isStarted = true;
    }
    if (StationCommentSlot_isRunning(warpGate_approachDemo)) {
        StationCommentSlot_update(warpGate_approachDemo);
    } else {
        ApproachDemo *demo = warpGate_approachDemo;
        warpGate_isApproaching = false;
        if (demo) {
            StationCommentSlot_destruct(demo);
            _ZdlPv(demo);
        }
        StepRunner_change(step, warpGate_choose);
    }
}

/* warpGate_createScreen and warpGate_initStatics stand here: gadget_buttons/no_schedule/warpGate_createScreen.cpp and
 * gadget_buttons/warpGate_initStatics.cpp. */

enum { ALL_PRIORITIES = 0xFFFF };

/* Runs at the start of the program: it makes the static objects of this file. */
void warpGate_constructStatics()
{
    warpGate_initStatics(1, ALL_PRIORITIES);
}

/* Runs at the end of the program. */
void warpGate_destructStatics()
{
    warpGate_initStatics(0, ALL_PRIORITIES);
}
}

/* ---- The parts of the screen of the warp gate ------------------------------------------------------------------------- */

enum {
    DIGIT_DASH = 10,                /* the picture behind the digits */
    CUPS = 3
};

/* The number of a stage with one opponent whose fight comes next in the story: there is no result to show yet. */
static inline bool isNext(s32 stage)
{
    return (warpGate_stage == stage) & (warpGate_newestStage == stage);
}

extern "C" {
/* "stage_progress", once for each place that uses it */
extern const simd::Octaword NAME_stageClearMark_stage_progress_specter1, NAME_stageClearMark_stage_progress;
extern const simd::Octaword NAME_stageRow_stage_progress, NAME_stageRow_stage_progress_all_caught;
extern const simd::Octaword NAME_monkeyCount_stage_progress, NAME_bestTime_stage_progress, NAME_stageModeHelp_stage_progress;
extern const void *WarpGateCamera_vtable[];
s32 timeAttack_getBestTime(const StageNames *);                  /* the best time in hundredths of a second, 0 without one */
s32 timeAttack_getMedal(const StageNames *, s32 time);        /* 0 gold, 1 silver, 2 bronze (probably), 3 none */
void Camera_construct_base(WarpGateCamera *, const simd::Octaword &name);       /* constructor of the entity of a camera (probably) */

/* Every frame: the mark of a stage. Picture 0: some monkeys are caught, or all; 1: all, after the end of the story. Without a
 * caught monkey, and for the stage that is next in the story, there is no mark. Its three parts slide in. */
void StageClearMark_draw(StageClearMark *self)
{
    if (isNext(STAGE_BOSS6))
        return;
#ifndef VERSION_SCPS_15096
    if (isNext(STAGE_TOMO))
        return;
    if (isNext(STAGE_SPACE))
        return;
#endif
    if (warpGate_stage == STAGE_SPECTER1) {
        simd::Octaword reached;
        reached = nameValue(getGameValues(), NAME_stageClearMark_stage_progress_specter1);
        if (strcmp((const char *)&reached, "round2") != 0)
            return;
    }

    simd::Octaword progress;
    progress = nameValue(getGameValues(), NAME_stageClearMark_stage_progress);
    Layout_setFlags(self->layout, SPRITE_ONCE);
    Layout_setFrame(self->layout, self->frame);
    f32 picture;
    if (stage_countMonkeys(&warpGate_stages[warpGate_stage], 0) == stage_countCaughtMonkeys(&warpGate_stages[warpGate_stage], 0)) {
        s32 difference = strcmp((const char *)&progress, "round2");
        /* matching device: the 0 is loaded after the call. */
        asm("" ::: "$f20");
        picture = difference != 0 ? 0.0f : 1.0f;
    } else if (!stage_countCaughtMonkeys(&warpGate_stages[warpGate_stage], 0) ||
               strcmp((const char *)&progress, (const char *)&warpGate_stages[warpGate_stage].progress) == 0) {
        Layout_clearFlags(self->layout, SPRITE_SHOWN);
        goto advance;
    } else {
        picture = 0.0f;
    }
    Layout_setPictureTextureFrame(self->layout, 0, picture);
    Layout_setPictureTextureFrame(self->layout, 1, picture);
    Layout_setPictureTextureFrame(self->layout, 2, picture);

advance:
    if (self->lastFrame <= self->frame)
        self->frame -= self->lastFrame;
    else
        self->frame += 1.0f;
    for (s32 i = 0; i < 3; ++i) {
        f32 *slides = self->slides;
        Layout_setPictureOffset(self->layout, i, slides[i], -(slides[i] * 0.23f));
        slides[i] *= i * 0.04f + 0.82f;
    }
}

/* Every frame: moves the row so that the chosen stage comes to its place, by a sixth of the rest of the way, or at once. The
 * pictures are 0.078 apart. */
void StageRow_scroll(StageRow *self, u8 atOnce)
{
    f32 target = (f32)warpGate_stage * 0.078f;
    self->scrollTarget = target;
    if (atOnce) {
        self->scroll = target;
    } else if (self->scroll < target) {
        self->scroll = self->scroll + (target - self->scroll) * (1.0f / 6.0f);
    } else if (target < self->scroll) {
        self->scroll = self->scroll - (self->scroll - target) * (1.0f / 6.0f);
    }
    Layout_setOffset(self->layout, -self->scroll, 0.0f);
}

}

/* matching device: with a constructor for copies the compiler puts the name behind the result on the stack. */
struct CopiedName : simd::Octaword {
    CopiedName(const simd::Octaword &from) { lo = from.lo; hi = from.hi; }
    CopiedName(const CopiedName &from) { lo = from.lo; hi = from.hi; }
};

static inline simd::Octaword stageValue(NamedValues *values, CopiedName name)
{
    return Variables_getText(values, name);
}

extern "C" {
/* Every frame: draws the row. The chosen stage is larger, brighter, in front of the others and has a light. The base below the
 * picture shows the state: hidden: nothing is caught, some are caught in the newest stage, or an opponent is not beaten yet; 1 some
 * or all monkeys are caught; 2 all, after the end of the story. For a beaten opponent it keeps the picture of its animation, and
 * "boss4" has a case of its own. Stages that the player has not reached are hidden; in the demo version all but the chosen one. */
void StageRow_draw(StageRow *self, f32 opacity)
{
    simd::Octaword progress;
    s32 i;

    Layout_setFlags(self->layout, SPRITE_ONCE);
    Layout_setOpacity(self->layout, opacity, 0);
    if (self->chosen != warpGate_stage) {
        f32 *sizes = self->sizes;
        sizes[warpGate_stage] = 2.0f;
    }
    self->chosen = warpGate_stage;
    progress = stageValue(getGameValues(), NAME_stageRow_stage_progress);
    for (i = 0; i < STAGES; i++) {
        if (i == warpGate_stage) {
            self->row()->shrink(i, 0.08f, 1.2f);
            Layout_setPicturePriority(self->layout, self->parts[ROW_BASE][i], 1);
            Layout_setPicturePriority(self->layout, self->parts[ROW_PICTURE][i], 2);
            Layout_setPicturePriority(self->layout, self->parts[ROW_LIGHT][i], 3);
        } else {
            self->row()->shrink(i, 0.32f, 1.0f);
            Layout_setPicturePriority(self->layout, self->parts[ROW_BASE][i], 4);
            Layout_setPicturePriority(self->layout, self->parts[ROW_PICTURE][i], 5);
            Layout_setPicturePriority(self->layout, self->parts[ROW_LIGHT][i], 6);
        }
        {
            f32 brightness = 1.0f - (1.2f - self->row()->size(i));
            Layout_setPictureColor(self->layout, self->parts[ROW_PICTURE][i], 1, brightness, brightness, brightness);
        }
        Layout_setPictureScale(self->layout, self->parts[ROW_BASE][i], self->row()->size(i), self->row()->size(i));
        Layout_setPictureScale(self->layout, self->parts[ROW_PICTURE][i], self->row()->size(i), self->row()->size(i));
        if (warpGate_newestStage < i) {
            Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][i], SPRITE_SHOWN);
            Layout_clearPictureFlags(self->layout, self->parts[ROW_PICTURE][i], SPRITE_SHOWN);
            Layout_clearPictureFlags(self->layout, self->parts[ROW_LIGHT][i], SPRITE_SHOWN);
        } else {
            if (isDemo() && i != warpGate_stage) {
                Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][i], SPRITE_SHOWN);
                Layout_clearPictureFlags(self->layout, self->parts[ROW_PICTURE][i], SPRITE_SHOWN);
                Layout_clearPictureFlags(self->layout, self->parts[ROW_LIGHT][i], SPRITE_SHOWN);
            }
            Layout_setPictureFrame(self->layout, self->parts[ROW_BASE][i], self->row()->frames[i]);
            Layout_setPictureFrame(self->layout, self->parts[ROW_PICTURE][i], self->row()->frames[i]);
            Layout_setPictureFrame(self->layout, self->parts[ROW_LIGHT][i], self->row()->frames[i]);
            if (warpGate_stage == i) {
                Layout_setPictureOpacity(self->layout, self->parts[ROW_LIGHT][i], 0,
                              (1.0f - self->row()->frames[i] / (self->lastFrame - 1.0f)) * opacity * 0.4f);
            } else {
                Layout_clearPictureFlags(self->layout, self->parts[ROW_LIGHT][i], SPRITE_SHOWN);
            }
            self->row()->nextFrame(i, self->lastFrame - 1.0f);
            if (i == STAGE_BOSS6) {
                if (warpGate_newestStage < STAGE_BOSS6 + 1)
                    Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][STAGE_BOSS6], SPRITE_SHOWN);
            } else if (i == STAGE_SPECTER1) {
                if (strcmp((const char *)&progress, "round2") != 0)
                    Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][STAGE_SPECTER1], SPRITE_SHOWN);
            } else if ((i == STAGE_BOSS4) & (strcmp((const char *)&progress, "round2") != 0)) {
                if (strcmp((const char *)&progress, "boss4") == 0)
                    Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][i], SPRITE_SHOWN);
            } else {
                StageNames *stage = &warpGate_stages[i];
                if (stage_countMonkeys(stage, 0) == stage_countCaughtMonkeys(stage, 0)) {
                    s32 picture = 1;
                    progress = stageValue(getGameValues(), NAME_stageRow_stage_progress_all_caught);
                    if (strcmp((const char *)&progress, "round2") == 0)
                        picture = 2;
                    switch (i) {
                    case STAGE_BOSS1: case STAGE_BOSS2: case STAGE_BOSS3: case STAGE_BOSS4:
                    case STAGE_BOSS5: case STAGE_BOSS6: case STAGE_SPECTER1: case STAGE_SPECTER2:
                        break;
                    default:
                        Layout_setPictureTextureFrame(self->layout, self->parts[ROW_BASE][i], (f32)picture);
                        break;
                    }
                } else if (stage_countCaughtMonkeys(stage, 0) != 0) {
                    /* matching device: each fight has its own case, which the compiler joins again in its own order. */
                    switch (i) {
                    case STAGE_BOSS1:
                        Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][i], SPRITE_SHOWN);
                        break;
                    case STAGE_BOSS2:
                        Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][i], SPRITE_SHOWN);
                        break;
                    case STAGE_BOSS3:
                        Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][i], SPRITE_SHOWN);
                        break;
                    case STAGE_BOSS4:
                        Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][i], SPRITE_SHOWN);
                        break;
                    case STAGE_BOSS5:
                        Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][i], SPRITE_SHOWN);
                        break;
                    case STAGE_BOSS6:
                        Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][i], SPRITE_SHOWN);
                        break;
                    case STAGE_SPECTER1:
                        Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][i], SPRITE_SHOWN);
                        break;
                    case STAGE_SPECTER2:
                        Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][i], SPRITE_SHOWN);
                        break;
                    default:
                        Layout_setPictureTextureFrame(self->layout, self->parts[ROW_BASE][i], 1.0f);
                        break;
                    }
                    if (warpGate_newestStage == i)
                        Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][i], SPRITE_SHOWN);
                } else {
                    Layout_clearPictureFlags(self->layout, self->parts[ROW_BASE][i], SPRITE_SHOWN);
                }
            }
        }
    }
}

/* Every frame: sets the numbers of the caught monkeys and of all monkeys. Where the player fights with Specter alone, his head
 * stands there and the number is 1. Nothing is drawn for boss6. */
void MonkeyCount_draw(MonkeyCount *self)
{
    self->isSpecter = false;
    s32 all = stage_countMonkeys(&warpGate_stages[warpGate_stage], 0);
    s32 caught = stage_countCaughtMonkeys(&warpGate_stages[warpGate_stage], 0);
    if (warpGate_stage == STAGE_BOSS6)
        return;
    if (isNext(STAGE_TOMO)) {
        self->isSpecter = true;
        all = 1;
        caught = 0;
    }
    if (isNext(STAGE_SPACE)) {
        all = 1;
        caught = 0;
        self->isSpecter = true;
    }
    if (warpGate_stage == STAGE_SPECTER1) {
        simd::Octaword progress;
        progress = nameValue(getGameValues(), NAME_monkeyCount_stage_progress);
        all = 1;
        caught = strcmp((const char *)&progress, "round2") == 0;
        self->isSpecter = true;
    }
    if (warpGate_stage == STAGE_SPECTER2)
        self->isSpecter = true;

    Layout_setFlags(self->layout, SPRITE_ONCE);
    Layout_clearPictureFlags(self->layout, self->caught100, SPRITE_SHOWN);
    Layout_clearPictureFlags(self->layout, self->all100, SPRITE_SHOWN);
    if (self->isSpecter)
        Layout_clearPictureFlags(self->layout, self->monkey, SPRITE_SHOWN);
    else
        Layout_clearPictureFlags(self->layout, self->specter, SPRITE_SHOWN);
    Layout_setFrame(self->layout, self->frame);

    if (caught / 10 == 0)
        Layout_clearPictureFlags(self->layout, self->caught10, SPRITE_SHOWN);
    else
        Layout_setPictureTextureFrame(self->layout, self->caught10, caught / 10);
    Layout_setPictureTextureFrame(self->layout, self->caught1, caught % 10);
    if (all / 10 == 0)
        Layout_clearPictureFlags(self->layout, self->all10, SPRITE_SHOWN);
    else
        Layout_setPictureTextureFrame(self->layout, self->all10, all / 10);
    Layout_setPictureTextureFrame(self->layout, self->all1, all % 10);
}

/* Every frame: the six parts slide in from the right, one after the other. The head of Specter moves as the one of the monkey. */
void MonkeyCount_slideIn(MonkeyCount *self)
{
    if (self->lastFrame <= self->frame)
        self->frame = 0.0f;
    else
        self->frame += 1.0f;
    for (s32 i = 0; i < 6; i++) {
        if (i == 0) {
            if (self->isSpecter)
                Layout_setPictureOffset(self->layout, self->specter, self->slides[0], 0.0f);
        }
        /* matching device: both addresses are made from the number of bytes, in this order of the sums. */
        u32 offset = i * sizeof(f32);
        f32 *slide = (f32 *)(offset + (u32)self->slides);
        const MonkeyCount *row = (const MonkeyCount *)((u32)self + offset);
        Layout_setPictureOffset(self->layout, row->monkey, *slide, 0.0f);
        *slide *= i * 0.006f + 0.86f;
    }
}

/* Every frame: the best time in minutes, seconds and tenths, and the cup for it. Without a time there are dashes (picture 10).
 * It is shown for the stages that can be started for a time attack. */
void BestTime_draw(BestTime *self)
{
    simd::Octaword progress;
    progress = nameValue(getGameValues(), NAME_bestTime_stage_progress);
    const char *text = (const char *)&progress;
    if ((strcmp(text, "round2") == 0) & (warpGate_stage == STAGE_SPECTER2) &
        (stage_countCaughtMonkeys(&warpGate_stages[STAGE_SPECTER2], 0) == 0))
        return;
    if ((warpGate_stage == STAGE_BOSS6) & (strcmp(text, "boss6") == 0))
        return;
#ifndef VERSION_SCPS_15096
    if (isNext(STAGE_TOMO))
        return;
    if (isNext(STAGE_SPACE))
        return;
#endif

    if (stage_countMonkeys(&warpGate_stages[warpGate_stage], 0) == stage_countCaughtMonkeys(&warpGate_stages[warpGate_stage], 0)) {
        strcmp(text, "round2");         /* the answer is not used */
        goto show;
    }
    if ((strcmp(text, "round2") == 0) | (warpGate_stage != warpGate_newestStage)) {
        s32 time, seconds, minutes, cup;
        const StageNames *stages;
show:
        stages = warpGate_stages;
        time = timeAttack_getBestTime(&stages[warpGate_stage]);
        Layout_setFlags(self->layout, SPRITE_ONCE);
        Layout_clearPictureFlags(self->layout, self->cross, SPRITE_SHOWN);
        if (time == 0) {
            Layout_setPictureTextureFrame(self->layout, self->tenths, DIGIT_DASH);
            Layout_setPictureTextureFrame(self->layout, self->seconds1, DIGIT_DASH);
            Layout_setPictureTextureFrame(self->layout, self->seconds10, DIGIT_DASH);
            Layout_setPictureTextureFrame(self->layout, self->minutes1, DIGIT_DASH);
            Layout_setPictureTextureFrame(self->layout, self->minutes10, DIGIT_DASH);
            goto noCup;
        }
        Layout_setPictureTextureFrame(self->layout, self->tenths, time % 100 / 10);
        seconds = time / 100 % 60;
        Layout_setPictureTextureFrame(self->layout, self->seconds1, seconds % 10);
        Layout_setPictureTextureFrame(self->layout, self->seconds10, seconds / 10);
        minutes = time / 6000 % 60;
        Layout_setPictureTextureFrame(self->layout, self->minutes1, minutes % 10);
        Layout_setPictureTextureFrame(self->layout, self->minutes10, minutes / 10);
        cup = timeAttack_getMedal(&stages[warpGate_stage], time);
        if (cup < CUPS) {
            Layout_setPictureTextureFrame(self->layout, self->cup, cup);
        } else {
noCup:
            Layout_clearPictureFlags(self->layout, self->cup, SPRITE_SHOWN);
        }
        Layout_setOpacity(self->layout, self->opacity, 0);
    }
}

/* Every frame: the ten parts slide in from the left. After 210 frames the time fades out; then the help comes. */
void BestTime_slideIn(BestTime *self)
{
    for (s32 i = 0; i < 10; i++) {
        /* matching device: both addresses are made from the number of bytes, in this order of the sums. */
        u32 offset = i * sizeof(f32);
        BestTime *row = (BestTime *)(offset + (u32)self);
        asm("" : "+r"(row));
        Layout_setPictureOffset(self->layout, ((const BestTime *)((u32)self + offset))->best, -row->slides[0], 0.0f);
        row->slides[0] *= i * 0.006f + 0.86f;
    }
    if (self->frames >= BestTime::SHOWN) {
        self->opacity -= 0.08f;
        if (self->opacity <= 0.0f)
            self->opacity = 0.0f;
    } else {
        self->frames++;
    }
}
}

/* The larger of two numbers. */
static inline f32 larger(f32 a, f32 b)
{
    f32 result;
    /* matching device: the instruction max.s. */
    asm("max.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

extern "C" {
/* Every frame: places the help. It comes in from the right when the best time fades out, after 210 frames. The flashes
 * at 90 and 120 frames after the choice of the stage are over by then. */
void StageModeHelp_place(StageModeHelp *self, f32 opacity)
{
    Layout_setOpacity(self->layout, opacity, 0);
    s32 frames = warpGate_bestTime->frames;
    f32 shown = 1.0f - warpGate_bestTime->opacity;
    if (frames == 90 || frames == 120)
        self->flash = 2.0f;
    f32 flash = self->flash;
    f32 next = 1.0f;
    if (!(flash <= next))
        next = flash - 0.16f;
    self->flash = next;
    /* matching device: volatile: the number is read again. */
    f32 size = larger((*(volatile f32 *)&self->flash - 1.0f) * 0.2f + 1.0f, 1.0f);
    Layout_setPictureScale(self->layout, self->timeAttackName, size, size);
    Layout_setPictureScale(self->layout, self->start, size, size);
    Layout_setPictureScale(self->layout, self->freePlayName, size, size);
    Layout_setPictureScale(self->layout, self->select, size, size);
    Layout_setPictureColor(self->layout, self->timeAttackBase, 1, self->flash, self->flash, self->flash);
    Layout_setPictureColor(self->layout, self->timeAttackName, 1, self->flash, self->flash, self->flash);
    Layout_setPictureColor(self->layout, self->start, 1, self->flash, self->flash, self->flash);
    Layout_setPictureColor(self->layout, self->freePlayBase, 1, self->flash, self->flash, self->flash);
    Layout_setPictureColor(self->layout, self->freePlayName, 1, self->flash, self->flash, self->flash);
    Layout_setPictureColor(self->layout, self->select, 1, self->flash, self->flash, self->flash);
    f32 x = shown * -0.42f;
    Layout_setPictureOffset(self->layout, self->timeAttackBase, x, (1.0f - self->height) * 0.06f);
    Layout_setPictureOffset(self->layout, self->timeAttackName, x, (1.0f - self->height) * 0.06f);
    Layout_setPictureOffset(self->layout, self->start, x, (1.0f - self->height) * 0.06f);
    Layout_setPictureOffset(self->layout, self->freePlayBase, x, (1.0f - self->height) * 0.06f);
    Layout_setPictureOffset(self->layout, self->freePlayName, x, (1.0f - self->height) * 0.06f);
    Layout_setPictureOffset(self->layout, self->select, x, (1.0f - self->height) * 0.06f);
}

/* Every frame: shows which of the two buttons works for the chosen stage. The conditions are those of choose. With free play
 * the time attack moves up to make room. */
void StageModeHelp_draw(StageModeHelp *self)
{
    Layout_setFlags(self->layout, SPRITE_ONCE);
    Layout_clearPictureFlags(self->layout, self->freePlayNg, SPRITE_ONCE);
    Layout_clearPictureFlags(self->layout, self->timeAttackNg, SPRITE_ONCE);
    simd::Octaword progress;
    progress = nameValue(getGameValues(), NAME_stageModeHelp_stage_progress);
    const char *text = (const char *)&progress;
    if ((strcmp(text, "round2") == 0) & (warpGate_stage == STAGE_SPECTER2) &
        (stage_countCaughtMonkeys(&warpGate_stages[STAGE_SPECTER2], 0) == 0))
        goto none;
    if ((warpGate_stage == STAGE_BOSS6) & (strcmp(text, "boss6") == 0))
        goto none;
#ifndef VERSION_SCPS_15096
    if (isNext(STAGE_TOMO))
        goto none;
    if (isNext(STAGE_SPACE))
        goto none;
#endif

    if (stage_countMonkeys(&warpGate_stages[warpGate_stage], 0) == stage_countCaughtMonkeys(&warpGate_stages[warpGate_stage], 0)) {
        if (strcmp(text, "round2"))
            goto noFreePlay;
    } else if ((strcmp(text, "round2") == 0) | (warpGate_stage != warpGate_newestStage)) {
noFreePlay:
        Layout_clearPictureFlags(self->layout, self->freePlayBase, SPRITE_ONCE);
        Layout_clearPictureFlags(self->layout, self->freePlayName, SPRITE_ONCE);
        Layout_clearPictureFlags(self->layout, self->select, SPRITE_ONCE);
    } else {
none:
        Layout_clearPictureFlags(self->layout, self->timeAttackBase, SPRITE_ONCE);
        Layout_clearPictureFlags(self->layout, self->timeAttackName, SPRITE_ONCE);
        Layout_clearPictureFlags(self->layout, self->start, SPRITE_ONCE);
        goto noFreePlay;
    }

    if (strcmp(text, "round2") == 0) {
        if (stage_countMonkeys(&warpGate_stages[warpGate_stage], 0) == stage_countCaughtMonkeys(&warpGate_stages[warpGate_stage], 0)) {
            if (self->height >= 1.0f)
                self->height = 1.0f;
            else
                self->height += 0.16f;
        } else {
            if (self->height <= 0.0f)
                self->height = 0.0f;
            else
                self->height -= 0.16f;
        }
    } else {
        self->height = 0.0f;
    }
}

/* Every frame: the arrows, each only where there is a stage on its side. The demo version has none. */
void StageArrows_draw(StageArrows *self)
{
    if (!isDemo()) {
        Layout_setFlags(self->layout, SPRITE_ONCE);
        Layout_setFrame(self->layout, self->frame);
        if (warpGate_stage == 0) {
            Layout_clearPictureFlags(self->layout, self->left[0], SPRITE_SHOWN);
            Layout_clearPictureFlags(self->layout, self->left[1], SPRITE_SHOWN);
        }
        if (warpGate_stage == warpGate_newestStage) {
            Layout_clearPictureFlags(self->layout, self->right[0], SPRITE_SHOWN);
            Layout_clearPictureFlags(self->layout, self->right[1], SPRITE_SHOWN);
        }
    }
}

/* The camera of the screen. Where it goes is in WarpGateScreen_updateCamera (tables/table_base). */
void WarpGateCamera_construct(WarpGateCamera *self, const simd::Octaword *name)
{
    simd::Octaword copy = *name;
    Camera_construct_base(self, copy);
    *(const void ***)self = WarpGateCamera_vtable;
}
}
