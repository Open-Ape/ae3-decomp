#include "common.h"

/* Inferred from the gauge fields copied by the reset at 0x002A9F04. */
struct Record {
    u8 pad0[4];
    u16 frames;
    u32 Frames() { return frames; }
    f32 limit;
    f32 value;
    u16 count;
    u16 interval;
    u8 parts;
};

typedef int v4si __attribute__((vector_size(16)));
struct Name {
    s128 lo, hi;
    Name() {}
    Name(const Name &n)
    {
        ((v4si *)this)[0] = (v4si)n.lo;
        ((v4si *)this)[1] = (v4si)n.hi;
    }
};

struct Animation {
    u8 pad[8];
    f32 length;
};
struct Model {
    Animation *animation;
};
struct Table;

/* matching device: a type of its own lets the test after the part loop pass the store before it. */
enum Costume { COSTUME_NONE };
struct Config {
    u8 pad0[0xC];
    Costume costume;
};

extern "C" {
extern Config D_00649910;
extern s32 D_0073FF14;
extern const Name D_006F66C0, D_006F66E0, D_006F6700, D_006F6720, D_006F6740, D_006F6760;
s32 func_002366F0();
s32 func_00236780();
/* matching device: returns the record pointer; the definition elsewhere returns a plain word. */
Record *func_0029157C();
s32 func_002A1988();
s32 func_0026CC60();
Table *func_002716BC();
s32 func_00362178(const Name &);
s32 func_003713F8(Table *, const Name &);
void func_0038DBF8(Model *, f32, u8);
void func_0038DC78(Model *, s32, u8, f32);
f32 func_0038DDF0(Model *, s32);
void func_0038DEB0(Model *, s32, u8, f32, f32, f32);
void func_0038E3D0(Model *, s32, s32);
void func_0038EC34(Model *, s32, f32, f32);
void func_0038F028(Model *, s32, f32);
void func_0038F180(Model *, s32, f32);
f32 func_0038F320(Model *, s32);
f32 func_0038F340(Model *, s32);
void func_0038F5D4(Model *, s32, f32);
void func_0038F8EC(Model *, s32, f32, f32, f32);
void func_0038F998(Model *, s32, f32, f32);
}

static inline s32 lookup(Table *table, Name key) { return func_003713F8(table, key); }
static inline void play(Name name) { func_00362178(name); }

struct Gauge {
    bool moving;
    f32 target;
    f32 step;
    f32 time[5];
    f32 alpha;
    s32 count[5];
    s8 state[8];
    Model *model40;
    s32 node44[5];
    Model *model;
    f32 last;
    s32 star[5];
    s32 node74, node78, node7C, node80, node84, node88, node8C, node90, node94;
    f32 needle;
    s32 digit[2][5];
    s32 nodeC4, nodeC8, nodeCC;
    f32 digitScale;
    s32 fD4;
    u8 full;
    u8 normal;
    s32 nodeDC;
    f32 iconTime, iconScale, fE8;
    s32 nodeEC[10];
    s32 node114[10];
    s32 node13C[10];
    s32 node164[10];
    f32 partTime[10];
    f32 pad1B4[10];
    f32 partScale[10];
    f32 partStep[10];
    s32 shownParts;
    f32 points, shownPoints;
    f32 value, shownValue;
    s32 wait;
    s32 filled;
    f32 fraction;
    f32 pad24C[10];
    f32 starTime[5];
    f32 openTime;
    s32 f28C;
};

