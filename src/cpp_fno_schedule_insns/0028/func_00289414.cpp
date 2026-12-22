/* Subtitle line of a cut scene: shows the text whose time range holds the current time.
   matching device: -fno-schedule-insns keeps the argument order of the two scale calls. */
#include "m2c_ee_packed.h"

/* Lower-case resource name packed into 32 bytes. */
struct Name {
    s128 lo, hi;
    Name(const Name &other)
    {
        s128 first = other.lo, second = other.hi;
        lo = first;
        hi = second;
    }
};

/* The first entry of a table holds the end time of the whole track; the lines follow it. */
struct Line {
    s32 message, event;
    f32 begin, end;
};
struct Track {
    u8 pad[0x40];
    char group[0x40];
    Line *table;
};

enum { NO_LINE = -1, NO_MESSAGE = -1, SCALE_CHANNEL = 2 };

extern "C" {
extern const Name D_006EE5F0;
extern const char D_006EE610[];
s32 sprintf(char *, const char *, ...);
s32 func_0037052C(s32);
void *func_003704E8(s32);
void func_001F0268(void *);
s32 func_005211D4(Track *, f32);
s32 func_001E8BE8(const char *, const char *, const Name &);
void func_001E744C(void *, s32);
void func_001E7464(void *, s32);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
void func_001E7510(void *, u128);
void func_001E7708(void *, s128);
/* matching device: the channel is declared last here; the definitions take it before the floats (same registers). */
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

struct Subtitle {
    s32 field0;
    Track *track;
    TextHandle text;
    f32 fieldC;
    s32 line, entered, left;
    u128 letterSize, position;
    bool shown;
};

static inline void setScale(void *text, f32 scale, f32 time)
{
    func_001E4BC4(text, scale, scale, scale, scale, time, SCALE_CHANNEL);
    func_001E4A64(text, scale, scale, scale, scale, time, SCALE_CHANNEL);
}

extern "C" bool func_00289414(Subtitle *self, f32 time)
{
    char key[32];

    if (!self->track)
        return false;
    Line *table = self->track->table;
    self->left = self->entered = 0;
    if (time > table->end) {
        self->text.remove();
        self->line = NO_LINE;
        return false;
    }
    if (self->line != NO_LINE) {
        Line *line = table + self->line;
        if (time < line[1].begin || time > line[1].end) {
            self->left = line[1].event;
            self->text.remove();
            self->line = NO_LINE;
        }
    }
    if (self->line == NO_LINE) {
        self->line = func_005211D4(self->track, time);
        if (self->line != NO_LINE) {
            Line *line = &self->track->table[self->line];
            self->entered = line[1].event;
            /* The Japanese version takes the size of the letters from the object and makes no text for a hidden line;
               the later versions have a fixed size and give a hidden line the scale 0. */
#ifdef VERSION_SCPS_15096
            if (line[1].message != NO_MESSAGE && self->shown) {
                sprintf(key, D_006EE610, line[1].message);
                self->text.remove();
                self->text.id = func_001E8BE8(self->track->group, key, Name(D_006EE5F0));
                func_001E744C(self->text.get(), 1);
                func_001E7484(self->text.get(), 1);
                func_001E7490(self->text.get(), 0);
                func_001E7464(self->text.get(), 1);
                func_001E7708(self->text.get(), self->letterSize);
                func_001E7510(self->text.get(), self->position);
            }
#else
            if (line[1].message != NO_MESSAGE) {
                sprintf(key, D_006EE610, line[1].message);
                self->text.remove();
                self->text.id = func_001E8BE8(self->track->group, key, Name(D_006EE5F0));
                f32 one = 1.0f;
                func_001E744C(self->text.get(), 1);
                func_001E7484(self->text.get(), 1);
                func_001E7490(self->text.get(), 0);
                /* Letters of 0.7 times the width and the height. */
                func_001E7708(self->text.get(),
                              m2c_ee_ppacw(m2c_ee_ppacw_bits(one, one), m2c_ee_ppacw_bits(0.7f, 0.7f)));
                func_001E7464(self->text.get(), 1);
                func_001E7510(self->text.get(), self->position);
                if (self->shown) {
                    if (self->text.alive())
                        setScale(self->text.get(), 1.0f, 0.0f);
                } else {
                    if (self->text.alive())
                        setScale(self->text.get(), 0.0f, 0.0f);
                }
            }
#endif
        }
    }
    return true;
}
