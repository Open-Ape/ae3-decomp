#include "m2c_ee_packed.h"

static inline s32 isZero(s128 value)
{
    m2c_ee_v4si words = __builtin_mips5900_pceqw((m2c_ee_v4si)value, (m2c_ee_v4si)(s128)0);
    s128 packed = m2c_ee_ppach(0, (s128)words);
    s64 bits = packed;
    s64 inverse;
    s32 result;
    /* matching device: invert and test the packed flags in separate instructions. */
    asm("nor %0,$0,%1" : "=r"(inverse) : "r"(bits));
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inverse));
    return result;
}

struct Name {
    s128 lo, hi;
    bool isEmpty() const { return isZero(lo) && isZero(hi); }
};
struct Stage { Name name; u8 pad20[32]; };
struct State { void (*update)(); bool init; };
struct Panel { s32 group; };

extern "C" {
extern State D_006926F0;
extern Panel *D_006926F8;
extern void *D_006926FC;
extern u8 D_0073FF24;
extern s32 D_0073FF28;
extern bool D_0073FF38, D_0073FF39;
extern s32 D_0073FF3C;
extern f32 D_0073FF40, D_0073FF44;
extern Stage D_0073FF50[];
extern Name D_00740650;
extern f32 D_00740670, D_00740674;
extern s32 D_00740678;
extern f32 D_00740680, D_00740684;
extern s32 D_00740688;
extern const Name D_006F7870, D_006F78F0;
extern const char D_006F7890[], D_006F78A0[];
s32 sprintf(char *, const char *, ...) throw();
void func_002559AC(const char *);
void Octaword_fromText(Name *, const char *);
void func_00208360(const Name &, s32);
void func_002083E8(const Name &, s32);
void func_00202DE8(f32, f32);
s32 func_00362178(const Name &);
void func_0026CDE0(f32);
f32 func_0038BEC8(State *, f32, f32, f32);
void func_0053D950(void *, f32);
void func_0053D8BC(void *, u8);
void func_0053D5E4(Panel *);
void func_0038DBF8(s32, f32, u8);
}

extern "C" void func_002B83B0()
{
    State *state = &D_006926F0;
    if (!state->init) {
        func_002559AC(D_006F7890);
        D_00740670 = 1.0f;
        D_00740674 = 0.1f;
        D_00740678 = 120;
        D_0073FF3C = 1;
        D_0073FF40 = 0.0f;
        D_0073FF44 = 0.0f;
        state->init = true;
    }
    if (D_00740670 <= 0.0f)
        D_00740670 = 0.0f;
    if (D_00740678 <= 0) {
        Name stage;
        char text[32];
        Name temp;
        sprintf(text, D_006F78A0, &D_0073FF50[D_0073FF28]);
        Octaword_fromText(&temp, text);
        stage = temp;
        if (!D_00740650.isEmpty())
            func_002083E8(D_00740650, 1);
        else
            func_00208360(stage, 0);
        D_0073FF24 = 1;
        D_0073FF3C = 0;
    }
    if (D_00740678 == 60)
        func_00202DE8(0.0f, 0.5f);
    if (D_00740678 == 50) {
        Name cue = D_006F7870;
        func_00362178(cue);
    }
    if (D_00740678 == 40)
        func_0026CDE0(0.3f);
    if (D_00740670 <= 0.4f) {
        D_00740678--;
        D_0073FF40 = D_00740674;
        D_0073FF44 = D_00740674;
        D_00740674 *= 1.08f;
    }
    D_00740670 = func_0038BEC8(&D_006926F0, D_00740670, 0.06f, 0.0f);
}

extern "C" void func_002B8930()
{
    State *state = &D_006926F0;
    if (!state->init) {
        func_002559AC(D_006F7890);
        D_00740680 = 1.0f;
        D_00740684 = 0.1f;
        D_00740688 = 120;
        D_0073FF3C = 1;
        D_0073FF40 = 0.0f;
        D_0073FF44 = 0.0f;
        state->init = true;
    }
    if (D_00740680 <= 0.0f)
        D_00740680 = 0.0f;
    if (D_00740688 <= 0) {
        Name stage;
        char text[32];
        Name temp;
        sprintf(text, D_006F78A0, &D_0073FF50[D_0073FF28]);
        Octaword_fromText(&temp, text);
        stage = temp;
        if (!D_00740650.isEmpty())
            func_002083E8(D_00740650, 1);
        else if (D_0073FF38)
            func_00208360(stage, 3);
        else if (D_0073FF39)
            func_00208360(stage, 4);
        else
            func_00208360(stage, 0);
        D_0073FF24 = 1;
        D_0073FF3C = 0;
    }
    if (D_00740688 == 60)
        func_00202DE8(0.0f, 0.5f);
    if (D_00740688 == 55) {
        Name cue = D_006F78F0;
        func_00362178(cue);
    }
    if (D_00740688 == 40)
        func_0026CDE0(0.3f);
    if (D_00740680 <= 0.4f) {
        D_00740688--;
        D_0073FF40 = D_00740684;
        D_0073FF44 = D_00740684;
        D_00740684 *= 1.08f;
    }
    func_0053D950(D_006926FC, D_00740680);
    func_0053D8BC(D_006926FC, 0);
    func_0053D5E4(D_006926F8);
    func_0038DBF8(D_006926F8->group, D_00740680, 0);
    D_00740680 = func_0038BEC8(&D_006926F0, D_00740680, 0.06f, 0.0f);
}
