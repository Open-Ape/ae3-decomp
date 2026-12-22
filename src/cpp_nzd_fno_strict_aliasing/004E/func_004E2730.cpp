/* matching device: -fno-strict-aliasing orders the guard and member stores; the division is unchecked. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
typedef signed char Bytes __attribute__((vector_size(16)));
typedef long Pairs __attribute__((mode(V2DI)));

/* matching device: pack the four word comparisons into one doubleword. */
static inline u64 packedEqual(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    return full;
}

static inline s32 equalHalf(u128 a, u128 b)
{
    u64 bits = packedEqual(a, b);
    s32 result;
    /* matching device: test the inverted low doubleword. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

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
    u8 interlaced, hasOverlay, isTall;
    f32 delay;
};

/* Partial layout of the movie player. */
struct Movie;
extern "C" void func_0024BB00(Movie *) throw();
struct Movie {
    Movie() throw() { func_0024BB00(this); }
    u8 pad0[8];
    s32 state;
    u8 padC[0x18 - 0xC];
#ifndef VERSION_SCPS_15096
    s32 id18; /* the older class has no transfer number */
#endif
    s32 info;
#ifndef VERSION_SCPS_15096
    s32 map, iopBuffer; /* the older class has no map and no IOP buffer */
#endif
    u8 pad28[0x60 - 0x28];
    s32 frame;
#ifndef VERSION_SCPS_15096
    s32 unk64; /* the older class has only one of the two times */
#endif
    u8 pad68[0x88 - 0x68];
#ifndef VERSION_SCPS_15096
    char path[256]; /* the older class does not keep the path */
#endif
    s32 unk188;
    u8 pad18C[0x70];
    s32 unk1FC, texture, width, height;
#ifdef VERSION_SCPS_15096
    bool isFinished() const { return state == 6; }
    bool isWaiting() const { return state == 3; }
#else
    bool isFinished() const { return state == 10; }
    bool isWaiting() const { return state == 7; }
#endif
    void initialize(const char *, s32, s32, u8) asm("_ZN11Mpeg2Stream10initializeEPKciib");
};

struct Overlay;
struct Credits;
extern "C" {
void func_0028933C(Overlay *, s32);
void func_00289D6C(Credits *, s32);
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
        if (equalHalf(key.lo, b.lo))
            same = equalHalf(key.hi, b.hi) != 0;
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
            func_0028933C(overlay, 0);
        if (credits)
            func_00289D6C(credits, 0);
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
            same = equalHalf(key.hi, hi) != 0;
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
            same = equalHalf(key.hi, hi) != 0;
        return same;
    }
};

inline void *operator new(unsigned int, void *p) { return p; }
extern "C" {
extern const Name D_006E37E0, D_006E3800, D_006E3830, D_006E3850, D_006E3870, D_006E3890;
#ifdef VERSION_SCES_53642
extern const Name D_PAL_006E3BD0;
#endif
extern const u128 D_006E3820;
extern const char D_006E38B0[], D_006E38C0[], D_006E38C8[], D_006E38D0[], D_006E38F0[], D_006E38F8[];
extern const Clip D_006ADFC0[];
extern s8 D_0072D390, D_0072C7D0;
extern Movie D_00772180;
extern u8 D_00771B88[];
extern s32 D_00771BB8;
extern char D_006AD4B0[];
extern bool D_006354D0, D_00647930;
extern s32 D_006354CC, D_00635480;
extern u32 D_006496FC;
extern f32 D_00635488;
int atexit(void (*)());
int snprintf(char *, unsigned int, const char *, ...);
s32 func_0021AF60();
void func_002841B0(u8);
void func_0035AB88(Name *, const char *);
const char *func_00159C20();
void func_00289820(Credits *) throw();
void func_00289B50(Credits *, const char *, const char *, f32);
void func_002890DC(Overlay *) throw();
#ifdef VERSION_SCES_53642
void func_00289244(Overlay *, const char *, const char *, s32);
#else
void func_00289244(Overlay *, const char *, const char *);
#endif
void func_0026CF50(f32);
s32 func_00370660(f32);
void func_00362178(const Name &);
u64 func_0031A514();
void func_0024CE28(s32);
void func_0024CB38(Movie *);
void func_0031A600(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_00289414(Overlay *, f32);
void func_00289EB8(Credits *, f32);
void func_0031A888(s32, s32, s32, s32, s32, s32, s32);
void *func_0028A31C();
void func_0028A554(void *, s32, s32 *, s32 *);
void func_00288798();
void func_002B5248(void *);
void func_002B5508(void *);
void func_0031A1B4(Movie *);
void *func_004E31C4(Screen *);
}

/* Static object that is still loading while its last field is set. */
struct Loader {
    void *vtable;
    s32 unk4, unk8, unkC;
    u8 pad10[0x18];
    s32 unk28;
    u8 unk2C;
    s32 busy;
    Loader() { vtable = D_006AD4B0; unk4 = 0; unk8 = 0; unkC = 0; unk28 = 0; unk2C = 0; busy = 0; }
};

static inline Movie &getMovie()
{
    if (!D_0072D390) {
        Movie *p = new (&D_00772180) Movie;
        p->unk188 = 0;
        p->unk1FC = 0;
        D_0072D390 = 1;
        atexit((void (*)())func_0021AF60);
    }
    return D_00772180;
}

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
    func_0031A600(texture, (0x800 - w / 2) << 4, ((0x800 - h / 2) << 4) + 8, w << 4, h << 4, 0x80808080, 0xFFFFFF, 13,
                  1);
}

