/* Cinema title screen: builds the title and caption layouts, lets the player pick one of three entries, animates the
   menu and starts the chosen mode. Names are inferred from the resources and the calls. */
#include "common.h"

typedef int v4si __attribute__((mode(V4SI)));
typedef long long v2di __attribute__((vector_size(16)));

struct CinemaState {
    s32 unknown;
    u8 pending;
    s32 phase;
    s32 tail[2];
    bool Start() { if (pending) { pending = 0; return true; } return false; }
    bool InPhase(s32 n) { return phase == n; }
};

/* matching device: names are stored as plain quadwords, but a copy is written through a union, which orders the copy
   before the neighbouring stores. */
struct Text {
    s128 w[2];
};
struct Name {
    union { s128 w[2]; char s[32]; };
    Name(const Text &o) { w[0] = o.w[0]; w[1] = o.w[1]; }
};

struct Layout {
    u8 head[8];
    f32 length;
};

struct Group {
    Layout *layout;
    s32 tracks, slots, field0C, field10, field14, field18;
};

struct Loader { u8 empty; };
struct Panels { u8 body[0x1000]; };
struct Cursor { u8 body[0x30]; };
struct Table;
struct Studio;
struct Stage;
struct Camera;
struct Actors;
struct Voice;

extern "C" {
/* matching device: weak linkage preserves the conditional loads in the branch delay slots. */
extern CinemaState *D_006A5A98 __attribute__((weak));
extern Panels *D_006A5B08;
extern Loader *D_006A3320;
extern Stage *D_006A5A9C;
extern Camera *D_006A5AA0;
extern Actors *D_006A5AA4;
extern Voice *D_006A5AA8;
extern Studio *D_006A5AAC;
extern char D_00699D38[], D_00698E48[];
extern const Text D_006C6DE0, D_006C6E00, D_006C6E20, D_006C6E40, D_006C6E60, D_006C6E80, D_006C6EA0, D_006C6EC0;
extern const Text D_006C6EE0, D_006C6F00, D_006C6F20, D_006C6F40, D_006C6F60, D_006C6F80, D_006C6FA0, D_006C6FC0;
extern const Text D_006C6FE0, D_006C7000, D_006C7020, D_006C7040, D_006C7060, D_006C7080;
extern const char D_006C70A0[], D_006C70A8[], D_006C70C0[], D_006C70C8[], D_006C70D0[], D_006C70D8[], D_006C70E0[];
extern const char D_006C70E8[], D_006C70F0[], D_006C70F8[], D_006C7100[], D_006C7108[], D_006C7110[], D_006C7118[];
extern const char D_006C7120[], D_006C7128[], D_006C7138[], D_006C7148[], D_006C7150[], D_006C7168[], D_006C7180[];
extern const char D_006C7198[], D_006C71B0[], D_006C71C8[], D_006C71E0[], D_006C71F8[], D_006C7210[], D_006C7228[];
extern const char D_006C7240[], D_006C7258[], D_006C7270[], D_006C7288[], D_006C72A0[], D_006C72B8[], D_006C72D0[];
extern const char D_006C72E8[], D_006C7300[], D_006C7310[], D_006C7318[], D_006C7328[], D_006C7338[], D_006C7348[];
extern const char D_006C7358[];

extern s8 D_0072F278, D_0072F280;
extern Group *D_0072F288, *D_0072F28C;
extern f32 D_0072F2A0;
extern Panels *D_0072F2A4;
extern s32 D_0072F2A8, D_0072F2AC, D_0072F2B0, D_0072F2B4;
extern f32 D_0072F2B8, D_0072F2BC, D_0072F2C0;
extern s32 D_0072F2C8[3], D_0072F2D8[3];
extern f32 D_0072F2E4, D_0072F2E8;
extern s32 D_0072F2EC, D_0072F2F0;
extern Cursor *D_0072F2F4;
extern s32 D_0072F2F8, D_0072F300[6];
extern f32 D_0072F318;
extern s32 D_0072F31C, D_0072F320, D_0072F324, D_0072F328;
extern bool D_0072F32C;

/* matching device: object pointers are typed here and names are passed by value; several matched definitions take
   plain words, untyped pointers or a pointer to the name. */
void *_Znwj(unsigned int);
void _ZdlPv(void *);
void func_00132930(CinemaState *);
void func_0013296C(CinemaState *, void (*)());
void func_00132974(CinemaState *);
void func_001329F4(CinemaState *, s32);
void func_00127134();
void func_00129148();
void func_0012C010();
s32 func_0012FF24(Studio *, s32);
void func_001309FC(Studio *, s32);
void func_00130BE8(Studio *);
void func_001317A4(Voice *, u8);
void func_00131870(Voice *, s32);
s32 func_00131920(Voice *);
void func_0011587C(Camera *, s32);
void func_00115884(Camera *, s128);
void func_001158B8(Camera *, s128);
void func_001177C8(Actors *, s32, s32, s32);
void func_0011783C(Actors *, s32);
void func_001179A8(Actors *, s32);
void func_00117A28(Actors *, s32, s128);
void func_00117A68(Actors *, s32, s128);
void func_00117B8C(Actors *, s32, Name, f32);
void func_00118C7C(Stage *);
void func_00118CD8(Stage *);
void func_00125E90(void *, s32);
void func_00125F60(void *, s32, const char *, s32, f32);
void func_001E3F58(void *, s32);
void func_001E7510(void *, s128);
s32 func_0026CC60();
void func_0026CCF0(f32);
void func_0026CD6C(f32);
/* matching device: the matched definition returns an untyped pointer. */
Table *func_002716BC();
bool func_00288498(s32, s32, s32);
void func_00288530(s32);
s32 func_00362178(Name);
s32 func_0036F508(void *, s32, s32);
/* matching device: the matched definition returns a s32. */
void *func_003704E8(s32);
s32 func_003713F8(Table *, Name);
/* matching device: the matched definition returns an untyped pointer. */
s32 func_0038AA78(void *, s32);
void func_0038ADB4(Panels *);
s32 func_0038AE10(Panels *, s32, s32);
void func_0038B048(Panels *, s32);
void func_0038B320(Panels *, s32, const char *, const char *);
void func_0038B5C0(Panels *, s32, const char *, const char *, Name);
void func_0038B954(Panels *, s32, s32);
s32 func_0038BB5C(Panels *, s32);
void func_0038C780(Cursor *);
/* matching device: the matched definition declares no arguments. */
void func_0038C7A0(Cursor *);
void func_0038C7B4(Cursor *, s32, s32, s32);
void func_0038CB18(Cursor *, s128);
void func_0038CB90(Cursor *, s32, f32);
s32 func_0038CC8C(Cursor *);
void func_0038CC98(Cursor *);
void func_0038CCB0(Cursor *);
void func_0038D268(void *, s32, s32, f32);
void func_0038D280(Group *);
void func_0038D2DC(Group *, Layout *);
void func_0038D4FC(Group *);
void func_0038D610(Group *, s32);
void func_0038D9CC(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038DAC8(Group *, s32, s32);
void func_0038DBF8(Group *, s32, f32);
s32 func_0038E4BC(Group *, const char *);
void func_0038EBB8(Group *, f32, f32);
void func_0038EFC8(Group *, f32);
void func_0038F028(Group *, s32, f32);
void func_0038F180(Group *, s32, f32);
void func_0038F5D4(Group *, s32, f32);
void func_0038F8EC(Group *, s32, f32, f32, f32);
/* matching device: the matched definition returns a s32. */
Layout *func_0038FCC4(Loader *, const char *, const char *, const char *);
u128 func_0044BD80(u128, s32, f32);
/* matching device: the matched definition returns an untyped pointer. */
void *func_00497C90(s32);
/* matching device: the matched definition returns an untyped pointer. */
void *func_00498A38(s32);
f32 sinf(f32);
f32 cosf(f32);
}

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const v;
    const s32 i;
    Lane(Vec4 *p, s32 n) : v(p), i(n) {}
    void set(f32 value) const;
    void operator=(f32 value) const;
};

