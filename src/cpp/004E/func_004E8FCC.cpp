#include "common.h"

struct Name { u128 a, b; };

/* Layout as in func_004E9278, which runs the fade. */
struct Fade {
    u8 first;
    f32 time;
    Fade(bool f) : first(f), time(0) {}
};

struct State {
    u8 pad[8];
    Fade *fade;
};

struct Image {
    s32 id;
    u32 flags;
    u8 pad8[8];
    f32 cx, cy;
    u8 pad18[0x30 - 0x18];
    f32 sx, sy;

    void setTexture(s32 slot, const char *path);
    void center()
    {
        cx = 0.5f;
        cy = 0.5f;
        sx = 0.5f;
        sy = 0.5f;
    }
};

extern "C" {
extern s32 D_006354CC;
extern const Name D_006E4A00;
extern const char D_006E4A20[], D_006E4A28[], D_006E4A38[], D_006E4A48[], D_006E4A58[];
/* matching device: the definition takes Name by value; this caller passes its own local without a copy. */
void func_003648AC(const Name &);
void func_0036EDFC(const char *);
void func_00255718(const char *);
void func_002559AC(const char *);
bool func_00288498(s32, s32, s32);
Image *func_002886C0(s32);
void func_00288BD4(Image *, s32, u8);
/* matching device: the definition ignores the second argument that this caller sets. */
s32 func_002885D8(s32, const char *);
void func_00288AB0(Image *, s32, s32, s32);
}

inline void Image::setTexture(s32 slot, const char *path)
{
    func_00288BD4(this, 0, 1);
    flags &= ~2;
    func_00288AB0(this, func_002885D8(slot, path), -1, -1);
}

static inline Image *createImage(s32 slot, const char *path)
{
    Image *image = func_002886C0(slot);
    image->setTexture(slot, path);
    return image;
}

/* Is this a demo disc? Here all versions compare the language number.
   matching device: the Japanese version makes the test in an inline function, the later ones in the condition. */
#ifdef VERSION_SCPS_15096
static inline bool isDemo() { return D_006354CC == 1; }
#else
#define isDemo() (D_006354CC == 1)
#endif

/* Start the publisher logo: the warning screen on the first pass, the company logo after that. */
extern "C" void func_004E8FCC(State *self)
{
#ifdef VERSION_SCPS_15096
    {
        Name name = D_006E4A00;
        func_003648AC(name);
    }
#else
    if (D_006354CC != 14) {
        Name name = D_006E4A00;
        func_003648AC(name);
    }
#endif
    func_0036EDFC(D_006E4A20);
    func_00255718(D_006E4A28);
    if (isDemo()) {
        Fade *fade = new Fade(true);
        func_00288498(3, 1, 1);
        Image *image = createImage(3, D_006E4A38);
        image->center();
        self->fade = fade;
    } else {
        Fade *fade = new Fade(false);
        func_00288498(3, 1, 1);
        Image *image = createImage(3, D_006E4A58);
        image->center();
        self->fade = fade;
    }
    func_002559AC(D_006E4A48);
}
