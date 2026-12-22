#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

/* A position read back one lane at a time. */
struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    s32 w;
    /* matching device: read the low word. */
    __asm__("sll %0,%1,0" : "=r"(w) : "r"(t));
    union { s32 w; f32 f; } u;
    u.w = w;
    return u.f;
}

struct Name {
    s128 lo, hi;
};

/* A stored option: the lookup returns the raw word, read as a flag or as a number. */
union Value {
    s32 word;
    f32 number;
    bool flag;
};

struct Model;
struct Cursor;
struct Table;

/* Layout inferred from the model setup and the option rows; the frame counters are advanced at 0x002A73B4. */
struct Options {
    Cursor *cursor;
    s32 f4;
    Model *models[8];
    f32 lengths[8];
    f32 frames[8];
    s32 leftId[2];
    s32 rightId[2];
    f32 leftScale, leftStep;
    f32 rightScale, rightStep;
    f32 phaseX, phaseY;
    s32 topId[7];
    f32 top[10];
    f32 reset[2];
    s32 soundId[6];
    f32 output[3];
    f32 bgm[10];
    f32 se[10];
    f32 listen[2];
    s32 screenId[6];
    f32 axis[2];
    f32 wide[2];
    f32 decide;
    f32 bright;
    s32 page;
    s32 row;
    s32 f190[4];
    Model *entry[3];
    f32 entryLengths[3];
    f32 entryFrames[3];
    Model *exit[3];
    f32 exitLengths[3];
    f32 exitFrames[3];
};

extern "C" {
extern const Name D_006F5DA0, D_006F5DC0, D_006F5DE0, D_006F5E00, D_006F5E20, D_006F5E40, D_006F5E60, D_006F5E80;
extern const Name D_006F5EA0, D_006F5EC0, D_006F5EE0, D_006F5F00, D_006F5F20, D_006F5F40, D_006F5F60, D_006F5F80;
extern const Name D_006F5FA0, D_006F5FC0;
/* The strings and the two doubles are named rather than written as literals: with them in this object's .rodata
   the last float literal is followed by alignment padding instead of the next function's constant. */
extern const double D_006F6260, D_006F6268; /* 0.003f and 0.006f, widened */
extern const char D_006F4AA0[]; /* "stereo" */
extern const char D_006F4AA8[]; /* "monaural" */
extern const char D_006F4AB8[]; /* "dolby" */
extern const char D_006F4AC0[]; /* "camera" */
extern const char D_006F4AC8[]; /* "player" */
extern const char D_006F5FE0[]; /* "op_ans_000" */
extern const char D_006F5FF0[]; /* "op_ans_001" */
extern const char D_006F6000[]; /* "op_ans_010" */
extern const char D_006F6010[]; /* "op_ans_011" */
extern const char D_006F6020[]; /* "op_ans_020" */
extern const char D_006F6030[]; /* "op_ans_021" */
extern const char D_006F6040[]; /* "op_ans_030" */
extern const char D_006F6050[]; /* "op_ans_031" */
extern const char D_006F6060[]; /* "op_ans_040" */
extern const char D_006F6070[]; /* "op_ans_041" */
extern const char D_006F6080[]; /* "op_ans_100" */
extern const char D_006F6090[]; /* "op_ans_101" */
extern const char D_006F60A0[]; /* "op_ans_102" */
extern const char D_006F60B0[]; /* "bgmVol%02d" */
extern const char D_006F60C0[]; /* "seVol%02d" */
extern const char D_006F60D0[]; /* "op_ans_130" */
extern const char D_006F60E0[]; /* "op_ans_131" */
extern const char D_006F60F0[]; /* "op_ans_200" */
extern const char D_006F6100[]; /* "op_ans_201" */
extern const char D_006F6110[]; /* "op_ans_210" */
extern const char D_006F6120[]; /* "op_ans_211" */
extern const char D_006F6130[]; /* "posDecideName" */
extern const char D_006F6140[]; /* "posDecideBase" */
extern const char D_006F6150[]; /* "posButtonCross" */
extern const char D_006F6160[]; /* "posButtonCircle" */
extern const char D_006F6170[]; /* "brightDecideName" */
extern const char D_006F6188[]; /* "brightDecideBase" */
extern const char D_006F61A0[]; /* "brightButtonCross" */
extern const char D_006F61B8[]; /* "brightButtonCircle" */
extern const char D_006F61D0[]; /* "resetDecideName" */
extern const char D_006F61E0[]; /* "resetDecideBase" */
extern const char D_006F61F0[]; /* "resetButtonCross" */
extern const char D_006F6208[]; /* "resetButtonCircle" */
extern const char D_006F6220[]; /* "retDecideName" */
extern const char D_006F6230[]; /* "retDecideBase" */
extern const char D_006F6240[]; /* "retButtonCross" */
extern const char D_006F6250[]; /* "retButtonCircle" */
double sin(double);
double cos(double);
s32 strcmp(const char *, const char *) throw();
s32 sprintf(char *, const char *, ...) throw();
Table *func_002716BC();
/* matching device: the raw word is returned as a union; the definition elsewhere returns a plain word. */
Value func_003713F8(Table *, const Name &);
Name func_003714A0(Table *, const Name &);
void func_0038C44C(Cursor *, f32, f32, f32);
void func_0038D9CC(Model *, s32);
void func_0038DB5C(Model *, s32, f32);
void func_0038DC78(Model *, s32, f32, u8);
s32 func_0038E4BC(Model *, const char *);
void func_0038EC34(Model *, s32, f32, f32);
u128 func_0038EE1C(Model *, s32, s32);
void func_0038EFC8(Model *, f32);
void func_0038F10C(Model *, f32);
void func_0038F998(Model *, s32, f32, f32);
}

