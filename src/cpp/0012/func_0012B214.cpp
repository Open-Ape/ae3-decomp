/* Cinema caption screen: scrolls the title, up to four caption lines and the closing labels, then returns to the menu.
   Names are inferred from the resources and the calls. */
#include "common.h"

typedef int v4si __attribute__((mode(V4SI)));

struct CinemaState {
    s32 unknown;
    u8 pending;
    s32 phase;
    s32 tail[2];
    bool Start() { if (pending) { pending = 0; return true; } return false; }
    bool InPhase(s32 n) { return phase == n; }
};
struct Name {
    s128 lo, hi;
    Name() {}
    Name(const Name &o) : lo(o.lo), hi(o.hi) {}
};
struct Entry {
    s32 field0;
    char title[64], label[32];
    s16 lines[4];
    u8 pad6C[3];
    s8 useTitle;
};
struct Table;
struct Studio;

extern "C" {
/* matching device: weak linkage preserves the conditional loads in the branch delay slots. */
extern CinemaState *D_006A5A98 __attribute__((weak));
extern Studio *D_006A5AAC;
extern char D_00699D38[];
extern const char D_006C68F0[], D_006C69B0[], D_006C69B8[];
extern const char D_006C69C8[], D_006C69D8[], D_006C69E8[];
extern const Name D_006C6950, D_006C6970, D_006C6990;
extern s8 D_0072F220;
extern s32 D_0072F250;
extern bool D_0072F254;
extern f32 D_0072F258;
/* matching device: object pointers are typed here and names are passed by value; several matched definitions take
   plain words, untyped pointers or a pointer to the name. */
void *_Znwj(unsigned int);
void func_00132930(CinemaState *);
/* matching device: the matched definition declares no arguments. */
s32 func_001256E0(void *);
void func_00129340();
void func_0012BCB8();
/* matching device: the matched definition returns a s32. */
Entry *func_0012FB3C(Studio *);
/* matching device: the matched definition declares no arguments. */
s32 func_001301FC(Studio *);
void func_001309FC(Studio *, s32);
void func_00130BE8(Studio *);
/* matching device: the matched definition declares no arguments. */
void func_00130C98(Studio *);
void func_0013296C(CinemaState *, void (*)());
void func_001329F4(CinemaState *, s32);
void func_001E744C(void *, s32);
void func_001E7464(void *, s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, s128);
#else
void func_001E7614(void *, s128, s32);
#endif
s32 func_001E8BE8(const char *, const char *, Name);
s32 func_001E8D68(const char *, const char *);
void func_001F0268(void *);
s32 func_0026CC60();
void func_0026CCF0(f32);
void func_0026CD6C(f32);
/* matching device: the matched definition returns an untyped pointer. */
Table *func_002716BC();
Name func_0035AB88(const char *);
s32 func_00362178(Name);
/* matching device: the matched definition returns a s32. */
void *func_003704E8(s32);
s32 func_0037052C(s32);
s32 func_003713F8(Table *, Name);
/* matching device: the matched definition returns an untyped pointer. */
s32 func_0038AA78(void *, s32);
/* matching device: the matched definition returns an untyped pointer. */
void *func_00497C90(s32);
int sprintf(char *, const char *, ...);
}

static inline CinemaState *cinema()
{
    if (!D_006A5A98) {
        CinemaState *state = (CinemaState *)_Znwj(sizeof(CinemaState));
        func_00132930(state);
        D_006A5A98 = state;
    }
    return D_006A5A98;
}

/* matching device: the game's one-instruction pack of two words. */
static inline s128 Pack(f32 rs, f32 rt)
{
    s128 r;
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(rs), "r"(rt));
    return r;
}
static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = Pack(w, z);
    s128 xy = Pack(y, x);
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline bool Reached(s32 count, s32 need) { return count >= need; }

struct Handle {
    s32 id;
    void Set(s32 v) { id = v; }
    void Clear() { if ((u8)func_0037052C(id)) func_001F0268(func_003704E8(id)); }
};
/* matching device: these two take the handle's address, so its register is shared by neighbouring handles. */
static inline void Show(Handle *h) { func_001E744C(func_003704E8(h->id), 1); func_001E7464(func_003704E8(h->id), 1); }
#ifdef VERSION_SCPS_15096
static inline void Place(Handle *h, f32 y) { func_001E7614(func_003704E8(h->id), MakeVec4(256.0f, y, 1.0f, 1.0f)); }
#else
static inline void Place(Handle *h, f32 y) { func_001E7614(func_003704E8(h->id), MakeVec4(256.0f, y, 1.0f, 1.0f), 0); }
#endif
extern "C" Handle D_0072F228[10];

