#include "m2c_ee_packed.h"

struct ChoiceVec;

struct ChoiceLane {
    ChoiceVec *p;
    s32 i;
    /* The initial position is read by value before its address is saved. */
    explicit ChoiceLane(s32 i_) : i(i_) {}
    ChoiceLane(ChoiceVec *p_, s32 i_) : p(p_), i(i_) {}
    u128 shift(u128 q) const;
    operator f32() const;
};

struct ChoiceVec {
    u128 q;
    ChoiceLane operator[](s32 i) { return ChoiceLane(this, i); }
};

inline u128 ChoiceLane::shift(u128 q) const
{
    u128 t;
    if (i == 0) {
        /* matching device: put the X shift count in t7 after the vector pack. */
        register s64 count asm("t7") = i * 4;
        __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
                : "=r"(t) : "r"(count), "r"(q));
    } else {
        /* matching device: keep the Y shift independent of the X transfer. */
        __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
                : "=r"(t) : "r"((s64)(i * 4)), "r"(q));
    }
    return t;
}

static inline f32 lowWord(u128 t)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "0"(t));
    return f;
}

inline ChoiceLane::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"((s64)(i * 4)), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Inferred from the allocations, initialization stores and group calls. */
struct Group {
    void *layout;
    void *data, *slots;
    s32 field0C, field10, field14, field18;
    Group()
    {
        layout = 0;
        slots = 0;
        data = 0;
        field0C = 0;
        field10 = 0;
        field14 = 0;
    }
};
struct Cursor { u8 data[0x60]; };
struct GroupLoader {};

extern "C" {
extern GroupLoader *D_006A3320;
s32 func_0038FCC4(void *, const char *, const char *, const char *);
void func_0038D2DC(Group *, s32);
void func_0038D610(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038D280(Group *);
void func_0038EBB8(Group *, f32, f32);
s32 func_0038E4BC(Group *, const char *);
void func_0038C16C(Cursor *);
#ifdef VERSION_SCPS_15096
void func_0038C1A0(Cursor *, s32);
#else
void func_0038C1A0(Cursor *, s32, const char *, const char *);
#endif
void func_0038C444(Cursor *, s32);
u128 func_0038EE1C(Group *, s32, s32);
void func_0038C44C(Cursor *, f32, f32, f32);
}

static inline GroupLoader *reader()
{
    if (!D_006A3320)
        D_006A3320 = new GroupLoader;
    return D_006A3320;
}

/* The two choices use adjacent indices and the offset at +0x20. */
struct Choice {
    Cursor *target;
    Group *source;
    s32 index;
    f32 duration;
    s32 keys[2];
    ChoiceVec pos;
};

extern "C" {
extern const char D_0071E0A8[], D_0071E0B0[], D_0071E0C0[], D_0071E0D0[], D_0071E0D8[];
void func_0038CB18(Choice *, u128);
void func_0038CB90(Choice *, s32, f32);
}

extern "C" void func_0038C7B4(Choice *self, s32 id, u8 second, u8 reset)
{
    self->source = new Group;
    Group *group = self->source;
#ifdef VERSION_SCPS_15096
    func_0038D2DC(group, func_0038FCC4(reader(), "ui_yesno", "/static", "ui_static"));
#else
    func_0038D2DC(group, func_0038FCC4(reader(), D_0071E0B0, D_0071E0A8, D_0071E0C0));
#endif
    func_0038D610(group, id);
    func_0038DA5C(self->source, 12);
    func_0038D280(self->source);

    /* matching device: keep zero in t7 and save the upper pair for the optional reset. */
    f32 initialY = 0.1f;
    register f32 zero asm("t7") = 0.0f;
    s128 temp = m2c_ee_ppacw_bits(zero, zero);
    m2c_ee_v4si zw = (m2c_ee_v4si)temp;
    s128 xy;
    /* matching device: save ZW before packing XY into the same temporary register. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(initialY), "r"(zero), "r"(zw));
    self->pos.q = m2c_ee_ppacw((s128)zw, xy);

    ChoiceLane y(1);
    ChoiceLane x(0);
    /* matching device: extract X in t7 and transfer it before shifting Y. */
    register u128 xBits asm("t7") = x.shift(self->pos.q);
    f32 px;
    asm("sll %0,%1,0" : "=r"(px) : "0"(xBits));
    /* matching device: keep Y in t5 while t7 takes the address of pos at +0x20. */
    register u128 yBits asm("t5") = y.shift(self->pos.q);
    register ChoiceVec *ptr asm("t7");
    asm("addiu %0,%2,32" : "=r"(ptr), "+r"(yBits) : "r"(self));
    x.p = y.p = ptr;
    func_0038EBB8(self->source, px, lowWord(yBits));

    self->keys[0] = func_0038E4BC(self->source, D_0071E0D0);
#ifdef VERSION_SCPS_15096
    self->keys[1] = func_0038E4BC(self->source, "no1");
#else
    self->keys[1] = func_0038E4BC(self->source, D_0071E0D8);
#endif

    Cursor *cursor = new Cursor;
    func_0038C16C(cursor);
    self->target = cursor;
#ifdef VERSION_SCPS_15096
    func_0038C1A0(cursor, id);
#else
    func_0038C1A0(cursor, id, D_0071E0A8, D_0071E0C0);
#endif
    func_0038C444(self->target, 1);
    if (reset)
        func_0038CB18(self, m2c_ee_ppacw((s128)zw, (s128)zw));

    ChoiceVec p;
    if (second) {
        self->index = 1;
        func_0038CB90(self, 1, 0.2f);
        p.q = func_0038EE1C(self->source, self->keys[1], 0);
    } else {
        self->index = 0;
        func_0038CB90(self, 0, 0.2f);
        p.q = func_0038EE1C(self->source, self->keys[0], 0);
    }
    self->duration = 1.0f;
    func_0038C44C(self->target, p[0] + 0.05f, p[1] + 0.02f, self->duration);
}