static inline void damp(f32 &v)
{
    /* matching device: keep the factor in its own register. */
    register f32 k asm("$f1") = 0.86f;
    v *= k;
}
static inline void dampFirst(f32 &v)
{
    /* matching device: keep the value in its own register. */
    register f32 k asm("$f0") = v;
    k *= 0.86f;
    v = k;
}
static inline f32 turned(f32 phase, f32 end, f32 step) { return phase >= end ? phase - end : phase + step; }
static inline void turnTo(f32 &out, f32 v, f32 end, f32 step) { out = v >= end ? v - end : v + step; }
/* matching device: the two phases are copied as different types, so the second load can pass the first store. */
struct Shift {
    f32 v;
};
struct Drift {
    f32 v;
};
static inline Value get(Table *table, Name key) { return func_003713F8(table, key); }
static inline bool has(Table *table, Name key) { return func_003713F8(table, key).flag; }
static inline Name lookup(Table *table, Name key)
{
    const Name &k = key;
    return func_003714A0(table, k);
}

static inline f32 swingX(f32 &p) { return sin(p) * D_006F6260; }
static inline f32 swingY(f32 &p) { return cos(p) * D_006F6268; }
/* The row that holds the current setting is lit, the others are dimmed. */
static inline void light(f32 &alpha)
{
    alpha *= 0.92f;
    if (alpha <= 1.0f)
        alpha = 1.0f;
}
static inline void dim(f32 &alpha)
{
    alpha *= 0.86f;
    if (alpha <= 0.5f)
        alpha = 0.5f;
}

