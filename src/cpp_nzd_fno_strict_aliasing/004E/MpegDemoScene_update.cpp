/* matching device: -fno-strict-aliasing orders the guard and member stores; the division is unchecked. */
#include "demo_disc.h"
#include "mpeg2_stream.h"
#include "name_compare.h"

typedef int Words __attribute__((vector_size(16)));
typedef signed char Bytes __attribute__((vector_size(16)));
typedef long Pairs __attribute__((mode(V2DI)));

struct Name { u128 lo, hi; };

static inline bool hasPrefix(u128 value, u128 pattern)
{
    u128 mask;
    /* matching device: expand the nonzero bytes of the pattern into a mask. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(pattern));
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask));
    value = (u128)__builtin_mips5900_pand((Pairs)value, (Pairs)mask);
    /* matching device: compare in the original pattern register. */
    asm("pceqw %0,%1,%0" : "+r"(pattern) : "r"(value));
    s32 same;
    /* matching device: reduce the four equal-word flags to a single bit. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(pattern));
    return same;
}

/* matching device: pack lane pairs with ppacw. */
static inline Words makeVector(f32 x, f32 y, f32 z, f32 w)
{
    Words xy;
    u128 zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((Words)zw, xy);
}

#ifdef VERSION_SCES_53642
enum { ClipCount = 33 };
#elif defined(VERSION_SCPS_15096)
enum { ClipCount = 23 };
#else
enum { ClipCount = 32 };
#endif

/* One entry of the movie table. */
struct Clip {
    const char *name;
    s32 width, height;
    bool interlaced, hasOverlay, isTall;
    f32 delay;
};

struct Overlay;
struct Credits;
extern "C" {
void Subtitles_setShown(Overlay *, s32);
void Credits_setShown(Credits *, s32);
}
struct Overlay {
    virtual ~Overlay();
    u8 pad4[0x2C];
    Words offset;
    u8 pad40[0x10];
};
struct Credits {
    virtual ~Credits();
    u8 pad4[0x17C];
#ifndef VERSION_SCPS_15096
    u8 shown, pad181[15]; /* not in the Japanese version */
#endif
};

/* Partial layout: a full-screen movie, its overlay and its title texture. */
struct Screen {
    u8 pad0[0x10];
    Name key;
    u8 pad30[2];
    u8 isTitle, isGroup, isPair;
    u8 pad35[3];
    u8 label[0xB8];
    s32 handle, state;
    u8 padF8[8];
    u64 last, total;
    s32 clip;
#ifndef VERSION_SCPS_15096
    u8 interlaced; /* not in the Japanese version */
#endif
    u8 isWide, isTall, unk117;
    f32 delay;
    Overlay *overlay;
    Credits *credits;

    bool matches(const Name &b) const
    {
        bool same = false;
        if (sameName(key.lo, b.lo))
            same = sameName(key.hi, b.hi);
        return same;
    }

    void close()
    {
#ifdef VERSION_SCPS_15096
        delete overlay;
        overlay = 0;
        delete credits;
        credits = 0;
#else
        if (overlay)
            Subtitles_setShown(overlay, 0);
        if (credits)
            Credits_setShown(credits, 0);
#endif
        state++;
    }

    /* matching device: the memory inputs keep each half's store behind the operation that reads the slot, so the
     * upper half is stored in the branch delay slot. Forced inline because of its size. */
    inline __attribute__((always_inline)) s32 compareCopied(Name &slot, u128 left, u128 lo, u128 hi) const
    {
        Words mask = __builtin_mips5900_pceqw((Words)left, (Words)lo);
        s128 packed;
        asm("ppach %0,$0,%1" : "=r"(packed) : "r"(mask), "m"(slot.lo));
        slot.lo = lo;
        s32 same;
        asm("move %0,$0" : "=r"(same) : "r"(packed), "m"(slot.lo));
        u64 inverted;
        asm("nor %0,$0,%1" : "=r"(inverted) : "r"((u64)packed), "r"(same));
        s32 low;
        asm("sltiu %0,%1,1" : "=r"(low) : "r"(inverted), "m"(slot.hi));
        slot.hi = hi;
        if (low)
            same = sameName(key.hi, hi) != 0;
        return same;
    }
    bool matchesCopied(Name &slot, const Name &b) const { return (u8)compareCopied(slot, key.lo, b.lo, b.hi); }
    /* matching device: invert the flag without narrowing it first. */
    bool differsCopied(Name &slot, const Name &b) const { return compareCopied(slot, key.lo, b.lo, b.hi) ^ 1; }
    /* matching device: the same, with the result cleared before the comparison. */
    inline __attribute__((always_inline)) bool matchesHeld(Name &slot, const Name &b) const
    {
        bool same = false;
        u128 lo = b.lo;
        u128 hi = b.hi;
        Words mask = __builtin_mips5900_pceqw((Words)key.lo, (Words)lo);
        s128 packed;
        asm("ppach %0,$0,%1" : "=r"(packed) : "r"(mask), "m"(slot.lo));
        u64 bits = packed;
        slot.lo = lo;
        u64 inverted;
        asm("nor %0,$0,%1" : "=r"(inverted) : "r"(bits), "m"(slot.lo));
        s32 low;
        asm("sltiu %0,%1,1" : "=r"(low) : "r"(inverted), "m"(slot.hi));
        slot.hi = hi;
        if (low)
            same = sameName(key.hi, hi);
        return same;
    }
};

extern "C" {
extern const Name D_006E37E0, D_006E3800, D_006E3830, D_006E3850, D_006E3870, D_006E3890;
#ifdef VERSION_SCES_53642
extern const Name D_PAL_006E3BD0;
#endif
extern const u128 D_006E3820;
extern const char D_006E38B0[], D_006E38C0[], D_006E38C8[], D_006E38D0[], D_006E38F0[], D_006E38F8[];
extern const Clip D_006ADFC0[];
extern s8 D_0072C7D0;
extern u8 D_00771B88[];
extern s32 D_00771BB8;
extern char FileControl_default_vtable[];
extern bool language_isEuropean;
extern s32 language_current, game_tvSystem;
extern u32 D_006496FC;
extern f32 game_pictureTime;
int snprintf(char *, unsigned int, const char *, ...);
void mpegDemo_destroyMovie();
void screen_setFlickerFilter(u8);
void Octaword_fromText(Name *, const char *);
const char *language_getCode();
void Credits_construct(Credits *) throw();
void Credits_open(Credits *, const char *, const char *, f32);
void Subtitles_construct(Overlay *) throw();
#ifdef VERSION_SCES_53642
void Subtitles_open(Overlay *, const char *, const char *, s32);
#else
void Subtitles_open(Overlay *, const char *, const char *);
#endif
void screenFade_fromLast(f32);
s32 secondsToFrames(f32);
void sound_play(const Name &);
u64 MovieSystem_getFrameFieldCount();
void demoStreams_advanceAll(s32);
void DemoStream_play(DemoStream *);
void drawTextureInSize(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Subtitles_setTime(Overlay *, f32);
void Credits_setTime(Credits *, f32);
void drawRectangle(s32, s32, s32, s32, s32, s32, s32);
void *getTexDb();
void TexDb_getSize(void *, s32, s32 *, s32 *);
void spriteLayers_draw();
void NamedLayout_draw(void *);
void NamedLayout_advance(void *);
void Mpeg2Stream_close(Mpeg2Stream *);
void *MpegDemoScene_createNext(Screen *);
}

/* Static object that is still loading while its last field is set. */
struct Loader {
    void *vtable;
    s32 unk4, unk8, unkC;
    u8 pad10[0x18];
    s32 unk28;
    u8 unk2C;
    s32 busy;
    Loader() { vtable = FileControl_default_vtable; unk4 = 0; unk8 = 0; unkC = 0; unk28 = 0; unk2C = 0; busy = 0; }
};

static inline Loader &getLoader()
{
    if (!D_0072C7D0) {
        new (D_00771B88) Loader;
        D_0072C7D0 = 1;
    }
    return *(Loader *)D_00771B88;
}

static inline void drawCentered(s32 texture, s32 w, s32 h)
{
    drawTextureInSize(texture, (0x800 - w / 2) << 4, ((0x800 - h / 2) << 4) + 8, w << 4, h << 4, 0x80808080, 0xFFFFFF, 13,
                  1);
}

#ifdef VERSION_SCPS_15096
extern "C" {
extern const Name D_JP_006C10F0; /* "ageing", one more copy of the name D_006E3850 */
void drawTexture(s32, s32, s32, s32, s32, s32, s32);
}

/* An older form: one list of clips for all languages, no interlaced clips, and the movie is copied at its own size
 * when the screen is not wide. */
extern "C" void *MpegDemoScene_update(Screen *self)
{
    Name slot, name;
    char path[256];
    Mpeg2Stream &movie = getMovie<mpegDemo_destroyMovie>();
    Mpeg2Stream &picture = movie;
    if (self->state == 0) {
        screen_setFlickerFilter(self->isPair);
        getLoader();
        if (D_00771BB8)
            return 0;
        if (self->differsCopied(slot, D_006E37E0)) {
            self->clip = 0;
            for (s32 i = 0; i < ClipCount; ++i) {
                Octaword_fromText(&name, D_006ADFC0[i].name);
                if (self->matches(name)) {
                    self->clip = i;
                    break;
                }
            }
        }
        self->isTall = D_006ADFC0[self->clip].isTall;
        if (D_006ADFC0[self->clip].hasOverlay) {
            if (self->isPair) {
                Credits *credits = (Credits *)::operator new(sizeof(Credits));
                Credits_construct(credits);
                self->credits = credits;
                Credits_open(credits, D_006E38B0, D_006E38C0, 120.0f);
            } else {
                Overlay *overlay = (Overlay *)::operator new(sizeof(Overlay));
                Subtitles_construct(overlay);
                self->overlay = overlay;
                Subtitles_open(overlay, D_006E38F8, D_006ADFC0[self->clip].name);
                self->overlay->offset = makeVector(0.5f, 0.795f, 0.0f, 0.0f);
            }
        }
        snprintf(path, sizeof(path), D_006E38D0, language_getCode(), D_006ADFC0[self->clip].name);
        getMovie<mpegDemo_destroyMovie>().initialize(path, D_006ADFC0[self->clip].width, D_006ADFC0[self->clip].height,
                              D_006ADFC0[self->clip].interlaced);
        getMovie<mpegDemo_destroyMovie>().raw8 = 1;
        screenFade_fromLast(0.1f);
        if (self->matchesHeld(name, D_006E3850)) {
            if (++self->clip >= ClipCount)
                self->clip = 0;
        }
        self->state++;
        self->delay = D_006ADFC0[self->clip].delay;
        return 0;
    }
    if (self->state == 1) {
        self->delay -= game_pictureTime;
        if (self->delay < 0.0f)
            self->state = 2;
        return 0;
    }
    if (self->state == 2) {
        bool skip = (D_006496FC & 2) && self->total > secondsToFrames(1.5f);
        if (skip) {
            if (self->isTitle)
                sound_play(name = D_006E3870);
        }
        /* Both branches have the same code. The compiler merges them, only the copy of the name stays. */
        if (self->matches(name = D_JP_006C10F0)) {
            if (skip || movie.stream.isEnded()) {
                self->close();
                return 0;
            }
        } else {
            if (skip || movie.stream.isEnded()) {
                self->close();
                return 0;
            }
        }
    } else if (self->state == 3) {
        if (self->matchesCopied(name, D_006E3890)) {
            Mpeg2Stream_close(&movie);
            self->state = 0;
            return 0;
        }
        return MpegDemoScene_createNext(self);
    }
    s32 elapsed = 0;
    if (self->last)
        elapsed = MovieSystem_getFrameFieldCount() - self->last;
    self->last = MovieSystem_getFrameFieldCount();
    self->total += elapsed;
    if (elapsed) {
        demoStreams_advanceAll(elapsed);
        if (movie.stream.isReady())
            DemoStream_play(&movie.stream);
    }
    s32 texture = picture.texture;
    if (texture >= 0) {
        s32 width = picture.width;
        s32 height = picture.height;
        if (self->isWide) {
            if (self->isTall)
                height = (s32)(height * 1.306249976f);
            else
                width = width * 3 / 4;
            drawCentered(texture, width, height);
        } else
            drawTexture(texture, (0x800 - width / 2) << 4, (0x800 - height / 2) << 4, 0x80808080, 0xFFFFFF, 13, 0);
        if (self->overlay && movie.stream.time)
            Subtitles_setTime(self->overlay, game_pictureTime * movie.stream.time);
        if (self->credits && movie.stream.time) {
            Credits_setTime(self->credits, game_pictureTime * movie.stream.time);
            s32 x = (0x800 - width / 2) << 4;
            s32 half = height / 2;
            drawRectangle(x, (0x800 - half) << 4, width << 4, -half << 4, 0x80000000, -1, 15);
            drawRectangle(x, (0x800 + half) << 4, width << 4, half << 4, 0x80000000, -1, 15);
        }
    }
    if (self->isGroup) {
        s32 width, height;
        TexDb_getSize(getTexDb(), self->handle, &width, &height);
        s32 x = 0x70;
        if (self->isWide) {
            x = 0x54;
            width = width * 3 / 4;
        }
        drawTextureInSize(self->handle, (0x800 + x) << 4, 0x7400, width << 4, height << 4, 0x80808080, 0xFFFFFF, 13,
                      1);
    }
    spriteLayers_draw();
    NamedLayout_draw(self->label);
    for (s32 i = 0; i < elapsed; ++i)
        NamedLayout_advance(self->label);
    return 0;
}
#else
/* One frame of a film: opens it, waits, plays it with subtitles or credits; START skips it after 1.5 seconds. */
extern "C" void *MpegDemoScene_update(Screen *self)
{
    Name slot, name;
    char path[256];
    Mpeg2Stream &movie = getMovie<mpegDemo_destroyMovie>();
    /* matching device: a second pointer to the movie in s1. */
    register Mpeg2Stream &picture asm("s1") = movie;
    if (self->state == 0) {
        screen_setFlickerFilter(self->isPair);
        getLoader();
        if (D_00771BB8)
            return 0;
        if (self->differsCopied(slot, D_006E37E0)) {
            self->clip = 0;
            for (s32 i = 0; i < ClipCount; ++i) {
                Octaword_fromText(&name, D_006ADFC0[i].name);
                if (self->matches(name)) {
                    self->clip = i;
                    break;
                }
            }
            if (self->matches(name = D_006E3800))
                self->clip = 3;
        }
        if (language_isEuropean && self->clip == 0)
            self->clip = 1;
        if (language_isEuropean && hasPrefix(self->key.lo, D_006E3820))
            self->clip++;
        if (language_current == 14 && self->matchesCopied(name, D_006E3830))
            self->clip++;
#ifdef VERSION_SCES_53642
        if (language_isEuropean && self->matchesCopied(name, D_PAL_006E3BD0)) {
            self->unk117 = 0;
            self->clip += 2;
        }
#endif
        self->isTall = D_006ADFC0[self->clip].isTall;
        self->interlaced = D_006ADFC0[self->clip].interlaced;
        if (D_006ADFC0[self->clip].hasOverlay) {
            if (self->isPair) {
                Credits *credits = (Credits *)::operator new(sizeof(Credits));
                Credits_construct(credits);
                self->credits = credits;
                Credits_open(credits, D_006E38B0, D_006E38C0, 120.0f);
            } else {
                Overlay *overlay = (Overlay *)::operator new(sizeof(Overlay));
                Subtitles_construct(overlay);
                self->overlay = overlay;
#ifdef VERSION_SCES_53642
                Subtitles_open(overlay, D_006E38F8, D_006ADFC0[self->clip].name, 0);
#else
                Subtitles_open(overlay, D_006E38F8, D_006ADFC0[self->clip].name);
#endif
                self->overlay->offset = makeVector(0.5f, 0.795f, 0.0f, 0.0f);
            }
        }
        const char *region = language_isEuropean ? (isDemo() ? D_006E38C8 : D_006E38F0) : language_getCode();
        snprintf(path, sizeof(path), D_006E38D0, region, D_006ADFC0[self->clip].name);
        getMovie<mpegDemo_destroyMovie>().initialize(path, D_006ADFC0[self->clip].width, D_006ADFC0[self->clip].height,
                              D_006ADFC0[self->clip].interlaced);
        getMovie<mpegDemo_destroyMovie>().raw8 = 1;
        screenFade_fromLast(0.1f);
        if (self->matchesHeld(name, D_006E3850)) {
            if (++self->clip >= ClipCount)
                self->clip = 0;
        }
        self->state++;
        self->delay = D_006ADFC0[self->clip].delay;
        return 0;
    }
    if (self->state == 1) {
        self->delay -= game_pictureTime;
        if (self->delay < 0.0f)
            self->state = 2;
        return 0;
    }
    if (self->state == 2) {
        bool skip = (D_006496FC & 2) && self->total > secondsToFrames(1.5f);
        if (skip) {
            if (self->isTitle)
                sound_play(name = D_006E3870);
        } else if (!movie.stream.isEnded())
            goto update;
        self->close();
    } else if (self->state == 3) {
        delete self->overlay;
        self->overlay = 0;
        delete self->credits;
        /* matching device: both lower halves are loaded before the pointer is cleared. */
        u128 left = self->key.lo;
        u128 lo = D_006E3890.lo;
        self->credits = 0;
        if ((u8)self->compareCopied(name, left, lo, D_006E3890.hi)) {
            Mpeg2Stream_close(&movie);
            self->state = 0;
            return 0;
        }
        return MpegDemoScene_createNext(self);
    }
update:
    s32 elapsed = 0;
    if (self->last)
        elapsed = MovieSystem_getFrameFieldCount() - self->last;
    self->last = MovieSystem_getFrameFieldCount();
    self->total += elapsed;
    if (elapsed) {
        demoStreams_advanceAll(elapsed);
        if (movie.stream.isReady())
            DemoStream_play(&movie.stream);
    }
    s32 texture = picture.texture;
    if (texture >= 0) {
        s32 width = picture.width;
        s32 height = picture.height;
        s32 full = width;
#ifdef VERSION_SCES_53642
        /* unk117 is 0 for the movie "rc4" (see above). */
        if (self->unk117 && !self->interlaced && game_tvSystem == 1)
            height = (height << 9) / 448;
#else
        if (!self->interlaced && game_tvSystem == 1)
            height = (height << 9) / 448;
#endif
        /* matching device: keep the unscaled width in a register of its own. */
        asm("" : "+r"(width));
        if (self->isWide) {
            if (self->isTall)
                height = (s32)(height * 1.306249976f);
            else
                width = full * 3 / 4;
            drawCentered(texture, width, height);
        } else
            drawCentered(texture, full, height);
        if (self->overlay && movie.stream.time)
            Subtitles_setTime(self->overlay, game_pictureTime * movie.stream.time);
        if (self->credits && movie.stream.time) {
            Credits_setTime(self->credits, game_pictureTime * movie.stream.time);
            s32 x = (0x800 - width / 2) << 4;
            s32 half = height / 2;
            drawRectangle(x, (0x800 - half) << 4, width << 4, -half << 4, 0x80000000, -1, 15);
            drawRectangle(x, (0x800 + half) << 4, width << 4, half << 4, 0x80000000, -1, 15);
        }
    }
    if (self->isGroup) {
        s32 width, height;
        TexDb_getSize(getTexDb(), self->handle, &width, &height);
        s32 x = 0x70;
        if (self->isWide) {
            x = 0x54;
            width = width * 3 / 4;
        }
        drawTextureInSize(self->handle, (0x800 + x) << 4, 0x7400, width << 4, height << 4, 0x80808080, 0xFFFFFF, 13,
                      1);
    }
    spriteLayers_draw();
    NamedLayout_draw(self->label);
    for (s32 i = 0; i < elapsed; ++i)
        NamedLayout_advance(self->label);
    return 0;
}
#endif
