/* Lays out the birthday list of the fortune menu: hides every entry, places the visible seven and lights the
   scroll arrows. Names are inferred from the date helpers and the row positions. */
#include "common.h"
#include "screen_layout.h"

/* The low pair is packed first here, unlike in m2c_ee_vec4_bits. */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

struct FortuneDate;
extern "C" void FortuneDate_construct(FortuneDate *) throw();

struct Sprite {
    s32 id;
    u32 flags;
    u8 pad08[8];
    f32 x, y;

    void setPosition(f32 left, f32 top)
    {
        x = left;
        y = top;
    }
};

struct Row {
    s32 unk0;
    f32 x, y;
};

struct FortuneDate {
    s32 fields[7];
    FortuneDate() { FortuneDate_construct(this); }
    ~FortuneDate() throw();
};

enum { DAYS = 31, VISIBLE = 7 };

struct Fortune {
    u8 pad0000[0x12F0];
    s32 month;
    u8 pad12F4[0x131C - 0x12F4];
    s32 numbers[DAYS];
    s32 names[DAYS];
    Sprite *panels[DAYS];
    u8 pad1490[0x14F0 - 0x1490];
    Sprite *up, *down;
    u8 pad14F8[0x1518 - 0x14F8];
    s32 first;
};

extern "C" {
extern Row D_006475F0[VISIBLE];
void FortuneDate_setDate(FortuneDate *, s32, s32, s32) throw();
s32 FortuneDate_getDaysInMonth(FortuneDate *) throw();
s32 SHandle_isAlive(s32);
void *SHandle_h2p(s32);
}

#ifdef VERSION_SCPS_15096
/* A component of a vector, read by shifting it down. */
struct Point;
struct Component {
    Point *const vector;
    const s32 index;
    Component(Point *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
};
struct Point {
    s128 q;
    Point(s128 v) { q = v; }
    Component operator[](s32 i) { return Component(this, i); }
};

inline Component::operator f32() const
{
    s128 shifted;
    f32 value;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(vector->q));
    /* matching device: move the low word to a float register. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}
#endif

extern "C" void FortuneToday_placeDayRows(Fortune *self)
{
    for (s32 i = 0; i < DAYS; i++) {
        s128 hidden = Vec4(-100.0f, -100.0f, 1.0f, 1.0f);
        PLACE_LABEL(SHandle_h2p(self->numbers[i]), hidden);
        if ((u8)SHandle_isAlive(self->names[i]))
            PLACE_LABEL(SHandle_h2p(self->names[i]), hidden);
        self->panels[i]->setPosition(2.0f, 2.0f);
    }
    s32 day = self->first;
    for (s32 i = 0; i < VISIBLE; i++, day++) {
        /* matching device: this reference is not used; its temporary takes stack space and orders the loads. */
        const Row *const &base = D_006475F0;
        const f32 &x = D_006475F0[i].x;
        const f32 &y = D_006475F0[i].y;
#ifdef VERSION_SCPS_15096
        Point point = Vec4(x * 512.0f, y * 448.0f, 1.0f, 1.0f);
        PLACE_LABEL(SHandle_h2p(self->numbers[day]), Vec4(point[0] + 32.0f, point[1] + 3.0f, 1.0f, 1.0f));
        if ((u8)SHandle_isAlive(self->names[day]))
            PLACE_LABEL(SHandle_h2p(self->names[day]), Vec4(point[0] + 160.0f, point[1] + 4.0f, 1.0f, 1.0f));
#else
        TextLabel_setScreenPlace(SHandle_h2p(self->numbers[day]), Vec4(x + 0.109375f, y + 0.011160714f, 1.0f, 1.0f));
        if ((u8)SHandle_isAlive(self->names[day]))
            TextLabel_setScreenPlace(SHandle_h2p(self->names[day]), Vec4(x + 0.3125f, y + 0.013392856f, 1.0f, 1.0f));
#endif
        self->panels[day]->setPosition(x + 0.69140625f, y);
    }
    if (self->first == 0) {
        self->up->flags &= ~4;
    } else {
        self->up->flags |= 4;
    }
    FortuneDate date;
    FortuneDate_setDate(&date, 2004, self->month + 1, 1);
    if (self->first == FortuneDate_getDaysInMonth(&date) - VISIBLE) {
        self->down->flags &= ~4;
    } else {
        self->down->flags |= 4;
    }
}