extern "C" void func_002AA01C(Gauge *self)
{
    if (func_002366F0() && !func_00236780())
        return;

    Record *record = func_0029157C();
    Config *config = &D_00649910;
    s32 i = 0;
    u32 frames = record->Frames();
    u8 full = frames / 20;
    u32 rest = frames % 20;
    for (; i < 5; i++) {
        if (i < full) {
            if (self->time[i] <= 19.0f)
                func_0038F5D4(self->model, self->star[i], (s32)self->time[i]);
            else
                func_0038F5D4(self->model, self->star[i], 0.0f);
            if (self->normal)
                func_0038E3D0(self->model, self->star[i], 2);
            else
                func_0038E3D0(self->model, self->star[i], 5);
        } else if (i == full && rest) {
            if (rest < 6)
                func_0038F5D4(self->model, self->star[i], 3.0f);
            else if (rest < 11)
                func_0038F5D4(self->model, self->star[i], 2.0f);
            else if (rest < 16)
                func_0038F5D4(self->model, self->star[i], 1.0f);
            else
                func_0038F5D4(self->model, self->star[i], 1.0f);
            /* matching device: one more use of the remainder gives it the retail saved register. No code is emitted. */
            asm("" : : "r"(rest));
            if (self->normal)
                func_0038E3D0(self->model, self->star[i], 2);
            else
                func_0038E3D0(self->model, self->star[i], 5);
        } else {
            func_0038F5D4(self->model, self->star[i], 4.0f);
            if (self->normal)
                func_0038E3D0(self->model, self->star[i], 3);
            else
                func_0038E3D0(self->model, self->star[i], 6);
        }
        if (self->time[i] >= 240.0f)
            self->time[i] = 6.0f;
        else
            self->time[i] += 1.0f;
        if (self->starTime[i] >= self->last * 4.0f)
            self->starTime[i] = 0.0f;
        else
            self->starTime[i] += 1.0f;
        if (self->starTime[i] >= self->last)
            func_0038F8EC(self->model, self->star[i], self->last, 1.0f, 1.0f);
        else
            func_0038F8EC(self->model, self->star[i], self->starTime[i], 1.0f, 1.0f);

        if (self->state[i] == 1) {
            if (self->count[i] % 10 >= 9)
                func_0038DEB0(self->model, self->star[i], 1, 2.0f, 1.6f, 1.6f);
            else if (self->count[i] % 10 >= 7)
                func_0038DEB0(self->model, self->star[i], 1, 1.0f, 0.6f, 0.6f);
            else
                func_0038DEB0(self->model, self->star[i], 1, 1.0f, 1.0f, 1.0f);
        } else if (self->state[i] == 2) {
            if (self->count[i] % 10 >= 9)
                func_0038DEB0(self->model, self->star[i], 1, 2.0f, 2.0f, 2.0f);
            else if (self->count[i] % 10 >= 8)
                func_0038DEB0(self->model, self->star[i], 1, 1.4f, 1.8f, 1.8f);
            else
                func_0038DEB0(self->model, self->star[i], 1, 1.0f, 1.0f, 1.0f);
        }
        if (self->state[i]) {
            if (self->count[i] >= 180) {
                self->count[i] = 0;
                self->state[i] = 0;
            } else {
                self->count[i]++;
            }
        }
    }

    if (config->costume == 0) {
        self->points = record->count;
        if (self->points <= self->shownPoints)
            self->shownPoints = self->points;
        else if (self->points - self->shownPoints <= 2.0f)
            self->shownPoints = self->points;
        else if (self->wait >= 16)
            self->shownPoints += (self->points - self->shownPoints) * 0.1f;
        else
            self->wait++;
        self->fraction = ((s32)self->shownPoints % record->interval) * 0.01f;
        self->filled = (s32)self->shownPoints / (record->interval + 1);
        if ((self->shownPoints >= 100.0f) & (self->fraction == 0.0f))
            self->fraction = 1.0f;
        f32 part = ((s32)self->points % record->interval) * 0.01f;
        if (self->points >= 100.0f && part == 0.0f)
            part = 1.0f;
        func_0038F028(self->model, self->node88, self->last * part);
        func_0038F028(self->model, self->node8C, self->last * self->fraction);
        self->shownValue = -1.0f;
    } else {
        self->filled = record->count / (record->interval + 1);
        if (self->value < record->value) {
            self->wait = 0;
            self->full = 1;
            self->needle = 0.0f;
        }
        self->value = record->value;
        if (self->shownValue == -1.0f)
            self->shownValue = self->value;
        if (self->value <= self->shownValue)
            self->shownValue = self->value;
        else if (self->value - self->shownValue <= 0.1f)
            self->shownValue = self->value;
        else if (self->wait >= 16)
            self->shownValue += (self->value - self->shownValue) * 0.1f;
        else
            self->wait++;
        f32 now = self->value / record->limit;
        f32 shown = self->shownValue / record->limit;
        func_0038F028(self->model, self->node88, self->last * now);
        func_0038F028(self->model, self->node8C, self->last * shown);
    }

    if (config->costume == 0) {
        if (self->fraction >= 1.0f) {
            if (self->last <= self->needle)
                self->needle = 0.0f;
            else
                self->needle += 1.0f;
            func_0038F028(self->model, self->node84, self->needle);
        } else if (self->full) {
            if (self->last <= self->needle) {
                self->needle = self->last;
                self->full = 0;
            } else {
                self->needle += 2.0f;
            }
            func_0038F028(self->model, self->node84, self->needle);
        }
    } else {
        if (record->limit <= record->value) {
            if (self->last <= self->needle)
                self->needle -= self->last;
            else
                self->needle += 2.0f;
            func_0038F028(self->model, self->node84, self->needle);
        } else if (self->full) {
            if (self->needle >= self->last * 0.5f) {
                self->needle = self->last;
                self->full = 0;
            } else {
                self->needle += 2.0f;
            }
            func_0038F028(self->model, self->node84, self->needle);
        }
    }

    for (i = 0; i < 10; i++) {
        if (i < record->parts) {
            if (i < self->filled) {
                if (self->partScale[i] > 1.0f)
                    self->partScale[i] -= self->partStep[i];
                else if (self->partScale[i] < 1.0f)
                    self->partScale[i] += self->partStep[i];
                self->partStep[i] *= 0.92f;
            } else {
                if (self->partScale[i] > 0.0f)
                    self->partScale[i] -= self->partStep[i];
                else if (self->partScale[i] < 0.0f)
                    self->partScale[i] += self->partStep[i];
                self->partStep[i] *= 0.92f;
            }
        }
        if ((self->shownParts < self->filled) & (i == self->filled - 1)) {
            self->partTime[i] = 0.0f;
            self->partStep[i] = 0.86f;
            self->partScale[i] = 0.0f;
        }
        if (self->partTime[i] >= (record->parts >> 1) * 60.0f) {
            self->partTime[i] = 0.0f;
            self->partScale[i] = 1.2f;
            self->partStep[i] = 0.13f;
        } else {
            self->partTime[i] += 1.0f;
        }
    }
    self->shownParts = self->filled;

    if (config->costume) {
        func_0038F5D4(self->model, self->nodeDC, config->costume - 1);
        if (self->last <= self->iconTime)
            self->iconTime = 1.0f;
        else
            self->iconTime += 1.0f;
        if (self->iconScale >= 1.0f)
            self->iconScale = 1.0f;
        else
            self->iconScale += 0.08f;
    } else if ((u8)lookup(func_002716BC(), D_006F66C0)) {
        func_0038F5D4(self->model, self->nodeDC, lookup(func_002716BC(), D_006F66E0) - 1);
        if (self->last <= self->iconTime)
            self->iconTime = 1.0f;
        else
            self->iconTime += 1.0f;
        if (self->iconScale >= 1.0f)
            self->iconScale = 1.0f;
        else
            self->iconScale += 0.08f;
    } else {
        if (self->iconTime <= 0.0f)
            self->iconTime = 0.0f;
        else
            self->iconTime -= 1.0f;
        if (self->iconScale <= 0.0f)
            self->iconScale = 0.0f;
        else
            self->iconScale -= 0.08f;
    }
    self->fE8 *= 0.86f;
    func_0038F8EC(self->model, self->nodeDC, self->iconTime, self->iconScale, self->iconScale);

    if (config->costume) {
        /* matching device: <? gives min.s. */
        f32 left = record->limit <? record->value;
        s32 minutes, tens, ones, tenths, hundredths;
        if ((s32)(record->value * 100.0f) == 0) {
            minutes = tens = ones = hundredths = tenths = 0;
        } else {
            minutes = (s32)left / 60;
            s32 seconds = (s32)left % 60;
            hundredths = (s32)(left * 100.0f) % 10;
            tenths = (s32)(left * 10.0f) % 10;
            tens = seconds / 10;
            ones = seconds % 10;
            if (minutes >= 9)
                minutes = 9;
            if (tens >= 9)
                tens = 9;
            if (ones >= 9)
                ones = 9;
            if (tenths >= 9)
                tenths = 9;
            if (hundredths >= 9)
                hundredths = 9;
        }
        func_0038F5D4(self->model, self->digit[0][0], minutes);
        func_0038F5D4(self->model, self->digit[0][1], tens);
        func_0038F5D4(self->model, self->digit[0][2], ones);
        func_0038F5D4(self->model, self->digit[0][3], tenths);
        func_0038F5D4(self->model, self->digit[0][4], hundredths);
        func_0038F5D4(self->model, self->digit[1][0], minutes);
        func_0038F5D4(self->model, self->digit[1][1], tens);
        func_0038F5D4(self->model, self->digit[1][2], ones);
        func_0038F5D4(self->model, self->digit[1][3], tenths);
        func_0038F5D4(self->model, self->digit[1][4], hundredths);
        if (self->digitScale >= 0.76f)
            self->digitScale = 1.0f;
        else
            self->digitScale += 0.24f;
        u8 running = func_002A1988() ^ 1;
        if (func_0038DDF0(self->model, self->node74) > 0.1f && (u8)(running & 1) && record->value < record->limit &&
            !(left <= 0.01f)) {
            if ((s32)left < 3) {
                if (D_0073FF14 >= 14) {
                    D_0073FF14 -= 14;
                    if (!func_0026CC60())
                        play(D_006F6700);
                } else {
                    D_0073FF14++;
                }
            } else if ((s32)left < 6) {
                if (D_0073FF14 >= 30) {
                    D_0073FF14 -= 30;
                    if (!func_0026CC60())
                        play(D_006F6720);
                } else {
                    D_0073FF14++;
                }
            } else {
                if (D_0073FF14 >= 60) {
                    D_0073FF14 -= 60;
                    if (!func_0026CC60())
                        play(D_006F6740);
                } else {
                    D_0073FF14++;
                }
            }
        }
    } else {
        self->fD4 = 0;
        D_0073FF14 = 0;
        if (self->digitScale <= 0.08f)
            self->digitScale = 0.0f;
        else
            self->digitScale -= 0.16f;
    }
    func_0038F998(self->model, self->digit[0][0], 1.0f, self->digitScale);
    func_0038F998(self->model, self->digit[0][1], 1.0f, self->digitScale);
    func_0038F998(self->model, self->digit[0][2], 1.0f, self->digitScale);
    func_0038F998(self->model, self->digit[0][3], 1.0f, self->digitScale);
    func_0038F998(self->model, self->digit[0][4], 1.0f, self->digitScale);
    func_0038F998(self->model, self->digit[1][0], 1.0f, self->digitScale);
    func_0038F998(self->model, self->digit[1][1], 1.0f, self->digitScale);
    func_0038F998(self->model, self->digit[1][2], 1.0f, self->digitScale);
    func_0038F998(self->model, self->digit[1][3], 1.0f, self->digitScale);
    func_0038F998(self->model, self->digit[1][4], 1.0f, self->digitScale);

    if (config->costume) {
        if (self->openTime <= 0.0f)
            self->fE8 = 0.56f;
        if (self->openTime >= self->model->animation->length - 1.0f)
            self->openTime = self->model->animation->length - 1.0f;
        else
            self->openTime += 1.0f;
    } else {
        if (self->openTime >= self->model->animation->length - 1.0f) {
            self->fE8 = 0.56f;
            play(D_006F6760);
        }
        if (self->openTime <= 1.0f)
            self->openTime = 0.0f;
        else
            self->openTime -= 1.0f;
    }
    func_0038F180(self->model, self->node74, self->openTime);
    func_0038F180(self->model, self->node78, self->openTime);
    func_0038F180(self->model, self->node80, self->openTime);
    f32 x = func_0038F320(self->model, self->node74);
    f32 y = func_0038F340(self->model, self->node74);
    func_0038EC34(self->model, self->node88, x, y);
    func_0038EC34(self->model, self->node8C, x, y);
    for (i = 0; i < 5; i++)
        func_0038F180(self->model, self->star[i], self->openTime);
    f32 needleAlpha = func_0038DDF0(self->model, self->node84);
    f32 barAlpha = func_0038DDF0(self->model, self->node88);

    if (self->moving) {
        f32 now = func_0038DDF0(self->model, self->node74);
        self->alpha = now;
        if ((s32)(self->target * 100.0f) == (s32)(now * 100.0f)) {
            self->moving = false;
        } else {
            if (self->target <= now) {
                if (now <= self->target + self->step)
                    self->alpha = 0.0f;
                else
                    self->alpha = now - self->step;
            } else {
                if (now >= self->target - self->step)
                    self->alpha = self->target;
                else
                    self->alpha = now + self->step;
            }
            func_0038DBF8(self->model, self->alpha, 1);
        }
    }
    func_0038DC78(self->model, self->digit[0][0], 0, self->alpha * self->digitScale);
    func_0038DC78(self->model, self->digit[0][1], 0, self->alpha * self->digitScale);
    func_0038DC78(self->model, self->digit[0][2], 0, self->alpha * self->digitScale);
    func_0038DC78(self->model, self->digit[0][3], 0, self->alpha * self->digitScale);
    func_0038DC78(self->model, self->digit[0][4], 0, self->alpha * self->digitScale);
    func_0038DC78(self->model, self->digit[1][0], 0, self->alpha * self->digitScale);
    func_0038DC78(self->model, self->digit[1][1], 0, self->alpha * self->digitScale);
    func_0038DC78(self->model, self->digit[1][2], 0, self->alpha * self->digitScale);
    func_0038DC78(self->model, self->digit[1][3], 0, self->alpha * self->digitScale);
    func_0038DC78(self->model, self->digit[1][4], 0, self->alpha * self->digitScale);
    func_0038DC78(self->model, self->nodeC4, 0, self->alpha * self->digitScale);
    func_0038DC78(self->model, self->nodeC8, 0, self->alpha * self->digitScale);
    func_0038DC78(self->model, self->nodeCC, 0, self->alpha * self->digitScale);
    for (i = 0; i < 10; i++)
        func_0038F998(self->model, self->node164[i], self->partScale[i], self->partScale[i]);
    func_0038DC78(self->model, self->node84, 1, self->alpha * needleAlpha);
    func_0038DC78(self->model, self->node88, 1, self->alpha * barAlpha);
    func_0038DC78(self->model, self->node8C, 1, self->alpha * barAlpha);
}
