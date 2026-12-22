// Up and down input of the options lists: move the selected index with wrap-around, start the matching arrow pulse
// and, on the screen position page, move the saved vertical offset by 0.1 within -0.8 and 0.8.
#include "common.h"

struct Vec4;
/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
    void operator=(f32 value) const;
};
struct Vec4 {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

/* Table keys and table values are both copied as two quadwords. */
struct Name { u128 a, b; };

/* The list handlers use adjacent state and index fields at 0x188 and 0x18c. */
struct State {
    u8 pad0[0xD4];
    f32 pulse[2];
    u8 padDC[0xA4];
    f32 sidePulse[2];
    u32 state;
    s32 index;
};

extern "C" {
extern Name D_006F5130, D_006F5150, D_006F5170;
extern Name D_006F51A0, D_006F51C0, D_006F51E0;
void *func_002716BC(void);
Name func_003714A0(void *, const Name &);
void func_003714F4(void *, const Name &, const Name &);
u128 func_0044BD80(u128, s32, f32);
void func_002A36FC(State *, s32);
void func_00362178(const Name &);
}

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: the lane is shifted down with the quadword funnel shift; the nops are the
       padding the lane helper carries before the shift amount is set. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    f32 f;
    /* matching device: the sll keeps the lane sign-extended in a general register. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void Lane::operator=(f32 value) const { vector->q = func_0044BD80(vector->q, index, value); }

static inline Vec4 GetVector(void *table, const Name &key)
{
    Vec4 result;
    result.q = func_003714A0(table, key).a;
    return result;
}

static inline void SetVector(void *table, Name key, const Vec4 &vector)
{
    Name value;
    value.a = vector.q;
    value.b = 0;
    func_003714F4(table, key, value);
}

#ifdef VERSION_SCPS_15096
enum { FIRST_OPTION = 0 };
#else
enum { FIRST_OPTION = 1 };
#endif

extern "C" void func_002A41D0(State *p)
{
    u32 state = p->state;
    if (state == 1) {
        p->index = p->index == FIRST_OPTION ? 6 : p->index - 1;
    } else if (state == 0) {
        p->index = p->index == FIRST_OPTION ? 6 : p->index - 1;
    } else if (state == 2) {
        p->index = p->index == 0 ? 5 : p->index - 1;
    } else if (state == 3) {
        p->index = p->index == 0 ? 5 : p->index - 1;
    }

    if (state < 2) {
        if (p->index == 5)
            p->pulse[0] = 2.0f;
        if (p->index == 6)
            p->pulse[1] = 2.0f;
    } else if (state == 2) {
        if (p->index == 4)
            p->pulse[0] = 2.0f;
        if (p->index == 5)
            p->pulse[1] = 2.0f;
    } else if (state == 3) {
        if (p->index == 2)
            p->sidePulse[0] = 2.0f;
        if (p->index == 3)
            p->sidePulse[1] = 2.0f;
        if (p->index == 4)
            p->pulse[0] = 2.0f;
        if (p->index == 5)
            p->pulse[1] = 2.0f;
    } else if (state == 5) {
        Vec4 offset = GetVector(func_002716BC(), Name(D_006F5130));
        offset[1] = offset[1] - 0.1f;
        if (offset[1] <= -0.8f)
            offset[1] = -0.8f;
        SetVector(func_002716BC(), D_006F5150, offset);
    } else if (state == 7) {
        return;
    }
    func_00362178(Name(D_006F5170));
    func_002A36FC(p, 0);
}

extern "C" void func_002A448C(State *p)
{
    u32 state = p->state;
    if (state == 1) {
        p->index = p->index == 6 ? FIRST_OPTION : p->index + 1;
    } else if (state == 0) {
        p->index = p->index == 6 ? FIRST_OPTION : p->index + 1;
    } else if (state == 2) {
        p->index = p->index == 5 ? 0 : p->index + 1;
    } else if (state == 3) {
        p->index = p->index == 5 ? 0 : p->index + 1;
    }

    if (state < 2) {
        if (p->index == 5)
            p->pulse[0] = 2.0f;
        if (p->index == 6)
            p->pulse[1] = 2.0f;
    } else if (state == 2) {
        if (p->index == 4)
            p->pulse[0] = 2.0f;
        if (p->index == 5)
            p->pulse[1] = 2.0f;
    } else if (state == 3) {
        if (p->index == 2)
            p->sidePulse[0] = 2.0f;
        if (p->index == 3)
            p->sidePulse[1] = 2.0f;
        if (p->index == 4)
            p->pulse[0] = 2.0f;
        if (p->index == 5)
            p->pulse[1] = 2.0f;
    } else if (state == 5) {
        Vec4 offset = GetVector(func_002716BC(), Name(D_006F51A0));
        offset[1] = offset[1] + 0.1f;
        if (offset[1] >= 0.8f)
            offset[1] = 0.8f;
        SetVector(func_002716BC(), D_006F51C0, offset);
    } else if (state == 7) {
        return;
    }
    func_00362178(Name(D_006F51E0));
    func_002A36FC(p, 0);
}
