// Updates the five-part meter: fills the parts from the counter, moves the needle to its target,
// and pulses the colour of the parts that were just gained or lost.
#include "common.h"

struct Clock { u8 pad[4]; u16 frames; };

extern "C" {
s32 func_002366F0(void);
/* matching device: returns the clock pointer; the definition elsewhere returns a plain word. */
Clock *func_0029157C(void);
void func_0038F5D4(void *, s32, f32);
f32 func_0038DDF0(void *, s32);
void func_0038DBF8(void *, f32, u8);
void func_0038DEB0(void *, s32, u8, f32, f32, f32);
}

struct Meter {
    bool moving;
    union {
        struct {
            f32 target;
            f32 step;
            f32 time[5];
            s32 unused20;
            s32 count[5];
            s8 state[8];
            void *model;
            s32 node[5];
        };
        /* matching device: count[i] is word[i + 8] and node[i] is word[i + 16], addressed from one base. */
        s32 word[21];
    };
    inline __attribute__((always_inline)) void Color(s32 part, f32 r, f32 g, f32 b)
    {
        func_0038DEB0(model, part, 1, r, g, b);
    }
};

extern "C" void func_002AB40C(Meter *self)
{
    /* matching device: the three sections use separate copies of the pointer, pinned to their registers. */
    register Meter *me asm("$16") = self;
    if (func_002366F0())
        return;
    /* matching device: keeps the next copy after the early return. */
    __asm__("" : "+r"(me));
    register Meter *fill asm("$17") = me;
    Clock *clock = func_0029157C();
    s32 part = 0;
    {
        /* matching device: marks two registers as used while only the counter is live. No code is emitted. */
        register s32 hold1 asm("$18");
        register s32 hold2 asm("$19");
        __asm__ __volatile__("" : "=r"(hold1), "=r"(hold2));
    }
    u32 frames = clock->frames;
    u8 full = frames / 20;
    u32 rest = frames % 20;
    for (; part < 5; ++part) {
        if (part < full) {
            if (fill->time[part] <= 19.0f)
                func_0038F5D4(fill->model, fill->node[part], (s32)fill->time[part]);
            else
                func_0038F5D4(fill->model, fill->node[part], 0.0f);
        } else if (part == full && rest) {
            if (rest < 6)
                func_0038F5D4(fill->model, fill->node[part], 3.0f);
            else if (rest < 11)
                func_0038F5D4(fill->model, fill->node[part], 2.0f);
            else if (rest < 16)
                func_0038F5D4(fill->model, fill->node[part], 1.0f);
            else
                func_0038F5D4(fill->model, fill->node[part], 1.0f);
        } else {
            func_0038F5D4(fill->model, fill->node[part], 4.0f);
        }
        if (fill->time[part] >= 240.0f)
            fill->time[part] = 5.0f;
        else
            fill->time[part] += 0.5f;
    }

    register Meter *move asm("$16") = fill;
    if (move->moving) {
        f32 now = func_0038DDF0(move->model, 0);
        if ((s32)(move->target * 100.0f) == (s32)(now * 100.0f)) {
            move->moving = false;
        } else {
            if (move->target <= now) {
                if (now <= move->target + move->step)
                    now = 0.0f;
                else
                    now -= move->step;
            } else {
                if (move->target - move->step <= now)
                    now = move->target;
                else
                    now += move->step;
            }
            func_0038DBF8(move->model, now, 0);
        }
    }

    Meter *pulse = move;
    s32 i = 0;
    {
        /* matching device: marks one register as used while the counter is live. No code is emitted. */
        register s32 hold asm("$16");
        __asm__ __volatile__("" : "=r"(hold));
    }
    for (; i < 5; ++i) {
        if (pulse->state[i] == 1) {
            s32 phase = pulse->word[i + 8] % 10;
            if (phase >= 9)
                pulse->Color(pulse->word[i + 16], 2.0f, 1.6f, 1.6f);
            else if (phase >= 7)
                pulse->Color(pulse->word[i + 16], 1.0f, 0.6f, 0.6f);
            else
                pulse->Color(pulse->word[i + 16], 1.0f, 1.0f, 1.0f);
        } else if (pulse->state[i] == 2) {
            s32 phase = pulse->word[i + 8] % 10;
            if (phase >= 9)
                pulse->Color(pulse->word[i + 16], 2.0f, 2.0f, 2.0f);
            else if (phase >= 8)
                pulse->Color(pulse->word[i + 16], 1.4f, 1.8f, 1.8f);
            else
                pulse->Color(pulse->word[i + 16], 1.0f, 1.0f, 1.0f);
        }
        if (pulse->state[i]) {
            if (pulse->word[i + 8] >= 180) {
                pulse->word[i + 8] = 0;
                pulse->state[i] = 0;
            } else {
                pulse->word[i + 8]++;
            }
        }
    }
}
