/* Drive the enemy action steps: pick the next step, its timing ranges and the callback that runs it.
 * Names and meanings are inferred from the step table and its settings. */
#include "common.h"

/* Layout inferred from the callback stack and the two state tables. */
struct Actor;
struct Step;
typedef void (Actor::*Handler)(Step *);
struct Slot {
    Handler handler;
    Actor *owner;
    s32 pad;
};
struct Step {
    u8 pad[0x40];
    s32 cur;
    s32 n[8];
    s32 a[8][8];
    s32 b[8][8];
    s32 kind[8];
    Slot slot[8];
};

struct Settings {
    u8 pad[0x1c];
    f32 f1C, f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48, f4C;
    f32 f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74, f78, f7C, f80, f84;
};
struct Actor {
    u8 pad[0x248];
    f32 factor;
    u8 pad24C[0x290 - 0x24C];
    Actor *other;
    u8 pad294[12];
    s32 state;
    u8 pad2A4[12];
    s32 f2B0, f2B4, f2B8;
    Settings *params;
    u8 pad2C0[0x2D31 - 0x2C0];
    u8 active;
    u8 pad2D32[6];
    f32 timer;
    s32 tried, result, f2D44;
    f32 a, b, c;
    f32 *range;
    f32 local[2];
    u8 pad2D60[12];
    s32 count;
    /* matching device: member pointers refer to the three split callbacks. */
    void first(Step *) asm("ApeFistComputer_wait");
    /* matching device: bind the range callback to its original symbol. */
    void second(Step *) asm("ApeFistComputer_moveToRange");
    /* matching device: bind the third callback to its original symbol. */
    void third(Step *) asm("ApeFistComputer_playCombo");
};

extern "C" {
s32 Task_getStep(Step *);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_pushHandler(Step *);
void ApeFistChar_requestState(Actor *, s32, s32);
s32 ApeFistComputer_chooseCombo(Actor *, f32 **, s32);
f32 Random_nextFloat(void *);
extern f32 game_pictureTime;
extern f32 *D_00695040[], *D_00695058[], *D_00695088[], *D_006950D0[], *D_00695420[], *D_00695430[];
extern u8 gameRandom[];
}

static inline void push(Step *step, Handler h)
{
    u8 *old = (u8 *)step + step->cur * 16;
    Task_pushHandler(step);
    Handler copy = h;
    /* matching device: load the callback kind into t6 before reading the slot index. */
    register s32 kind asm("t6") = 2;
    s32 i = step->cur;
    asm("" : "+r"(i), "+r"(kind));
    step->kind[i] = kind;
    s32 k = step->n[i];
    s32 at = (i * 8 + k) * 4;
    /* matching device: read the previous owner after scaling the cell index. */
    asm("" : "+r"(old) : "r"(at));
    /* matching device: the volatile read stays before the two cell stores. */
    Actor *owner = (Actor *)*(volatile s32 *)(old + 0x28C);
    step->a[i][k] = 0;
    step->b[i][k] = 0;
    u8 *entry = (u8 *)step + i * 16;
    *(Actor **)(entry + 0x28C) = owner;
    *(s32 *)(entry + 0x284) = ((s32 *)&copy)[0];
    /* matching device: store the first callback word before reading the second. */
    asm("" : "+m"(((s32 *)&copy)[1]) : "m"(*(s32 *)(entry + 0x284)));
    *(s32 *)(entry + 0x288) = ((s32 *)&copy)[1];
}

static inline f32 *choose(Actor *self, f32 **ranges, s32 count)
{
    return ranges[ApeFistComputer_chooseCombo(self, ranges, count)];
}

static inline f32 *chooseScaled(Actor *self, f32 **ranges, f32 value)
{
    s32 n = (s32)value;
    if (!n)
        ++n;
    n = ApeFistComputer_chooseCombo(self, ranges, n);
    return ranges[n];
}

static inline void thirdRange(Actor *self, Step *step)
{
    self->a = self->params->f68;
    self->a += self->params->f6C * Random_nextFloat(gameRandom);
    self->c = self->params->f70;
    self->c += self->params->f74 * Random_nextFloat(gameRandom);
    push(step, &Actor::third);
}

static inline void startLocalRange(Actor *self, Step *step)
{
    self->b = self->params->f28;
    self->b += self->params->f2C * Random_nextFloat(gameRandom);
    self->c = self->params->f30;
    self->c += self->params->f34 * Random_nextFloat(gameRandom);
    push(step, &Actor::second);
}

static inline void retry(Actor *self, Step *step)
{
    Task_setStep(step, 12);
    self->a = self->params->f80;
    self->a += self->params->f84 * Random_nextFloat(gameRandom);
    self->c = 1.0f;
    self->range = chooseScaled(self, D_00695088, self->params->f7C * 6.0f);
    push(step, &Actor::third);
}

