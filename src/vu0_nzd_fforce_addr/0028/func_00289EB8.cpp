/* Staff roll: creates the text line that scrolls in and moves the visible lines.
   matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

enum { LINE_SLOTS = 22, SCALE_CHANNEL = 2 };

/* A resource name; copies move it as two quadwords. */
union Key {
    char text[0x20];
    s128 words[2];
    void set(const Key &other)
    {
        s128 first = other.words[0], second = other.words[1];
        words[0] = first;
        words[1] = second;
    }
};

struct Script {
    s32 data[0x11];
};

extern "C" {
#ifdef VERSION_SCPS_15096
extern const char D_006EE640[];
Key Octaword_fromText(const char *);
#else
extern const Key D_006EE650;
#endif
u32 func_001E1A58(Script *);
void func_001E1AA8(Key *, Script *, s32);
void func_001E3F70(void *);
void func_001E744C(void *, s32);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
void func_001E7510(void *, s128);
void func_001E7708(void *, s128);
void func_001E8728(const char *, Key *, char *, s32);
void func_001E8884(const char *, Script *);
s32 func_001E8BE8(const char *, Key *, const Key &);
void func_001F0268(void *);
s32 func_0037052C(s32);
void *func_003704E8(s32);
void func_001E4A64(void *, f32, f32, f32, f32, f32, u32);
void func_001E4BC4(void *, f32, f32, f32, f32, f32, u32);
}

struct TextHandle {
    s32 id;
    bool alive() const { return (u8)func_0037052C(id); }
    void *get() const { return func_003704E8(id); }
    void remove() const
    {
        if (alive())
            func_001F0268(get());
    }
};

struct StaffRoll {
    u8 pad0[8];
    bool ready;
    Script script;
    char group[0x40];
    f32 height;
    u8 pad94[0x5C];
    TextHandle lines[LINE_SLOTS];
    s32 last;
    f32 duration, total;
    s128 letterSize, position;
#ifndef VERSION_SCPS_15096
    bool shown; /* not in the Japanese version */
#endif
};

/* The Japanese version cannot hide the lines. */
#ifdef VERSION_SCPS_15096
static inline bool isShown(StaffRoll *) { return true; }
#else
static inline bool isShown(StaffRoll *self) { return self->shown; }
#endif

/* Starts the scale of a new line.
   matching device: always expanded, with the arguments held in their registers. */
static inline __attribute__((always_inline)) void startScale(void *text, f32 scale, bool shown)
{
    register void *object asm("a0");
    register u32 channel asm("a1");
    register f32 x asm("$f12"), y asm("$f13"), z asm("$f14"), w asm("$f15");
    /* matching device: the two callers load the integer arguments in opposite orders. */
    if (shown) {
        x = scale;
        object = text;
        y = scale;
        channel = SCALE_CHANNEL;
        z = scale;
        w = scale;
    } else {
        x = scale;
        channel = SCALE_CHANNEL;
        y = scale;
        object = text;
        z = scale;
        w = scale;
    }
    /* matching device: load the duration after the other arguments; $f21 is saved but not used, as in retail. */
    asm volatile("" : "+r"(object), "+r"(channel), "+f"(x), "+f"(y), "+f"(z), "+f"(w) : : "$f21");
    /* matching device: two more empty statements settle which saved register holds the line number. */
    asm volatile("" : : : "$f21");
    asm volatile("" : : : "$f21");
    func_001E4BC4(object, x, y, z, w, 0.0f, channel);
}

/* Shows the new line, or hides it with the scale 0. The Japanese version has no such step.
   matching device: always expanded, like the function above. */
static inline __attribute__((always_inline)) void scaleLine(const TextHandle &slot, bool shown)
{
    f32 scale;
    void *object;
    if (shown) {
        if (!slot.alive())
            return;
        s32 id = slot.id;
        scale = 1.0f;
        object = func_003704E8(id);
        startScale(object, scale, true);
    } else {
        if (!slot.alive())
            return;
        s32 id = slot.id;
        scale = 0.0f;
        object = func_003704E8(id);
        startScale(object, scale, false);
    }
    func_001E4A64(object, scale, scale, scale, scale, 0.0f, SCALE_CHANNEL);
}

extern "C" bool func_00289EB8(StaffRoll *self, f32 time)
{
    if (self->group[0]) {
        if (time <= 0.0f)
            return false;
        if (!self->ready) {
            func_001E8884(self->group, &self->script);
            self->total = self->height * (f32)func_001E1A58(&self->script);
            self->ready = true;
        }

        s32 line = (s32)((f32)func_001E1A58(&self->script) * time / self->duration);
        if (self->last < line && line < (s32)func_001E1A58(&self->script) && isShown(self)) {
            char text[0x100];
            /* matching device: the Japanese version does not use the name, but keeps its place on the stack. */
            Key key, name;
            self->last = line;
            func_001E1AA8(&key, &self->script, line);
            func_001E8728(self->group, &key, text, sizeof(text));
            TextHandle &slot = self->lines[self->last % LINE_SLOTS];
            slot.remove();
            if (text[0]) {
#ifdef VERSION_SCPS_15096
                func_001E1AA8(&key, &self->script, self->last);
                slot.id = func_001E8BE8(self->group, &key, Octaword_fromText(D_006EE640));
#else
                key.set(D_006EE650);
                func_001E1AA8(&name, &self->script, self->last);
                slot.id = func_001E8BE8(self->group, &name, key);
#endif
                func_001E3F70(slot.get());
                func_001E744C(slot.get(), 1);
                func_001E7484(slot.get(), 1);
                func_001E7490(slot.get(), 0);
                func_001E7708(slot.get(), self->letterSize);
#ifndef VERSION_SCPS_15096
                scaleLine(slot, self->shown);
#endif
            }
        }

        if (line < (s32)func_001E1A58(&self->script)) {
            s32 index = self->last % LINE_SLOTS;
            f32 y = self->height * self->last - self->total * time / self->duration + 448.0f;
            for (s32 i = 0; i < LINE_SLOTS; i++) {
                TextHandle &slot = self->lines[index--];
                if (slot.alive()) {
                    s128 base = self->position;
                    s32 zero = 0;
                    s128 zw = m2c_ee_ppacw_bits(zero, zero);
                    s128 xy = m2c_ee_ppacw_bits(y * (1.0f / 448.0f), zero);
                    Vec offset = (Vec)m2c_ee_ppacw(zw, xy);
                    Vec position = __builtin_mips5900_vadd(15, (Vec)base, offset, (Vec)base);
                    func_001E7510(slot.get(), (s128)position);
                }
                y -= self->height;
                if (index < 0)
                    index = LINE_SLOTS - 1;
            }
            return true;
        }
    }
    return false;
}