struct Vec4 {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};
extern "C" Vec4 D_0072F290;

inline void Lane::operator=(f32 value) const { v->q = func_0044BD80(v->q, i, value); }

/* The first lane update is expanded in place; the others call the shared copy. */
inline void Lane::set(f32 value) const
{
    u128 mask = 0xFFFFFFFF;
    v2di word;
    /* matching device: take just the low word of the float. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the word and the mask into the selected lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(16 - i * 4));
    v2di keep = __builtin_mips5900_pnor((v2di)mask, (v2di)(u128)0);
    v->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v->q, keep), word);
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

static inline Panels *panels()
{
    if (!D_006A5B08) {
        Panels *p = (Panels *)_Znwj(sizeof(Panels));
        func_0038ADB4(p);
        D_006A5B08 = p;
    }
    return D_006A5B08;
}

static inline Loader *loader()
{
    if (!D_006A3320)
        D_006A3320 = (Loader *)_Znwj(sizeof(Loader));
    return D_006A3320;
}

static inline Group *newGroup()
{
    Group *g = (Group *)_Znwj(sizeof(Group));
    g->layout = 0;
    g->slots = 0;
    g->tracks = 0;
    g->field0C = 0;
    g->field10 = 0;
    g->field14 = 0;
    return g;
}

static inline void load(Group *g, const char *name)
{
    func_0038D2DC(g, func_0038FCC4(loader(), name, D_006C70A8, D_006C70C0));
    func_0038D610(g, 11);
}

static inline void deleteGroup(Group *g)
{
    if (g) {
        func_0038D4FC(g);
        _ZdlPv(g);
    }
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

static inline void film(const char *name)
{
    func_0038F028(D_0072F288, func_0038E4BC(D_0072F288, name), D_0072F2C0);
}

static inline void openDialog(const Text &text)
{
    D_0072F2F0 = func_0038AE10(D_0072F2A4, 4, 11);
    func_0038B5C0(D_0072F2A4, D_0072F2F0, D_006C7318, D_006C7358, text);
    func_0038B954(D_0072F2A4, D_0072F2F0, 1);
    Cursor *cursor = (Cursor *)_Znwj(sizeof(Cursor));
    func_0038C780(cursor);
    D_0072F2F4 = cursor;
    func_0038C7B4(D_0072F2F4, 11, 1, 0);
    func_0038CB18(D_0072F2F4, MakeVec4(-0.12f, 0.02f, 0.0f, 0.0f));
    func_0038CB90(D_0072F2F4, 1, 1.0f);
    func_0038B320(D_0072F2A4, D_0072F2A8, D_006C7318, D_006C7148);
}

extern "C" void func_0012C534()
{
    if (!D_0072F278)
        D_0072F278 = 1;
    if (!D_0072F280) {
        D_0072F2A4 = panels();
        D_0072F280 = 1;
    }
    if (cinema()->Start()) {
        Table *table = func_002716BC();
        D_0072F328 = func_003713F8(table, D_006C6DE0);
        func_001317A4(D_006A5AA8, 0);
        func_001329F4(cinema(), 1);
        func_00118C7C(D_006A5A9C);
        func_00288498(11, 16, 0);

        D_0072F288 = newGroup();
        load(D_0072F288, D_006C70A0);
        func_0038DA5C(D_0072F288, 12);
        func_0038D280(D_0072F288);
        D_0072F2BC = D_0072F288->layout->length;
        D_0072F2C0 = 0.0f;
        D_0072F2F8 = func_0038E4BC(D_0072F288, D_006C70C8);
        D_0072F300[0] = func_0038E4BC(D_0072F288, D_006C70D0);
        D_0072F300[1] = func_0038E4BC(D_0072F288, D_006C70D8);
        D_0072F300[2] = func_0038E4BC(D_0072F288, D_006C70E0);
        D_0072F300[3] = func_0038E4BC(D_0072F288, D_006C70E8);
        D_0072F300[4] = func_0038E4BC(D_0072F288, D_006C70F0);
        D_0072F300[5] = func_0038E4BC(D_0072F288, D_006C70F8);
        D_0072F2C8[0] = func_0038E4BC(D_0072F288, D_006C7100);
        D_0072F2C8[1] = func_0038E4BC(D_0072F288, D_006C7108);
        D_0072F2C8[2] = func_0038E4BC(D_0072F288, D_006C7110);
        D_0072F2D8[0] = func_0038E4BC(D_0072F288, D_006C7118);
        D_0072F2D8[1] = func_0038E4BC(D_0072F288, D_006C7120);
        D_0072F2D8[2] = func_0038E4BC(D_0072F288, D_006C7128);

        D_0072F28C = newGroup();
        load(D_0072F28C, D_006C7138);
        func_0038DA5C(D_0072F28C, 12);
        func_0038D280(D_0072F28C);
        D_0072F2E8 = D_0072F28C->layout->length - 1.0f;
        D_0072F2E4 = 0.0f;
        D_0072F2EC = 1;
        /* matching device: read the object pointer before the other arguments, as a member call does. */
        Camera *camera = D_006A5AA0;
        func_0011587C(camera, 0);
        camera = D_006A5AA0;
        func_00115884(camera, MakeVec4(0.0f, 8.0f, 0.0f, 0.0f));
        func_001158B8(D_006A5AA0, MakeVec4(0.0f, 0.0f, 0.0f, 0.0f));
        D_0072F290.q = MakeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        D_0072F2A0 = 0.0f;
        D_0072F2A8 = func_0038AE10(D_0072F2A4, 5, 11);

        func_001177C8(D_006A5AA4, 0, 0x170, 1);
        func_0011783C(D_006A5AA4, 0);
        func_00117A28(D_006A5AA4, 0, MakeVec4(30.0f, 0.0f, 0.0f, 0.0f));
        func_00117A68(D_006A5AA4, 0, MakeVec4(-1.0f, 0.0f, 0.0f, 0.0f));
        func_00117B8C(D_006A5AA4, 0, D_006C6E00, 1.0f);
        func_001177C8(D_006A5AA4, 1, 0x16F, 1);
        func_0011783C(D_006A5AA4, 1);
        func_00117A28(D_006A5AA4, 1, MakeVec4(-30.0f, 0.0f, 0.0f, 0.0f));
        func_00117A68(D_006A5AA4, 1, MakeVec4(1.0f, 0.0f, 0.0f, 0.0f));
        func_00117B8C(D_006A5AA4, 1, D_006C6E20, 1.0f);
        func_001177C8(D_006A5AA4, 2, 0x171, 1);
        func_0011783C(D_006A5AA4, 2);
        func_00117A28(D_006A5AA4, 2, MakeVec4(0.0f, 0.0f, 30.0f, 0.0f));
        func_00117A68(D_006A5AA4, 2, MakeVec4(0.0f, 0.0f, -1.0f, 0.0f));
        /* matching device: read the object pointer before the other arguments, as a member call does. */
        Actors *actors = D_006A5AA4;
        func_00117B8C(actors, 2, D_006C6E40, 1.0f);

        D_0072F2B4 = -1;
        D_0072F2AC = 0;
        D_0072F2B0 = 0;
        D_0072F2B8 = 0.0f;
        D_0072F318 = 0.0f;
        D_0072F31C = 0;
        D_0072F320 = 0;
        D_0072F324 = 0;
        func_001309FC(D_006A5AAC, 99);
        func_00130BE8(D_006A5AAC);

        s32 track;
        s32 tries = 0;
        do {
            track = func_0036F508(D_00698E48, 0, 20);
            if (tries++ >= 120) {
                track = 0;
                break;
            }
        } while (!func_0012FF24(D_006A5AAC, track));
        func_00131870(D_006A5AA8, track);
        func_0038D268(func_00498A38(0), 0, 1, 0.4f);
        func_00125F60(func_00497C90(0), 0, D_006C7148, 0, -1.0f);
        func_00125E90(func_00497C90(0), 1);
        D_0072F2F0 = -1;
        D_0072F2F4 = 0;
        D_0072F32C = 0;
    }
    if (cinema()->InPhase(0)) {
        Table *table = func_002716BC();
        D_0072F328 = func_003713F8(table, D_006C6E60);
        if (func_00131920(D_006A5AA8))
            func_0026CD6C(0.6f);
    }
    if (cinema()->InPhase(1)) {
        void *pad = D_00699D38;
        if (D_0072F2AC >= 2)
            return;
        if (D_0072F2AC == 0)
            return;
        if (D_0072F2F0 == -1) {
            if (func_0038AA78(pad, 0) == 5) {
                if (D_0072F2AC == 0) {
                    D_0072F2B8 = 1.0f;
                } else if (D_0072F2B0 == 2) {
                    func_00362178(D_006C6E80);
                    openDialog(D_006C6EA0);
                } else if (!D_0072F328 & (D_0072F2B0 == 1)) {
                    func_00362178(D_006C6EC0);
                } else {
                    func_00362178(D_006C6EE0);
                    func_00125E90(func_00497C90(0), 8);
                    D_0072F2AC = 2;
                    func_0026CCF0(0.4f);
                }
            } else if (func_0038AA78(pad, 0) == 6) {
                func_00362178(D_006C6F00);
                openDialog(D_006C6F20);
                D_0072F2B0 = 2;
            } else if (func_0038AA78(pad, 4) == 1) {
                if (!D_0072F328) {
                    if (D_0072F2B0 == 2) {
                        func_00362178(D_006C6F40);
                        D_0072F2B0 = 0;
                    }
                } else if (D_0072F2B0 != 0) {
                    func_00362178(D_006C6F60);
                    --D_0072F2B0;
                }
            } else if (func_0038AA78(pad, 4) == 2) {
                if (!D_0072F328) {
                    if (D_0072F2B0 == 0) {
                        func_00362178(D_006C6F80);
                        D_0072F2B0 = 2;
                    }
                } else if (D_0072F2B0 != 2) {
                    func_00362178(D_006C6FA0);
                    ++D_0072F2B0;
                }
            }
        } else {
            func_0038CCB0(D_0072F2F4);
            func_0038CC98(D_0072F2F4);
            if (func_0038AA78(pad, 0) == 5) {
                func_0038B048(D_0072F2A4, D_0072F2F0);
                D_0072F2F0 = -1;
                func_00362178(D_006C6FC0);
                if (func_0038CC8C(D_0072F2F4)) {
                    D_0072F2AC = 2;
                    func_0026CCF0(0.4f);
                } else {
                    D_0072F2B4 = -1;
                }
                Cursor *cursor = D_0072F2F4;
                if (cursor) {
                    func_0038C7A0(cursor);
                    _ZdlPv(cursor);
                }
            } else if (func_0038AA78(pad, 0) == 6) {
                func_0038CB90(D_0072F2F4, 1, 0.2f);
                func_00362178(D_006C6FE0);
            } else if (func_0038AA78(pad, 0) == 3) {
                func_0038CB90(D_0072F2F4, 0, 0.2f);
                func_00362178(D_006C7000);
            } else if (func_0038AA78(pad, 0) == 4) {
                func_0038CB90(D_0072F2F4, 1, 0.2f);
                func_00362178(D_006C7020);
            }
        }
        func_0012C010();
    }
    if (cinema()->InPhase(2)) {
        f32 x = -sinf(D_0072F2A0) * 10.0f;
        f32 z = -cosf(D_0072F2A0) * 10.0f;
        D_0072F290[0].set(x);
        D_0072F290[1] = 8.0f;
        D_0072F290[2] = z;
        /* matching device: one-iteration loop, as in the camera track copies of the neighbouring callbacks. */
        for (s32 i = 0; i < 1; ++i)
            func_001158B8(D_006A5AA0, D_0072F290.q);
        if (D_0072F2A0 >= 6.2794f)
            D_0072F2A0 -= 6.28f;
        else
            D_0072F2A0 += 0.0012f;

        func_0038D9CC(D_0072F288, 8);
        film(D_006C7150);
        film(D_006C7168);
        film(D_006C7180);
        film(D_006C7198);
        film(D_006C71B0);
        film(D_006C71C8);
        film(D_006C71E0);
        film(D_006C71F8);
        film(D_006C7210);
        film(D_006C7228);
        film(D_006C7240);
        film(D_006C7258);
        film(D_006C7270);
        film(D_006C7288);
        film(D_006C72A0);
        film(D_006C72B8);
        film(D_006C72D0);
        film(D_006C72E8);
        if (D_0072F318 >= 360.0f)
            D_0072F318 -= 360.0f;
        else
            D_0072F318 += 1.0f;
        func_0038F028(D_0072F288, D_0072F300[0], D_0072F318 <? 60.0f);
        func_0038F028(D_0072F288, D_0072F300[1], D_0072F318 <? 60.0f);
        func_0038F028(D_0072F288, D_0072F300[2], D_0072F318 <? 60.0f);
        func_0038F028(D_0072F288, D_0072F300[3], D_0072F318 <? 60.0f);
        func_0038F028(D_0072F288, D_0072F300[4], D_0072F318 <? 60.0f);
        func_0038F028(D_0072F288, D_0072F300[5], D_0072F318 <? 60.0f);
        func_0038F180(D_0072F288, D_0072F2F8, D_0072F31C);
        if (D_0072F328) {
            func_0038DAC8(D_0072F288, func_0038E4BC(D_0072F288, D_006C7300), 8);
        } else {
            func_0038DAC8(D_0072F288, D_0072F2C8[1], 8);
            func_0038DAC8(D_0072F288, D_0072F2D8[1], 8);
        }
        if (D_0072F2C0 >= 60.0f)
            D_0072F2C0 -= 60.0f;
        else
            D_0072F2C0 += 0.5f;
        func_0038DBF8(D_0072F288, 0, D_0072F2B8);

        if (D_0072F2AC == 0) {
            func_0038F180(D_0072F288, D_0072F2C8[0], D_0072F320);
            func_0038F180(D_0072F288, D_0072F2C8[1], D_0072F320);
            func_0038F180(D_0072F288, D_0072F2C8[2], D_0072F320);
            func_0038F180(D_0072F288, D_0072F2D8[0], D_0072F320);
            func_0038F180(D_0072F288, D_0072F2D8[1], D_0072F320);
            func_0038F180(D_0072F288, D_0072F2D8[2], D_0072F320);
            if (D_0072F2B8 >= 1.0f)
                D_0072F2B8 = 1.0f;
            else
                D_0072F2B8 += 0.016f;
            if (D_0072F31C >= 19)
                D_0072F31C = 20;
            else
                ++D_0072F31C;
            if (D_0072F320 >= 39)
                D_0072F320 = 40;
            else
                ++D_0072F320;
            if (!func_0026CC60() && D_0072F2B8 >= 1.0f)
                D_0072F2AC = 1;
        } else if (D_0072F2AC == 2) {
            if (D_0072F2B8 <= 0.0f) {
                D_0072F2B8 = 0.0f;
                D_0072F2AC = 3;
            } else {
                D_0072F2B8 -= 0.016f;
            }
            if (D_0072F31C < 2)
                D_0072F31C = 0;
            else
                --D_0072F31C;
            if (D_0072F320 < 2)
                D_0072F320 = 0;
            else
                --D_0072F320;
            func_0038F180(D_0072F288, D_0072F2C8[0], D_0072F320);
            func_0038F180(D_0072F288, D_0072F2C8[1], D_0072F320);
            func_0038F180(D_0072F288, D_0072F2C8[2], D_0072F320);
            func_0038F180(D_0072F288, D_0072F2D8[0], D_0072F320);
            func_0038F180(D_0072F288, D_0072F2D8[1], D_0072F320);
            func_0038F180(D_0072F288, D_0072F2D8[2], D_0072F320);
            switch (D_0072F2B0) {
            case 0:
                func_0038F180(D_0072F288, D_0072F2C8[0], 40.0f);
                func_0038F180(D_0072F288, D_0072F2D8[0], 40.0f);
                break;
            case 1:
                func_0038F180(D_0072F288, D_0072F2C8[1], 40.0f);
                func_0038F180(D_0072F288, D_0072F2D8[1], 40.0f);
                break;
            case 2:
                func_0038F180(D_0072F288, D_0072F2C8[2], 40.0f);
                func_0038F180(D_0072F288, D_0072F2D8[2], 40.0f);
                break;
            }
        } else {
            func_0038F180(D_0072F288, D_0072F2C8[0], 40.0f);
            func_0038F180(D_0072F288, D_0072F2C8[1], 40.0f);
            func_0038F180(D_0072F288, D_0072F2C8[2], 40.0f);
            func_0038F180(D_0072F288, D_0072F2D8[0], 40.0f);
            func_0038F180(D_0072F288, D_0072F2D8[1], 40.0f);
            func_0038F180(D_0072F288, D_0072F2D8[2], 40.0f);
        }

        func_0038F8EC(D_0072F288, D_0072F2C8[0], 0.0f, 1.0f, 1.0f);
        func_0038F8EC(D_0072F288, D_0072F2C8[1], 0.0f, 1.0f, 1.0f);
        func_0038F8EC(D_0072F288, D_0072F2C8[2], 0.0f, 1.0f, 1.0f);
        func_0038F8EC(D_0072F288, D_0072F2D8[0], 0.0f, 1.0f, 1.0f);
        func_0038F8EC(D_0072F288, D_0072F2D8[1], 0.0f, 1.0f, 1.0f);
        func_0038F8EC(D_0072F288, D_0072F2D8[2], 0.0f, 1.0f, 1.0f);
        switch (D_0072F2B0) {
        case 0:
            func_0038F8EC(D_0072F288, D_0072F2C8[0], D_0072F324, 1.0f, 1.0f);
            func_0038F8EC(D_0072F288, D_0072F2D8[0], D_0072F324, 1.0f, 1.0f);
            break;
        case 1:
            func_0038F8EC(D_0072F288, D_0072F2C8[1], D_0072F324, 1.0f, 1.0f);
            func_0038F8EC(D_0072F288, D_0072F2D8[1], D_0072F324, 1.0f, 1.0f);
            break;
        case 2:
            func_0038F8EC(D_0072F288, D_0072F2C8[2], D_0072F324, 1.0f, 1.0f);
            func_0038F8EC(D_0072F288, D_0072F2D8[2], D_0072F324, 1.0f, 1.0f);
            break;
        }
        if (D_0072F324 >= 65)
            D_0072F324 = 45;
        else
            ++D_0072F324;
        switch (D_0072F2B0) {
        case 0:
            func_0038F5D4(D_0072F288, D_0072F2C8[0], 0.0f);
            func_0038F5D4(D_0072F288, D_0072F2C8[1], 1.0f);
            func_0038F5D4(D_0072F288, D_0072F2C8[2], 1.0f);
            break;
        case 1:
            func_0038F5D4(D_0072F288, D_0072F2C8[0], 1.0f);
            func_0038F5D4(D_0072F288, D_0072F2C8[1], 0.0f);
            func_0038F5D4(D_0072F288, D_0072F2C8[2], 1.0f);
            break;
        case 2:
            func_0038F5D4(D_0072F288, D_0072F2C8[0], 1.0f);
            func_0038F5D4(D_0072F288, D_0072F2C8[1], 1.0f);
            func_0038F5D4(D_0072F288, D_0072F2C8[2], 0.0f);
            break;
        }

        if ((D_0072F2B4 != D_0072F2B0) & (D_0072F2F0 == -1)) {
            if (D_0072F2B0 == 1) {
                if (D_0072F2EC == 4)
                    D_0072F2EC = 1;
                else
                    ++D_0072F2EC;
            }
            switch (D_0072F2B0) {
            case 0:
                func_0038B5C0(D_0072F2A4, D_0072F2A8, D_006C7318, D_006C7328, D_006C7040);
                break;
            case 1:
                func_0038B5C0(D_0072F2A4, D_0072F2A8, D_006C7318, D_006C7348, D_006C7060);
                break;
            case 2:
                func_0038B5C0(D_0072F2A4, D_0072F2A8, D_006C7318, D_006C7338, D_006C7080);
                break;
            }
        }
        func_001E7510(func_003704E8(func_0038BB5C(D_0072F2A4, D_0072F2A8)), MakeVec4(0.190752f, 0.820947f, 0.0f, 0.0f));
        func_001E3F58(func_003704E8(func_0038BB5C(D_0072F2A4, D_0072F2A8)), 1);
        D_0072F2B4 = D_0072F2B0;
        func_0038D9CC(D_0072F28C, 8);
        func_0038EFC8(D_0072F28C, D_0072F2E4);
        func_0038F5D4(D_0072F28C, func_0038E4BC(D_0072F28C, D_006C7310), D_0072F2EC);
        func_0038EBB8(D_0072F28C, -0.23f, 0.04f);
        if (D_0072F2B0 == 1)
            if (D_0072F2E4 >= D_0072F2E8)
                D_0072F2E4 = 18.0f;
            else
                D_0072F2E4 += 1.0f;
        else if (D_0072F2E4 <= 3.0f)
            D_0072F2E4 = 0.0f;
        else
            D_0072F2E4 -= 3.0f;
    }
    if (cinema()->InPhase(3) && D_0072F2AC == 3) {
        func_0038D268(func_00498A38(0), 0, 0, 0.0f);
        func_001179A8(D_006A5AA4, 0);
        func_001179A8(D_006A5AA4, 1);
        func_001179A8(D_006A5AA4, 2);
        func_0038B048(D_0072F2A4, D_0072F2A8);
        func_0038D4FC(D_0072F288);
        deleteGroup(D_0072F288);
        func_0038D4FC(D_0072F28C);
        deleteGroup(D_0072F28C);
        func_00118CD8(D_006A5A9C);
        func_00288530(11);
        switch (D_0072F2B0) {
        case 0:
            func_0013296C(cinema(), func_00129148);
            break;
        case 1:
            func_0013296C(cinema(), func_00127134);
            break;
        case 2:
            func_00132974(cinema());
            break;
        }
        func_00125E90(func_00497C90(0), 8);
    }
}