extern "C" void func_002A5CD0(Options *self)
{
    for (s32 i = 0; i < 8; i++) {
        func_0038D9CC(self->models[i], 8);
        func_0038F10C(self->models[i], self->frames[i]);
    }

    f32 dx = swingX(self->phaseX);
    f32 dy = swingY(self->phaseY);
    f32 &px = self->phaseX;
    f32 x = turned(px, 3.14f, 0.2f);
    Shift sx;
    sx.v = x;
    *(Shift *)&px = sx;
    Drift dr = *(Drift *)&self->phaseY;
    f32 y = dr.v;
    turnTo(self->phaseY, y, 3.14f, 0.1f);

    if (self->page == 2) {
        func_0038F998(self->models[2], self->rightId[0], self->rightScale, self->rightScale + dy);
        func_0038F998(self->models[2], self->rightId[1], self->rightScale, self->rightScale);
        if (self->rightScale < 0.3f)
            self->rightScale = 0.0f;
        else
            self->rightScale -= self->rightStep;
    } else {
        func_0038F998(self->models[2], self->rightId[0], self->rightScale, self->rightScale);
        func_0038F998(self->models[2], self->rightId[1], self->rightScale, self->rightScale);
        func_0038EC34(self->models[2], self->rightId[0], -(dy + dx), 0.0f);
        func_0038EC34(self->models[2], self->rightId[1], -(dy + dx), 0.0f);
        {
            f32 at = self->rightScale;
            /* matching device: keep t6 busy while the constant is loaded. No code is emitted. */
            register s32 hold asm("$14");
            asm("" : "=r"(hold));
            f32 one = 1.0f;
            asm("" : : "r"(hold));
            if (at > one)
                self->rightScale -= self->rightStep;
            else if (at < one)
                self->rightScale += self->rightStep;
        }
    }
    dampFirst(self->rightStep);

    if ((self->page == 3) | (self->page == 6)) {
        func_0038F998(self->models[2], self->leftId[0], self->leftScale, self->leftScale);
        func_0038F998(self->models[2], self->leftId[1], self->leftScale, self->leftScale);
        if (self->leftScale < 0.3f)
            self->leftScale = 0.0f;
        else
            self->leftScale -= self->leftStep;
    } else {
        func_0038F998(self->models[2], self->leftId[0], self->leftScale, self->leftScale);
        func_0038F998(self->models[2], self->leftId[1], self->leftScale, self->leftScale);
        func_0038EC34(self->models[2], self->leftId[0], dy + dx, 0.0f);
        func_0038EC34(self->models[2], self->leftId[1], dy + dx, 0.0f);
        {
            f32 at = self->leftScale;
            /* matching device: keep t6 busy while the constant is loaded. No code is emitted. */
            register s32 hold asm("$14");
            asm("" : "=r"(hold));
            f32 one = 1.0f;
            asm("" : : "r"(hold));
            if (at > one)
                self->leftScale -= self->leftStep;
            else if (at < one)
                self->leftScale += self->leftStep;
        }
    }
    damp(self->leftStep);

    if (has(func_002716BC(), D_006F5DA0))
        light(self->top[0]);
    else
        dim(self->top[0]);
#ifdef VERSION_SCPS_15096
    func_0038DB5C(self->models[5], func_0038E4BC(self->models[5], D_006F5FE0), self->top[0]);
#else
    func_0038DB5C(self->models[5], func_0038E4BC(self->models[5], D_006F5FE0), 0.0f);
#endif
    if (!has(func_002716BC(), D_006F5DC0))
        light(self->top[1]);
    else
        dim(self->top[1]);
#ifdef VERSION_SCPS_15096
    func_0038DB5C(self->models[5], func_0038E4BC(self->models[5], D_006F5FF0), self->top[1]);
#else
    func_0038DB5C(self->models[5], func_0038E4BC(self->models[5], D_006F5FF0), 0.0f);
#endif
    if (has(func_002716BC(), D_006F5DE0))
        light(self->top[2]);
    else
        dim(self->top[2]);
    func_0038DB5C(self->models[5], func_0038E4BC(self->models[5], D_006F6000), self->top[2]);
    if (!has(func_002716BC(), D_006F5E00))
        light(self->top[3]);
    else
        dim(self->top[3]);
    func_0038DB5C(self->models[5], func_0038E4BC(self->models[5], D_006F6010), self->top[3]);
    if (has(func_002716BC(), D_006F5E20))
        light(self->top[4]);
    else
        dim(self->top[4]);
    func_0038DB5C(self->models[5], func_0038E4BC(self->models[5], D_006F6020), self->top[4]);
    if (!has(func_002716BC(), D_006F5E40))
        light(self->top[5]);
    else
        dim(self->top[5]);
    func_0038DB5C(self->models[5], func_0038E4BC(self->models[5], D_006F6030), self->top[5]);
    if (has(func_002716BC(), D_006F5E60))
        light(self->top[6]);
    else
        dim(self->top[6]);
    func_0038DB5C(self->models[5], func_0038E4BC(self->models[5], D_006F6040), self->top[6]);
    if (!has(func_002716BC(), D_006F5E80))
        light(self->top[7]);
    else
        dim(self->top[7]);
    func_0038DB5C(self->models[5], func_0038E4BC(self->models[5], D_006F6050), self->top[7]);
    if (has(func_002716BC(), D_006F5EA0))
        light(self->top[8]);
    else
        dim(self->top[8]);
    func_0038DB5C(self->models[5], func_0038E4BC(self->models[5], D_006F6060), self->top[8]);
    if (!has(func_002716BC(), D_006F5EC0))
        light(self->top[9]);
    else
        dim(self->top[9]);
    func_0038DB5C(self->models[5], func_0038E4BC(self->models[5], D_006F6070), self->top[9]);

    Name output;
    output = lookup(func_002716BC(), D_006F5EE0);
    if (strcmp(D_006F4AA0, (const char *)&output) == 0)
        light(self->output[0]);
    else
        dim(self->output[0]);
    func_0038DB5C(self->models[6], func_0038E4BC(self->models[6], D_006F6080), self->output[0]);
    if (strcmp(D_006F4AA8, (const char *)&output) == 0)
        light(self->output[1]);
    else
        dim(self->output[1]);
    func_0038DB5C(self->models[6], func_0038E4BC(self->models[6], D_006F6090), self->output[1]);
    if (strcmp(D_006F4AB8, (const char *)&output) == 0)
        light(self->output[2]);
    else
        dim(self->output[2]);
    func_0038DB5C(self->models[6], func_0038E4BC(self->models[6], D_006F60A0), self->output[2]);

    Name text;
    f32 volume = get(func_002716BC(), D_006F5F00).number + 0.01f;
    for (s32 i = 0; i < 10; i++) {
        if (i < (s32)(volume * 10.0f))
            light(self->bgm[i]);
        else
            dim(self->bgm[i]);
        sprintf((char *)&text, D_006F60B0, i);
        func_0038DB5C(self->models[6], func_0038E4BC(self->models[6], (char *)&text), self->bgm[i]);
    }
    volume = get(func_002716BC(), D_006F5F20).number + 0.01f;
    for (s32 i = 0; i < 10; i++) {
        /* matching device: keep t6 busy while the constant is loaded. No code is emitted. */
        register s32 hold asm("$14");
        asm("" : "=r"(hold));
        f32 ten = 10.0f;
        asm("" : "+f"(ten) : "r"(hold));
        if (i < (s32)(volume * ten))
            light(self->se[i]);
        else
            dim(self->se[i]);
        sprintf((char *)&text, D_006F60C0, i);
        func_0038DB5C(self->models[6], func_0038E4BC(self->models[6], (char *)&text), self->se[i]);
    }

    Name point;
    point = lookup(func_002716BC(), D_006F5F40);
    if (strcmp(D_006F4AC0, (const char *)&point) == 0)
        light(self->listen[0]);
    else
        dim(self->listen[0]);
    func_0038DB5C(self->models[6], func_0038E4BC(self->models[6], D_006F60D0), self->listen[0]);
    if (strcmp(D_006F4AC8, (const char *)&point) == 0)
        light(self->listen[1]);
    else
        dim(self->listen[1]);
    func_0038DB5C(self->models[6], func_0038E4BC(self->models[6], D_006F60E0), self->listen[1]);

    if (has(func_002716BC(), D_006F5F60))
        light(self->axis[0]);
    else
        dim(self->axis[0]);
    func_0038DB5C(self->models[7], func_0038E4BC(self->models[7], D_006F60F0), self->axis[0]);
    if (!has(func_002716BC(), D_006F5F80))
        light(self->axis[1]);
    else
        dim(self->axis[1]);
    func_0038DB5C(self->models[7], func_0038E4BC(self->models[7], D_006F6100), self->axis[1]);
    if (!has(func_002716BC(), D_006F5FA0))
        light(self->wide[0]);
    else
        dim(self->wide[0]);
    func_0038DB5C(self->models[7], func_0038E4BC(self->models[7], D_006F6110), self->wide[0]);
    if (has(func_002716BC(), D_006F5FC0))
        light(self->wide[1]);
    else
        dim(self->wide[1]);
    func_0038DB5C(self->models[7], func_0038E4BC(self->models[7], D_006F6120), self->wide[1]);

    if (self->page == 3) {
        if (self->row == 2)
            light(self->decide);
        else
            dim(self->decide);
    }
    func_0038DC78(self->models[7], func_0038E4BC(self->models[7], D_006F6130), self->decide, 0);
    func_0038DC78(self->models[7], func_0038E4BC(self->models[7], D_006F6140), self->decide, 0);
    func_0038DC78(self->models[7], func_0038E4BC(self->models[7], D_006F6150), self->decide, 0);
    func_0038DC78(self->models[7], func_0038E4BC(self->models[7], D_006F6160), self->decide, 0);
    if (self->page == 3) {
        if (self->row == 3)
            light(self->bright);
        else
            dim(self->bright);
    }
    func_0038DC78(self->models[7], func_0038E4BC(self->models[7], D_006F6170), self->bright, 0);
    func_0038DC78(self->models[7], func_0038E4BC(self->models[7], D_006F6188), self->bright, 0);
    func_0038DC78(self->models[7], func_0038E4BC(self->models[7], D_006F61A0), self->bright, 0);
    func_0038DC78(self->models[7], func_0038E4BC(self->models[7], D_006F61B8), self->bright, 0);

    if (self->row == (self->page == 0 || self->page == 1 ? 5 : 4))
        light(self->reset[0]);
    else
        dim(self->reset[0]);
    func_0038DC78(self->models[3], func_0038E4BC(self->models[3], D_006F61D0), self->reset[0], 0);
    func_0038DC78(self->models[3], func_0038E4BC(self->models[3], D_006F61E0), self->reset[0], 0);
    func_0038DC78(self->models[3], func_0038E4BC(self->models[3], D_006F61F0), self->reset[0], 0);
    func_0038DC78(self->models[3], func_0038E4BC(self->models[3], D_006F6208), self->reset[0], 0);
    if (self->row == (self->page == 0 || self->page == 1 ? 6 : 5))
        light(self->reset[1]);
    else
        dim(self->reset[1]);
    func_0038DC78(self->models[3], func_0038E4BC(self->models[3], D_006F6220), self->reset[1], 0);
    func_0038DC78(self->models[3], func_0038E4BC(self->models[3], D_006F6230), self->reset[1], 0);
    func_0038DC78(self->models[3], func_0038E4BC(self->models[3], D_006F6240), self->reset[1], 0);
    func_0038DC78(self->models[3], func_0038E4BC(self->models[3], D_006F6250), self->reset[1], 0);

    if (self->page == 5) {
        func_0038D9CC(self->entry[0], 8);
        func_0038EFC8(self->entry[0], self->entryFrames[0]);
        func_0038D9CC(self->entry[1], 8);
        func_0038EFC8(self->entry[1], self->entryFrames[1]);
        func_0038D9CC(self->entry[2], 8);
        func_0038EFC8(self->entry[2], self->entryFrames[2]);
    }
    if (self->page == 7) {
        func_0038D9CC(self->exit[0], 8);
        func_0038EFC8(self->exit[0], self->exitFrames[0]);
        func_0038D9CC(self->exit[1], 8);
        func_0038EFC8(self->exit[1], self->exitFrames[1]);
        func_0038D9CC(self->exit[2], 8);
        func_0038EFC8(self->exit[2], self->exitFrames[2]);
    }

    Model *model = self->models[3];
    s32 id = 0;
    if (self->page == 1) {
        if (self->row < 5)
            model = self->models[5];
        id = self->topId[self->row];
    } else if (self->page == 0) {
        if (self->row < 5)
            model = self->models[5];
        id = self->topId[self->row];
    } else if (self->page == 2) {
        if (self->row < 4)
            model = self->models[6];
        id = self->soundId[self->row];
    } else if (self->page == 3 || self->page == 6) {
        if (self->row < 4)
            model = self->models[7];
        id = self->screenId[self->row];
    }
    Vec4 pos;
    pos.q = func_0038EE1C(model, id, 4);
    if (self->cursor) {
        ElemRef y = pos[1];
        f32 fx = pos[0];
        func_0038C44C(self->cursor, fx, y, 0.64f);
    }
}
