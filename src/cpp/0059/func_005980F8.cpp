#include "common.h"

/* Layouts inferred from the calls and state updates. */
enum Phase { PHASE_IDLE, PHASE_1, PHASE_RUN, PHASE_END };
/* matching device: the two held marks are one-word classes of their own; as plain words they change the store order. */
struct ActionMark { s32 value; ActionMark(s32 v) : value(v) {} };
struct BodyMark { s32 value; BodyMark(s32 v) : value(v) {} };
struct Params { f32 start, end, rate; };
struct Name { s128 text[2]; Params params; };
struct Entry { f32 start, end; s32 mode; };
#ifdef VERSION_SCPS_15096
/* A spoken mark with the part of the motion that may start it. */
struct SpokenMark { f32 start, end; const char *name; };
#endif
struct Channel { u8 pad0[0x10]; f32 level; };
struct Sound {
    u8 pad0[0xC0]; Channel *left, *right;
    u8 padC8[0x14]; f32 volume, fade;
};
struct View { u8 pad0[0x34]; f32 range; u8 pad38[0x14]; f32 scale; };
struct Game { u8 pad0[0xF0]; View *view; };
struct State { u8 pad0[0x10]; s32 kind; };
struct Body {
    u8 pad0[4]; State *state;
    u8 pad8[0x484]; s32 flags;
    u8 pad490[0x330]; f32 speed;
    u8 pad7C4[0xF4]; BodyMark held;
};
struct Mark { u8 pad0[0x40]; s32 active; };
struct Node { u8 pad0[0x140]; Mark *mark; };
struct Effect { u8 pad0[0x38]; u8 flags; };
struct Interval { s128 bits; };
struct Target { s32 pad; s32 step; };
struct Item {
    void *vtable;
    u8 pad4[0x38]; s32 mode;
    u8 pad40[0x20]; Target *target;
    u8 pad64[0xC];
};
struct Self {
    u8 pad0[0x20]; Body *body;
    u8 pad24[0x1C]; Target target;
    u8 pad48[0x50]; bool ready;
    u8 pad99[3]; ActionMark held;
    u8 padA0[0x14]; s32 action;
    u8 padB8[0x38]; s64 id;
    f32 wait;
    u8 padFC[4]; f32 power;
    u8 pad104[4]; s32 hits;
    u8 pad10C[0x20]; f32 a, b, c;
    u8 pad138[0x30]; bool shown;
    u8 pad169[3]; s32 last;
    s32 count;
    Phase phase;
    s32 tick;
    f32 from, to;
    s32 firstFrame, secondFrame;
    u8 pad18C[4]; s32 lock;
};

extern "C" {
void func_0031ADC4(Params *, f32, f32);
Node *func_0031AF8C(void *, Name *, s32, f32);
void *func_00344DA0(Body *);
/* matching device: the result is not used here; the definition returns an integer. */
void func_00350F54(Name *, const char *, Params *);
extern const Entry D_006B2BE8[], D_006B2C18[];
extern u8 D_006B2B38[];
extern s32 D_00635480;
extern f32 D_00635484;
extern Sound *D_006971D8;
extern Game *D_00697CF4;
extern void *D_00697CF8;
extern const char D_0070E340[];
/* matching device: the last value is a word here; the definition takes a byte. */
s32 func_0033F318(void *, s32, s32);
f32 func_00344DC4(Body *);
void func_00345570(Body *, f32);
s32 func_00598580(Self *);
/* matching device: pointers and a 64-bit id as passed here; the definition takes words. */
Effect *func_00333A2C(Body *, Target *, s32, s64, f32, f32);
void func_0031C314(void *, void *);
void func_0031BD94(Interval *, f32, f32);
void func_0035179C(Item *, Body *, s64, const Interval *, Channel *, Channel *, f32);
void *_Znwj(u32);
}

static inline void setLevel(f32 level)
{
    D_006971D8->left->level = level;
    D_006971D8->right->level = level;
}
static inline void setVolume(f32 volume, f32 fade)
{
    D_006971D8->volume = volume;
    D_006971D8->fade = fade;
}
static inline bool moving(Body *body) { return body->speed != 0.0f; }

/* A negative end repeats the start. */
static inline void setRange(Self *self, f32 start, f32 end)
{
    /* matching device: restricted pointers make the two stores independent, so the end can be stored first. */
    f32 *__restrict__ first = &self->b;
    f32 *__restrict__ last = &self->c;
    *first = start;
    *last = end < 0.0f ? start : end;
}

#ifdef VERSION_SCPS_15096
/* A field of mark i.
   matching device: each field is addressed from its own column, which leaves the offset of the table in the frame in
   the load. */
#define MARK(field) ((&marks[0].field)[i * 3])

