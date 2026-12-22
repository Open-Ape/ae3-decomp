#include "common.h"

/* Inferred from the stage lookup, menu calls and animation loops. */
struct Name { s128 lo, hi; };
struct Stage { Name name; u8 pad20[32]; };
struct Request { s32 first, second; Name name; };
struct State { void (*update)(); bool init; };
struct Panel { s32 group; f32 width, frame, offset[3]; };
struct Counter { s32 group; f32 width, frame, offset[6]; s32 ids[9]; bool single; };
struct Label { s32 group; f32 offset; };
struct Timer { s32 group; f32 scale; u8 pad8[40]; f32 offset[10]; s32 time; f32 alpha; };
struct Arrows { s32 group, pad4; f32 width, frame; };
struct Save { u8 pad[20]; f32 value; };

extern "C" {
extern State D_006926F0;
extern Panel *D_006926F8;
extern void *D_006926FC;
extern Counter *D_00692700;
extern Label *D_00692704;
extern Timer *D_00692708;
extern void *D_0069270C;
extern Arrows *D_00692710;
extern Save D_00649910;
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
#else
extern bool D_00647930;
#endif
extern s32 D_0073FF28, D_0073FF2C, D_0073FF30, D_0073FF34;
extern bool D_0073FF38, D_0073FF39, D_0074067C, D_00740698;
extern Stage D_0073FF50[];
extern Name D_00740650;
extern s32 D_00740690;
extern f32 D_00740694;
extern char D_00699D38[], D_006F78A0[], D_006F7B00[], D_006F7B08[], D_006F7B10[];
extern Name D_006F7940, D_006F7960, D_006F7980, D_006F79A0, D_006F79C0, D_006F79E0;
extern Name D_006F7A00, D_006F7A20, D_006F7A40, D_006F7A60, D_006F7A80, D_006F7AA0;
extern Name D_006F7AC0, D_006F7AE0;
void func_0053D8BC(void *, u8);
void func_0053D950(void *, f32);
void func_0053D5E4(Panel *);
void func_0053DF24(Counter *);
void func_0053E198(Counter *);
void func_0053E284(Timer *);
void func_0053E5F8(Timer *);
void func_0053E978(void *);
void func_0053E6D0(void *, f32);
void func_0053EC64(Arrows *);
void func_0038D9CC(s32, s32);
void func_0038DBF8(s32, f32, u8);
void func_0038EFC8(s32, f32);
void func_0038FB6C(s32, f32, f32);
f32 func_0038BEB0(State *, f32, f32, f32);
s32 func_0038AA78(void *, s32);
void *func_002716BC();
void func_003714A0(Name *, void *, const Name *);
void func_003714F4(void *, const Name *, const Name *);
s32 strcmp(const char *, const char *) throw();
s32 sprintf(char *, const char *, ...) throw();
s32 func_00362178(const Name &);
void func_0035AB88(Name *, const char *);
void func_00235560(Request *, const Name *);
void func_0023579C(Request *);
void func_0038BE60(State *, void (*)());
void func_002B88DC();
void func_002B8930();
void func_002B8C10();
s32 func_0025C9E0(void *, u8);
s32 func_0025C8D0(void *, u8);
}

/* matching device: share the tail of the two inlined direction changes. */
static inline __attribute__((always_inline)) void changeStage(Name &temp, const Name *sound,
                                                             s32 step, bool changed)
{
    s32 next = D_0073FF28 + step;
    /* matching device: both directions enter the common tail with the low half in t5. */
    register s128 lo asm("t5") = sound->lo;
    /* matching device: keep the sound address in t6 for the high load. */
    register const Name *cursor asm("t6") = sound;
    s128 hi;
    /* matching device: form the flag address before the high load and defer
       both stores and the call argument until after it. */
    asm("lq %0,16(%3)" : "=r"(hi), "+r"(next), "+r"(lo)
        : "r"(cursor), "m"(cursor->hi), "m"(D_00740698) : "a0");
    D_0073FF28 = next;
    D_00740698 = changed;
    temp.lo = lo;
    temp.hi = hi;
}