#ifdef VERSION_SCPS_15096
extern "C" {
extern const Name D_JP_006C10F0; /* "ageing", one more copy of the name D_006E3850 */
void func_0031A7D8(s32, s32, s32, s32, s32, s32, s32);
}

/* An older form: one list of clips for all languages, no interlaced clips, and the movie is copied at its own size
 * when the screen is not wide. */
extern "C" void *func_004E2730(Screen *self)
{
    Name slot, name;
    char path[256];
    Movie &movie = getMovie();
    Movie &picture = movie;
    if (self->state == 0) {
        func_002841B0(self->isPair);
        getLoader();
        if (D_00771BB8)
            return 0;
        if (self->differsCopied(slot, D_006E37E0)) {
            self->clip = 0;
            for (s32 i = 0; i < ClipCount; ++i) {
                func_0035AB88(&name, D_006ADFC0[i].name);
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
                func_00289820(credits);
                self->credits = credits;
                func_00289B50(credits, D_006E38B0, D_006E38C0, 120.0f);
            } else {
                Overlay *overlay = (Overlay *)::operator new(sizeof(Overlay));
                func_002890DC(overlay);
                self->overlay = overlay;
                func_00289244(overlay, D_006E38F8, D_006ADFC0[self->clip].name);
                self->overlay->offset = makeVector(0.5f, 0.795f, 0.0f, 0.0f);
            }
        }
        snprintf(path, sizeof(path), D_006E38D0, func_00159C20(), D_006ADFC0[self->clip].name);
        getMovie().initialize(path, D_006ADFC0[self->clip].width, D_006ADFC0[self->clip].height,
                              D_006ADFC0[self->clip].interlaced);
        getMovie().unk1FC = 1;
        func_0026CF50(0.1f);
        if (self->matchesHeld(name, D_006E3850)) {
            if (++self->clip >= ClipCount)
                self->clip = 0;
        }
        self->state++;
        self->delay = D_006ADFC0[self->clip].delay;
        return 0;
    }
    if (self->state == 1) {
        self->delay -= D_00635488;
        if (self->delay < 0.0f)
            self->state = 2;
        return 0;
    }
    if (self->state == 2) {
        bool skip = (D_006496FC & 2) && self->total > func_00370660(1.5f);
        if (skip) {
            if (self->isTitle)
                func_00362178(name = D_006E3870);
        }
        /* Both branches have the same code. The compiler merges them, only the copy of the name stays. */
        if (self->matches(name = D_JP_006C10F0)) {
            if (skip || movie.isFinished()) {
                self->close();
                return 0;
            }
        } else {
            if (skip || movie.isFinished()) {
                self->close();
                return 0;
            }
        }
    } else if (self->state == 3) {
        if (self->matchesCopied(name, D_006E3890)) {
            func_0031A1B4(&movie);
            self->state = 0;
            return 0;
        }
        return func_004E31C4(self);
    }
    s32 elapsed = 0;
    if (self->last)
        elapsed = func_0031A514() - self->last;
    self->last = func_0031A514();
    self->total += elapsed;
    if (elapsed) {
        func_0024CE28(elapsed);
        if (movie.isWaiting())
            func_0024CB38(&movie);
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
            func_0031A7D8(texture, (0x800 - width / 2) << 4, (0x800 - height / 2) << 4, 0x80808080, 0xFFFFFF, 13, 0);
        if (self->overlay && movie.frame)
            func_00289414(self->overlay, D_00635488 * movie.frame);
        if (self->credits && movie.frame) {
            func_00289EB8(self->credits, D_00635488 * movie.frame);
            s32 x = (0x800 - width / 2) << 4;
            s32 half = height / 2;
            func_0031A888(x, (0x800 - half) << 4, width << 4, -half << 4, 0x80000000, -1, 15);
            func_0031A888(x, (0x800 + half) << 4, width << 4, half << 4, 0x80000000, -1, 15);
        }
    }
    if (self->isGroup) {
        s32 width, height;
        func_0028A554(func_0028A31C(), self->handle, &width, &height);
        s32 x = 0x70;
        if (self->isWide) {
            x = 0x54;
            width = width * 3 / 4;
        }
        func_0031A600(self->handle, (0x800 + x) << 4, 0x7400, width << 4, height << 4, 0x80808080, 0xFFFFFF, 13,
                      1);
    }
    func_00288798();
    func_002B5248(self->label);
    for (s32 i = 0; i < elapsed; ++i)
        func_002B5508(self->label);
    return 0;
}
#else
extern "C" void *func_004E2730(Screen *self)
{
    Name slot, name;
    char path[256];
    Movie &movie = getMovie();
    /* matching device: a second pointer to the movie in s1. */
    register Movie &picture asm("s1") = movie;
    if (self->state == 0) {
        func_002841B0(self->isPair);
        getLoader();
        if (D_00771BB8)
            return 0;
        if (self->differsCopied(slot, D_006E37E0)) {
            self->clip = 0;
            for (s32 i = 0; i < ClipCount; ++i) {
                func_0035AB88(&name, D_006ADFC0[i].name);
                if (self->matches(name)) {
                    self->clip = i;
                    break;
                }
            }
            if (self->matches(name = D_006E3800))
                self->clip = 3;
        }
        if (D_006354D0 && self->clip == 0)
            self->clip = 1;
        if (D_006354D0 && hasPrefix(self->key.lo, D_006E3820))
            self->clip++;
        if (D_006354CC == 14 && self->matchesCopied(name, D_006E3830))
            self->clip++;
#ifdef VERSION_SCES_53642
        if (D_006354D0 && self->matchesCopied(name, D_PAL_006E3BD0)) {
            self->unk117 = 0;
            self->clip += 2;
        }
#endif
        self->isTall = D_006ADFC0[self->clip].isTall;
        self->interlaced = D_006ADFC0[self->clip].interlaced;
        if (D_006ADFC0[self->clip].hasOverlay) {
            if (self->isPair) {
                Credits *credits = (Credits *)::operator new(sizeof(Credits));
                func_00289820(credits);
                self->credits = credits;
                func_00289B50(credits, D_006E38B0, D_006E38C0, 120.0f);
            } else {
                Overlay *overlay = (Overlay *)::operator new(sizeof(Overlay));
                func_002890DC(overlay);
                self->overlay = overlay;
#ifdef VERSION_SCES_53642
                func_00289244(overlay, D_006E38F8, D_006ADFC0[self->clip].name, 0);
#else
                func_00289244(overlay, D_006E38F8, D_006ADFC0[self->clip].name);
#endif
                self->overlay->offset = makeVector(0.5f, 0.795f, 0.0f, 0.0f);
            }
        }
        const char *region = D_006354D0 ? (D_00647930 ? D_006E38C8 : D_006E38F0) : func_00159C20();
        snprintf(path, sizeof(path), D_006E38D0, region, D_006ADFC0[self->clip].name);
        getMovie().initialize(path, D_006ADFC0[self->clip].width, D_006ADFC0[self->clip].height,
                              D_006ADFC0[self->clip].interlaced);
        getMovie().unk1FC = 1;
        func_0026CF50(0.1f);
        if (self->matchesHeld(name, D_006E3850)) {
            if (++self->clip >= ClipCount)
                self->clip = 0;
        }
        self->state++;
        self->delay = D_006ADFC0[self->clip].delay;
        return 0;
    }
    if (self->state == 1) {
        self->delay -= D_00635488;
        if (self->delay < 0.0f)
            self->state = 2;
        return 0;
    }
    if (self->state == 2) {
        bool skip = (D_006496FC & 2) && self->total > func_00370660(1.5f);
        if (skip) {
            if (self->isTitle)
                func_00362178(name = D_006E3870);
        } else if (!movie.isFinished())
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
            func_0031A1B4(&movie);
            self->state = 0;
            return 0;
        }
        return func_004E31C4(self);
    }