extern "C" void ApeFistComputer_think(Actor *self, Step *step)
{
    if (!self->active) {
        ApeFistChar_requestState(self, 1, -1);
        return;
    }
    switch (Task_getStep(step)) {
    case 0:
        Task_nextStep(step);
        break;
    case 1: {
        f32 r = Random_nextFloat(gameRandom);
        if (r < self->params->f20)
            Task_setStep(step, 4);
        else if (r < self->params->f20 + self->params->f1C)
            Task_setStep(step, 6);
        else
            Task_setStep(step, 2);
        break;
    }
    case 2:
        Task_nextStep(step);
        self->a = self->params->f50;
        self->a += self->params->f54 * Random_nextFloat(gameRandom);
        self->c = self->params->f58;
        self->c += self->params->f5C * Random_nextFloat(gameRandom);
        push(step, &Actor::first);
        break;
    case 3:
        if (self->result == 4)
            Task_setStep(step, 9);
        else
            Task_setStep(step, 1);
        break;
    case 4: {
        Task_nextStep(step);
        self->a = 0.0f;
        f32 low = self->params->f24;
        f32 high = low + 1.0f;
        self->range = self->local;
        /* matching device: compute the upper limit before storing either one. */
        asm("" : "+f"(low) : "f"(high));
        self->local[0] = low;
        self->local[1] = high;
        startLocalRange(self, step);
        break;
    }
    case 5:
        Task_setStep(step, 1);
        break;
    case 6:
        Task_nextStep(step);
        if (Random_nextFloat(gameRandom) < self->params->f64) {
            f32 r = Random_nextFloat(gameRandom);
            if (self->params->f64 * (self->count + 1.0f) * 0.1f < r) {
                self->range = chooseScaled(self, D_00695058, self->params->f60 * 11.0f);
            } else {
                s32 n = (s32)(self->params->f60 * 4.0f);
                if (!n)
                    ++n;
                self->count = 0;
                if (self->other && self->other->state == 4) {
                    n = ApeFistComputer_chooseCombo(self, D_00695430, n);
                    self->range = D_00695430[n];
                } else {
                    n = ApeFistComputer_chooseCombo(self, D_00695420, n);
                    self->range = D_00695420[n];
                }
            }
        } else {
            self->range = choose(self, D_00695040, 5);
        }
        self->a = 0.0f;
        self->b = self->params->f28;
        self->b += self->params->f28 * Random_nextFloat(gameRandom);
        self->c = self->params->f70;
        self->c += self->params->f74 * Random_nextFloat(gameRandom);
        push(step, &Actor::second);
        break;
    case 7:
        if (self->result == 0) {
            Task_nextStep(step);
            thirdRange(self, step);
        } else if (self->result == 6) {
            Task_setStep(step, 6);
        } else if (self->result == 5) {
            Task_setStep(step, 6);
        } else if (self->result == 4) {
            Task_setStep(step, 9);
        }
        break;
    case 8:
    case 12:
        if (self->result == 0)
            Task_setStep(step, 1);
        else if (self->result == 1)
            Task_setStep(step, 1);
        else if (self->result == 2)
            Task_setStep(step, 1);
        else if (self->result == 3)
            Task_setStep(step, 13);
        else if (self->result == 4)
            Task_setStep(step, 9);
        break;
    case 9: {
        f32 r = Random_nextFloat(gameRandom);
        f32 limit = self->params->f38;
        if (r < limit) {
            Task_setStep(step, 10);
        } else if (r < (limit += self->params->f3C)) {
            Task_setStep(step, 8);
            self->range = choose(self, D_006950D0, 3);
            thirdRange(self, step);
        } else if (r < (limit += self->params->f40)) {
            Task_setStep(step, 13);
        } else {
            Task_setStep(step, 2);
        }
        break;
    }
    case 10:
        self->timer = Random_nextFloat(gameRandom);
        self->tried = 0;
        Task_nextStep(step);
        /* fall through */
    case 11:
        if (self->other && self->other->f2B4 == -1 && self->other->state != 6) {
            Task_setStep(step, 1);
        } else {
            if (!self->f2B0)
                self->tried = 0;
            else {
                if (!self->tried) {
                    f32 probability = self->params->f78 * ((1.0f - self->factor) + 1.0f);
                    if (Random_nextFloat(gameRandom) < probability) {
                        retry(self, step);
                        break;
                    }
                }
                self->tried = 1;
            }
            ApeFistChar_requestState(self, 4, -1);
        }
        break;
    case 13:
        Task_nextStep(step);
        self->timer = self->params->f48;
        self->timer += self->params->f4C * Random_nextFloat(gameRandom);
        /* fall through */
    case 14:
        if (self->other && self->other->f2B4 == -1 && self->other->state != 6) {
            self->timer -= game_pictureTime;
            if (self->timer < 0.0f) {
                Task_nextStep(step);
                f32 low = self->params->f44;
                f32 high = low + 1.0f;
                self->range = self->local;
                /* matching device: clear the first value after the upper limit is ready. */
                asm("" : "+f"(low), "+m"(self->a) : "f"(high));
                self->a = 0.0f;
                self->local[0] = low;
                self->local[1] = high;
                startLocalRange(self, step);
            }
        } else if (!self->f2B0) {
            self->tried = 0;
            ApeFistChar_requestState(self, 4, -1);
        } else {
            if (!self->tried) {
                f32 probability = self->params->f78 * ((1.0f - self->factor) + 1.0f);
                if (Random_nextFloat(gameRandom) < probability) {
                    retry(self, step);
                    break;
                }
            }
            self->tried = 1;
        }
        break;
    case 15:
        if (self->result == 0)
            Task_setStep(step, 1);
        else if (self->result == 6)
            Task_setStep(step, 1);
        else if (self->result == 5)
            Task_setStep(step, 6);
        else if (self->result == 4)
            Task_setStep(step, 9);
        break;
    case 16:
        break;
    }
}