extern "C" void func_002B8D34()
{
    Name progress, result, key, temp;
    Request request;
    State *state = &D_006926F0;
    if (!state->init) {
        D_00740690 = 0;
        D_00740694 = 0.0f;
        D_00740698 = true;
        func_0053D8BC(D_006926FC, 1);
        state->init = true;
    }

    func_0053D950(D_006926FC, D_00740694);
    func_0053D8BC(D_006926FC, 0);
    func_0053D5E4(D_006926F8);
    func_0038DBF8(D_006926F8->group, D_00740694, 0);
    func_0053DF24(D_00692700);
    func_0053E198(D_00692700);

    /* matching device: keep the label in s0 across the group calls. */
    register Label *label asm("s0") = D_00692704;
    func_0038D9CC(label->group, 8);
    func_0038EFC8(label->group, D_0073FF28);
    label = D_00692704;
    func_0038FB6C(label->group, 1.0f - label->offset, 3.0f);
    func_0038DBF8(label->group, 1.0f - label->offset, 0);
    label->offset *= 0.56f;
    func_0053E284(D_00692708);
    func_0053E5F8(D_00692708);
    func_0053E978(D_0069270C);
    func_0053E6D0(D_0069270C, D_00740694);
    func_0053EC64(D_00692710);
    Arrows *arrows = D_00692710;
    if (arrows->width <= arrows->frame)
        arrows->frame = 0;
    else
        arrows->frame += 1.0f;
    f32 step = 0.08f;
    f32 alpha = func_0038BEB0(&D_006926F0, D_00740694, step, 1.0f);
    D_00740694 = alpha;

    if (func_0038AA78(D_00699D38, 0) == 5) {
        void *table = func_002716BC();
        Name *lookupKey = &key;
        Name *out = &result;
        key = D_006F7940;
        func_003714A0(out, table, lookupKey);
        progress = result;
        if (strcmp((const char *)&progress, D_006F7B00) == 0) {
            if ((D_0073FF28 == 24) | (D_0073FF28 == 26)) {
                key = D_006F7960;
                func_00362178(key);
                return;
            }
        }
        switch (D_0073FF28) {
        case 24:
            if (strcmp((const char *)&progress, D_006F7B08) != 0) {
                key = D_006F7980;
                func_00362178(key);
                return;
            }
            break;
        case 17:
            if ((strcmp((const char *)&progress, D_006F7B10) != 0) &
                (strcmp((const char *)&progress, D_006F7B00) != 0)) {
                key = D_006F79A0;
                func_00362178(key);
                return;
            }
            /* Fall through to the completion test. */
        case 3:
        case 8:
        case 12:
        case 21:
        case 26:
        case 27:
            if (func_0025C9E0(&D_0073FF50[D_0073FF28], 0) ==
                func_0025C8D0(&D_0073FF50[D_0073FF28], 0)) {
                key = D_006F79C0;
                func_00362178(key);
                return;
            }
            break;
        }

        key.hi = D_006F79E0.hi;
        key.lo = D_006F79E0.lo;
        func_00362178(key);
        sprintf((char *)&result, D_006F78A0, &D_0073FF50[D_0073FF28]);
        func_0035AB88(&temp, (char *)&result);
        key = temp;
        func_00235560(&request, &key);
        if (request.first) {
            D_0073FF30 = request.first;
            func_0023579C(&request);
            D_0074067C = true;
            D_00740650 = request.name;
            func_0038BE60(&D_006926F0, func_002B88DC);
        } else if (request.second) {
            D_0073FF34 = request.second;
            if (D_00649910.value < 100.0f)
                D_00649910.value = 100.0f;
            func_0023579C(&request);
            D_00740650 = request.name;
            D_0074067C = false;
            func_0038BE60(&D_006926F0, func_002B88DC);
        } else {
            D_0073FF38 = false;
            D_0073FF39 = false;
            func_0038BE60(&D_006926F0, func_002B8930);
            temp.lo = 0;
            temp.hi = temp.lo;
            D_00740650 = temp;
        }
    } else if (func_0038AA78(D_00699D38, 0) == 9) {
        void *table = func_002716BC();
        result.hi = D_006F7A00.hi;
        result.lo = D_006F7A00.lo;
        func_003714A0(&key, table, &result);
        temp = key;
        const char *text = (const char *)&temp;
        if ((strcmp(text, D_006F7B00) == 0) & (D_0073FF28 == 27) &
            (func_0025C8D0(&D_0073FF50[27], 0) == 0)) {
            goto refresh;
        }
        if ((strcmp(text, D_006F7B00) == 0) | (D_0073FF28 != D_0073FF2C)) {
            D_0073FF38 = true;
            D_0073FF39 = false;
            func_0038BE60(&D_006926F0, func_002B8930);
            key = D_006F7A20;
            func_00362178(key);
            key.lo = 0;
            key.hi = 0;
            D_00740650 = key;
        }
    } else if (func_0038AA78(D_00699D38, 0) == 10) {
        void *table = func_002716BC();
        result = D_006F7A40;
        func_003714A0(&key, table, &result);
        temp = key;
        if (func_0025C9E0(&D_0073FF50[D_0073FF28], 0) ==
            func_0025C8D0(&D_0073FF50[D_0073FF28], 0) &&
            strcmp((const char *)&temp, D_006F7B00) == 0) {
            D_0073FF39 = true;
            D_0073FF38 = false;
            func_0038BE60(&D_006926F0, func_002B8930);
            key = D_006F7A60;
            func_00362178(key);
            key.lo = 0;
            key.hi = 0;
            D_00740650 = key;
        }
    } else if (func_0038AA78(D_00699D38, 0) == 6) {
        temp = D_006F7A80;
        func_00362178(temp);
        void *table = func_002716BC();
        temp = D_006F7AA0;
        func_003714F4(table, &temp, &D_0073FF50[D_0073FF28].name);
        func_0038BE60(&D_006926F0, func_002B8C10);
    } else {
        /* matching device: share the true value across both direction checks. */
        bool changed = true;
        if (func_0038AA78(D_00699D38, 4) == 3) {
#ifdef VERSION_SCPS_15096
            if ((D_006354CC ^ 1) == 0)
#else
            if (D_00647930)
#endif
                return;
            if (D_0073FF28 != 0) {
                changeStage(temp, &D_006F7AC0, -1, changed);
                func_00362178(temp);
            }
        } else if (func_0038AA78(D_00699D38, 4) == 4) {
#ifdef VERSION_SCPS_15096
            if ((D_006354CC ^ 1) == 0)
#else
            if (D_00647930)
#endif
                return;
            if (D_0073FF28 < D_0073FF2C) {
                changeStage(temp, &D_006F7AE0, 1, changed);
                func_00362178(temp);
            }
        }
    }
refresh:
    if (D_00740698) {
        Panel *panel = D_006926F8;
        panel->offset[0] = 0.30f;
        panel->offset[1] = 0.34f;
        panel->offset[2] = 0.38f;
        Counter *counter = D_00692700;
        for (int i = 0; i < 6; ++i) {
            /* matching device: keep the scaled byte index after the counter base. */
            asm("" : "+r"(i));
            *(f32 *)((u32)counter->offset + (i << 2)) = i * 0.10f + 0.54f;
        }
        counter->single = false;
        D_00692704->offset = 1.0f;
        D_00692710->frame = 0.0f;
        Timer *timer = D_00692708;
        for (int i = 0; i < 10; ++i)
            timer->offset[i] = i * 0.10f + 0.70f;
        timer->time = 0;
        timer->scale = 1.0f;
        timer->alpha = 1.0f;
        D_00740698 = false;
    }
}