extern "C" void func_0012B214()
{
    s32 i, slot;
    if (!D_0072F220) {
        Handle *p = D_0072F228;
        for (i = 9; i != -1; --i)
            (p++)->id = 0;
        D_0072F220 = 1;
    }
    if (cinema()->Start()) {
        Entry *entry = func_0012FB3C(D_006A5AAC);
        func_0026CD6C(0.3f);
        func_00130C98(D_006A5AAC);
        D_0072F258 = 512.0f;
        D_0072F228[0].Set(func_001E8D68(D_006C68F0, entry->title));
        Show(&D_0072F228[0]);
        Place(&D_0072F228[0], D_0072F258);
#ifdef VERSION_SCPS_15096
        char text[32];
        /* "Shutsuen" (cast). */
        sprintf(text, "\xe3\x81\x97\xe3\x82\x85\xe3\x81\xa4\xe3\x81\x88\xe3\x82\x93");
        D_0072F228[1].Set(func_001E8D68(D_006C68F0, text));
#else
        D_0072F228[1].Set(func_001E8BE8(D_006C68F0, D_006C69B8, func_0035AB88(D_006C69B0)));
#endif
        Show(&D_0072F228[1]);
        Place(&D_0072F228[1], D_0072F258 + 144.0f);
        slot = 2;
        for (i = 0; i < 4; ++i) {
            if (entry->lines[i] != -1) {
                Name name;
                sprintf((char *)&name, D_006C69C8, entry->lines[i]);
                D_0072F228[slot].Set(func_001E8BE8(D_006C69D8, (char *)&name, func_0035AB88(D_006C69B0)));
                Show(&D_0072F228[slot]);
                Place(&D_0072F228[slot], (slot * 24 + 144) + D_0072F258);
                ++slot;
            }
        }
#ifdef VERSION_SCPS_15096
        /* "Kantoku" (director). */
        sprintf(text, "\xe3\x82\xab\xe3\x83\xb3\xe3\x83\x88\xe3\x82\xaf");
        D_0072F228[6].Set(func_001E8D68(D_006C68F0, text));
#else
        D_0072F228[6].Set(func_001E8BE8(D_006C68F0, D_006C69E8, func_0035AB88(D_006C69B0)));
#endif
        Show(&D_0072F228[6]);
        Place(&D_0072F228[6], D_0072F258 + 384.0f);
#ifdef VERSION_SCPS_15096
        D_0072F228[7].Set(func_001E8D68(D_006C68F0, entry->label));
#else
        if (!entry->useTitle)
            D_0072F228[7].Set(func_001E8BE8(D_006C68F0, entry->label, func_0035AB88(D_006C69B0)));
        else
            D_0072F228[7].Set(func_001E8D68(D_006C68F0, entry->label));
#endif
        Show(&D_0072F228[7]);
        Place(&D_0072F228[7], D_0072F258 + 432.0f);
        D_0072F254 = 0;
        D_0072F250 = 0;
        func_001329F4(cinema(), 0);
    }
    cinema();
    if (cinema()->InPhase(1) && !D_0072F254) {
        void *pad = D_00699D38;
        s32 pressed = func_001256E0(func_00497C90(0));
        if (func_0038AA78(pad, 0) == 9 || pressed) {
            D_0072F254 = 1;
            func_0026CCF0(0.3f);
            func_00362178(D_006C6950);
        }
    }
    cinema();
    if (cinema()->InPhase(3)) {
        D_0072F258 -= 0.8f;
        Place(&D_0072F228[0], D_0072F258);
        Place(&D_0072F228[1], D_0072F258 + 144.0f);
        Entry *entry = func_0012FB3C(D_006A5AAC);
        slot = 2;
        for (i = 0; i < 4; ++i) {
            if (entry->lines[i] != -1) {
                Place(&D_0072F228[slot], (slot * 24 + 144) + D_0072F258);
                ++slot;
            }
        }
        Place(&D_0072F228[6], D_0072F258 + 384.0f);
        Place(&D_0072F228[7], D_0072F258 + 432.0f);
        if (D_0072F254) {
            if (!func_0026CC60()) {
                for (i = 0; i < 10; ++i)
                    D_0072F228[i].Clear();
                Table *table = func_002716BC();
                bool unseen = !func_003713F8(table, D_006C6970);
                if (unseen & Reached(func_001301FC(D_006A5AAC), 20))
                    func_0013296C(cinema(), func_0012BCB8);
                else
                    func_0013296C(cinema(), func_00129340);
                func_001329F4(cinema(), 1);
                func_001309FC(D_006A5AAC, 99);
                func_00130BE8(D_006A5AAC);
            }
        } else if (D_0072F258 <= -512.0f) {
            D_0072F258 = -512.0f;
            for (i = 0; i < 10; ++i)
                D_0072F228[i].Clear();
            Table *table = func_002716BC();
                bool unseen = !func_003713F8(table, D_006C6990);
            if (unseen & Reached(func_001301FC(D_006A5AAC), 20)) {
                func_0013296C(cinema(), func_0012BCB8);
                func_0026CCF0(0.1f);
            } else {
                func_0013296C(cinema(), func_00129340);
                func_001329F4(cinema(), 1);
                func_0026CCF0(0.2f);
                func_001309FC(D_006A5AAC, 99);
                func_00130BE8(D_006A5AAC);
            }
        }
    }
}
