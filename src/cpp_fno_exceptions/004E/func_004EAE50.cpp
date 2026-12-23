/* matching device: -fno-exceptions, because cleanup regions split the block around the allocation. */
#include "common.h"
#include "m2c_ee_packed.h"

struct Name {
    u128 a, b;
    Name() {}
    Name(const char *text);
};

/* Partial layouts. Field names are placeholders. */
struct Task;
struct Texture;
struct Item;
struct Image {
    s32 pad0;
    s32 flags;
    u8 pad8[8];
    f32 x, y;
    u8 pad18[0x18];
    f32 z, w;
};
struct Movies;

extern "C" {
/* matching device: weak, like a static member of a class template; it decides how the delay slot after the test is filled. */
extern Movies *D_006A5B08 __attribute__((weak));
extern u8 D_00699D38[];
extern const char *D_00647BD8[], *D_00647BE8, *D_00647BF8[];
extern const char D_006E4D40[], D_006E4D50[], D_006E4DF8[], D_006E4E08[], D_006E4E18[];
void *_Znwj(u32);
int sprintf(char *, const char *, ...);
s32 func_0025B1E0(Task *);
void func_0025B208(Task *, s32, s32);
void func_0025B284(Task *, s32);
void func_0025B2AC(Task *);
void func_0025B2E0(Task *);
void func_0025B844(void *);
s32 func_0026CC60();
void func_0026CCF0(f32);
void func_0026CD6C(f32);
bool func_00288498(s32, s32, s32);
void func_00288530(s32);
/* matching device: the definition takes only the index; retail also passes the image name. */
Texture *func_002885D8(s32, const char *);
Image *func_002886C0(s32);
void func_00288AB0(Image *, Texture *, s32, s32);
void func_00288BD4(Image *, s32, u8);
void Octaword_fromText(Name *, const char *);
s32 func_00362178(const Name &);
Item *func_003704E8(s32);
/* The result is a word in the definition; the caller tests its low byte. */
s32 func_0037052C(s32);
s32 func_00370660(f32);
s32 func_0038AA78(void *, s32);
void func_0038ADB4(void *);
s32 func_0038AE10(Movies *, s32, s32);
void func_0038B048(Movies *, s32);
void func_0038B5C0(Movies *, s32, const char *, const char *, const Name &);
void func_0038B954(Movies *, s32, s32);
s32 func_0038BB5C(Movies *, s32);
void func_0038BC98(Movies *, s32, s128);
void func_001E45A0(Item *, s32);
void func_001E71C0(Item *);
void func_001F0268(Item *);
}

inline Name::Name(const char *text) { Octaword_fromText(this, text); }

/* matching device: one ppacw joins the low words of two floats without a conversion. */
static inline s128 pair(f32 high, f32 low)
{
    s128 lanes;
    __asm__("ppacw %0,%1,%2" : "=r"(lanes) : "r"(high), "r"(low));
    return lanes;
}

/* The vector {x, y, z, w}. */
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w) { return m2c_ee_ppacw(pair(w, z), pair(y, x)); }

struct Movies {
    u8 pad[0x1000];
    Movies() { func_0038ADB4(this); }

    /* The shared player, created on first use. */
    static Movies *get()
    {
        if (!D_006A5B08)
            D_006A5B08 = new Movies;
        return D_006A5B08;
    }
};

struct SecretScreen {
    void **vtable;
    u8 pad4[0x234];
    s32 image;
    s32 movie;
    s32 page;
};

/* Runs the secret-item screen as a small state machine: 0 shows the page image and opens its movie, 1 waits for one of
 * three button results and closes the movie, 2 and 3 start a fade, 4 waits for the fade, 5 frees everything. */
extern "C" void func_004EAE50(SecretScreen *self, Task *task)
{
    void *pads = D_00699D38; /* matching device: retail loads this address before the switch */
    switch (func_0025B1E0(task)) {
    case 0: {
        func_0026CCF0(0.0f);
        func_00288498(3, 16, 32);
        char text[0x20];
        if (self->page != 4)
            sprintf(text, D_006E4DF8, D_00647BD8[self->page]);
        else
            sprintf(text, D_006E4E18, D_00647BE8);
        Texture *texture = func_002885D8(3, text);
        Image *image = func_002886C0(3);
        image->z = 0.5f;
        image->w = 0.5f;
        image->x = 0.5f;
        image->y = 0.5f;
        func_00288AB0(image, texture, -1, -1);
        image->flags &= ~2;
        func_00288BD4(image, 7, 1);
        Movies *movies = Movies::get();
        self->image = func_0038AE10(movies, 1, 3);
        func_0038B5C0(movies, self->image, D_006E4D40, D_00647BF8[self->page], Name(D_006E4E08));
        func_0038B954(movies, self->image, 0);
        func_001E45A0(func_003704E8(func_0038BB5C(movies, self->image)), 0);
        func_001E71C0(func_003704E8(func_0038BB5C(movies, self->image)));
        func_0038BC98(movies, self->image, vec4(0.078125f, 0.71428567f, 0.0f, 0.0f));
        func_0025B2AC(task);
        func_0025B208(task, 0x80000000, func_00370660(1.5f));
        func_0025B208(task, 2, 0);
        break;
    }
    case 1:
        if (func_0038AA78(pads, 0) == 5 || func_0038AA78(pads, 0) == 6
            || func_0038AA78(pads, 0) == 9) {
            func_00362178(Name(D_006E4D50));
            func_0038B048(Movies::get(), self->image);
            func_0025B284(task, 5);
            func_0025B208(task, 3, 0);
        }
        break;
    case 2:
        func_0026CD6C(0.25f);
        func_0025B284(task, 4);
        break;
    case 3:
        func_0026CCF0(0.25f);
        func_0025B284(task, 4);
        break;
    case 4:
        if (!func_0026CC60())
            func_0025B2E0(task);
        break;
    case 5:
        if ((u8)func_0037052C(self->movie))
            func_001F0268(func_003704E8(self->movie));
        func_00288530(3);
        func_0025B844(self);
        break;
    }
}