update:
    s32 elapsed = 0;
    if (self->last)
        elapsed = func_0031A514() - self->last;
    self->last = func_0031A514();
    self->total += elapsed;
    if (elapsed) {
        func_0024CE28(elapsed);
        if (movie.isWaiting())
            func_0024CB38(&movie);
    }
    s32 texture = picture.texture;
    if (texture >= 0) {
        s32 width = picture.width;
        s32 height = picture.height;
        s32 full = width;
#ifdef VERSION_SCES_53642
        /* unk117 is 0 for the movie "rc4" (see above). */
        if (self->unk117 && !self->interlaced && D_00635480 == 1)
            height = (height << 9) / 448;
#else
        if (!self->interlaced && D_00635480 == 1)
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
        if (self->overlay && movie.frame)
            func_00289414(self->overlay, D_00635488 * movie.frame);
        if (self->credits && movie.frame) {
            func_00289EB8(self->credits, D_00635488 * movie.frame);
            s32 x = (0x800 - width / 2) << 4;
            s32 half = height / 2;
            func_0031A888(x, (0x800 - half) << 4, width << 4, -half << 4, 0x80000000, -1, 15);
            func_0031A888(x, (0x800 + half) << 4, width << 4, half << 4, 0x80000000, -1, 15);
        }
    }
    if (self->isGroup) {
        s32 width, height;
        func_0028A554(func_0028A31C(), self->handle, &width, &height);
        s32 x = 0x70;
        if (self->isWide) {
            x = 0x54;
            width = width * 3 / 4;
        }
        func_0031A600(self->handle, (0x800 + x) << 4, 0x7400, width << 4, height << 4, 0x80808080, 0xFFFFFF, 13,
                      1);
    }
    func_00288798();
    func_002B5248(self->label);
    for (s32 i = 0; i < elapsed; ++i)
        func_002B5508(self->label);
    return 0;
}
#endif