/* Starts the sounds of the four spoken marks. */
static inline __attribute__((always_inline)) void SpeakAll(Self *self, Body *body, s64 id, f32 scale)
{
    const SpokenMark marks[4] = {
        { 8.1f, 9.0f, "mark_atk8" },
        { 9.1f, 10.0f, "mark_atk9" },
        { 10.1f, 11.0f, "mark_atk10" },
        { 11.1f, 12.0f, "mark_atk11" },
    };
    for (s32 i = 0; i < 4; i++) {
        Interval interval;
        f32 silent = 0.0f;
        Target *target = &self->target;
        const Interval *range = &interval;
        func_0031BD94(&interval, MARK(start), MARK(end));
        Item *item = (Item *)_Znwj(sizeof(Item));
        Channel *right = D_006971D8->right;
        Channel *left = D_006971D8->left;
        func_0035179C(item, body, id, range, left, right, scale);
        setLevel(silent);
        item->target = target;
        item->mode = (s32)MARK(name);
        item->vtable = D_006B2B38;
        void *manager = D_00697CF8;
        func_0031C314(manager, item);
    }
}
#undef MARK
#endif

/* Runs the timed sound action: resets it at ten seconds, then handles the target steps and the four sounds. */
extern "C" s32 func_005980F8(Self *self)
{
    Body *body = self->body;
    if (body->state->kind != 1)
        return func_0033F318(body, 6, 0);
    if (func_00344DC4(body) >= 10.0f && !self->phase && self->power != 0.0f) {
        f32 begin = D_00635484 * 6.4999986f, end = D_00635484 * 8.4999981f;
        Body *actor = self->body;
        f32 frame = 0.016666666f;
        self->from = 0.0f;
        actor->flags &= ~0xA0;
        self->count = 0;
        self->tick = 0;
        self->last = -1;
        self->lock = 0;
        self->phase = PHASE_RUN;
        self->held = 0;
        self->ready = false;
        self->to = 0.0f;
        setRange(self, -1.0f, -1.0f);
        self->a = -1.0f;
        self->firstFrame = (s32)(begin * frame);
        self->secondFrame = (s32)(end * frame);
        actor->held = 0;
    }
    if (self->phase == PHASE_RUN)
        return func_00598580(self);
    if (self->phase == PHASE_END) {
        if (func_00344DC4(self->body) < 6.0f) {
            setLevel(4.0f);
            Effect *effect = func_00333A2C(self->body, &self->target, 0, self->id, D_00697CF4->view->range, 4.0f);
            effect->flags |= 1;
            func_0031C314(D_00697CF8, effect);
        }
        self->wait = 0.0f;
        self->action = 61;
        return 0;
    }
    if (self->target.step == 1) {
        setVolume(0.0f, 0.4f);
        if (!moving(body))
            func_00345570(body, 0.0f);
    } else if (self->target.step == 2) {
        if (!self->shown) {
            self->shown = true;
            Name name;
            Params params;
            func_0031ADC4(&params, 1.5f, 12.0f);
            func_00350F54(&name, D_0070E340, &params);
            func_0031AF8C(func_00344DA0(body), &name, 4, 1.0f)->mark->active = 1;
            self->a = 0.0f;
            self->wait = 5.0f;
            self->action = 53;
        }
    } else {
        if (self->hits > 0) {
#ifdef VERSION_SCPS_15096
            SpeakAll(self, body, self->id, D_00697CF4->view->scale);
#else
            s64 id = self->id;
            f32 scale = D_00697CF4->view->scale;
            const Entry *table;
            if (D_00635480 == 1)
                table = D_006B2C18;
            else
                table = D_006B2BE8;
            for (s32 i = 0; i < 4;) {
                Interval interval;
                f32 silent = 0.0f;
                Target *target = &self->target;
                const Interval *range = &interval;
                const Entry *entry = (const Entry *)(i * sizeof(Entry) + (u32)table);
                ++i;
                func_0031BD94(&interval, entry->start, entry->end);
                Item *item = (Item *)_Znwj(sizeof(Item));
                s64 owner = id;
                Channel *right = D_006971D8->right;
                Channel *left = D_006971D8->left;
                /* matching device: keep the 64-bit id copy apart until the channels are loaded. */
                asm("" : "+r"(owner));
                func_0035179C(item, body, owner, range, left, right, scale);
                item->mode = entry->mode;
                D_006971D8->left->level = silent;
                D_006971D8->right->level = silent;
                item->vtable = D_006B2B38;
                void *manager = D_00697CF8;
                item->target = target;
                func_0031C314(manager, item);
                /* matching device: the weighted uses give the saved registers in the original order. */
                asm("" : : "r"(id), "r"(table), "r"(i), "r"(i), "r"(body), "r"(body), "r"(body), "r"(body),
                    "r"(body), "r"(body), "r"(body), "r"(self));
            }
#endif
        }
        f32 value = func_00344DC4(body);
        f32 level = value >= 11.0f && value <= 16.0f ? 0.65f : 0.0f;
        setVolume(level, 0.3f);
    }
    return 0;
}
