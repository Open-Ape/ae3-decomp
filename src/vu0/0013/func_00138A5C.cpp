#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 is the flag set of the neighbouring vector code. */

typedef float Vec __attribute__((vector_size(16)));

struct CinemaState {
    s32 unknown;
    u8 pending;
    s32 phase;
    s32 tail[2];
    bool Start() { if (pending) { pending = 0; return true; } return false; }
    bool InPhase(s32 n) { return phase == n; }
};
struct Name { s128 w[2]; Name(const Name &); };
struct Layout { u8 head[8]; f32 length; };
struct Group { Layout *layout; s32 tracks, slots, field0C, field10, field14, field18; };
struct Loader { u8 empty; };
struct Table;
struct Camera;
struct Actors;
struct Timeline {
    s32 unknown; f32 time; s32 unk08, count, frame, unk14;
#ifndef VERSION_SCPS_15096
    f32 position;
#endif
};
struct Input { s32 unk00, buttons; f32 x, y, z, axis; };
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

struct Path { Vec4 start, end; s32 first, last; };

extern "C" {
/* matching device: weak linkage preserves the conditional loads in the branch delay slots. */
extern CinemaState *D_006A5A98 __attribute__((weak));
extern Loader *D_006A3320;
extern Camera *D_006A5AA0;
extern Actors *D_006A5AA4;
extern Timeline *D_006A59F8;
extern Input D_006496F8;
extern char D_00699D38[];
extern u8 D_006326B0;
extern const char D_006C90A8[], D_006C90C0[], D_006C90C8[], D_006C90F8[];
extern f32 D_007303E4, D_007303E8, D_007303EC, D_007303F0;
extern Vec4 D_00730400, D_00730410;
extern f32 D_00730420;
extern Path D_00730430;
extern Vec4 D_00730440;
extern s32 D_00730470;
extern s8 D_00730608;
extern s32 D_00730610, D_00730614, D_00730618;
extern Vec4 D_00730620;
extern f32 D_00730630, D_00730634;
extern Group *D_00730638;
extern f32 D_0073063C, D_00730640;

/* matching device: objects are typed here, and names are returned and passed by value; several matched definitions take
   plain words or untyped pointers, or declare fewer arguments. */
void *_Znwj(unsigned int);
void _ZdlPv(void *);
void func_00115884(Camera *, u128);
u128 func_0011589C(Camera *);
void func_001158B8(Camera *, u128);
u128 func_001158D0(Camera *);
void func_001158EC(Camera *, f32);
f32 func_00115904(Camera *);
void func_001156B8(Camera *, s32, s32, u128);
void func_00115738(Camera *, s32, s32, u128);
void func_001157E4(Camera *, s32, s32, f32);
void func_00116970(Actors *, s32);
void func_00132930(CinemaState *);
void func_0013273C(Timeline *, f32, f32, f32);
void func_0013296C(CinemaState *, void (*)());
void func_00133C00(s32, s32);
void func_00133D8C(s32);
void func_001393D0();
void func_0013AEB0();
/* matching device: the matched definition returns a s32. */
bool func_0026CC60();
/* matching device: the matched definition returns an untyped pointer. */
Table *func_002716BC();
Name func_0035AB88(const char *);
s32 func_003713F8(Table *, Name);
/* matching device: the matched definition returns an untyped pointer. */
s32 func_0038AA78(void *, s32);
void func_0038D280(Group *);
void func_0038D2DC(Group *, Layout *);
void func_0038D4FC(Group *);
void func_0038D610(Group *, s32);
void func_0038D9CC(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038EFC8(Group *, f32);
Layout *func_0038FCC4(Loader *, const char *, const char *, const char *);
u128 func_0044BD80(u128, s32, f32);
f32 sinf(f32);
f32 cosf(f32);
}

inline Lane::operator f32() const
{
    u128 t;
    f32 f;
    /* matching device: shift the lane down to the low word and read it as a scalar. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void Lane::operator=(f32 value) const { vector->q = func_0044BD80(vector->q, index, value); }

static inline CinemaState *cinema()
{
    if (!D_006A5A98) {
        CinemaState *state = (CinemaState *)_Znwj(sizeof(CinemaState));
        func_00132930(state);
        D_006A5A98 = state;
    }
    return D_006A5A98;
}

static inline Loader *loader()
{
    if (!D_006A3320)
        D_006A3320 = (Loader *)_Znwj(sizeof(Loader));
    return D_006A3320;
}

static inline Group *newGroup()
{
    Group *g = (Group *)_Znwj(sizeof(Group));
    g->layout = 0;
    g->slots = 0;
    g->tracks = 0;
    g->field0C = 0;
    g->field10 = 0;
    g->field14 = 0;
    return g;
}

static inline void load(Group *g, const char *name)
{
    func_0038D2DC(g, func_0038FCC4(loader(), name, D_006C90A8, D_006C90C0));
    func_0038D610(g, 16);
}

static inline void deleteGroup(Group *g)
{
    if (g) {
        func_0038D4FC(g);
        _ZdlPv(g);
    }
}

static inline bool skipped()
{
    if (!D_006326B0)
        return false;
    return !func_0026CC60();
}

/* Plays back the camera path of a recording, lets the player turn and zoom the camera, and records the result. */
extern "C" void func_00138A5C()
{
    if (!D_00730608)
        D_00730608 = 1;
    if (cinema()->Start()) {
        s32 last = D_00730430.last;
        /* matching device: fixed register for the first frame. */
        register s32 first asm("$14") = D_00730430.first;
        /* matching device: "last" is read before "first" is stored. */
        asm("" : "+r"(first) : "r"(last));
        D_00730610 = first;
        D_00730614 = last;
        D_00730618 = 0;
        D_00730634 = 0.0f;
        D_00730620.q = func_001158D0(D_006A5AA0);
        D_00730630 = func_00115904(D_006A5AA0);
        D_00730638 = newGroup();
        load(D_00730638, D_006C90C8);
        func_0038DA5C(D_00730638, 12);
        func_0038D280(D_00730638);
        D_0073063C = D_00730638->layout->length - 1.0f;
        D_00730640 = 0.0f;
    }
    cinema();
    if (cinema()->InPhase(1)) {
        if (D_006326B0)
            return;
        func_0038AA78(D_00699D38, 0);
        Vec4 pos; /* the step of this frame first, then the camera position */
        Vec from = (Vec)D_00730430.start.q;
        f32 t = (f32)D_00730618 / ((f32)D_00730430.last - (f32)D_00730430.first);
        Vec to = (Vec)D_00730440.q;
        Vec delta = __builtin_mips5900_vsub(15, to, from, to);
        delta = __builtin_mips5900_vmulf(15, delta, t, delta);
        pos.q = (u128)delta;
        func_00115884(D_006A5AA0, (u128)__builtin_mips5900_vadd(15, from, delta, from));
        D_00730620.q = (u128)__builtin_mips5900_vadd(15, (Vec)D_00730620.q, (Vec)pos.q, (Vec)D_00730620.q);
        D_006A59F8->frame = D_00730610;
        D_006A59F8->time = (f32)(D_00730610 + 1) * 0.016666666f;
#ifndef VERSION_SCPS_15096
        D_006A59F8->position = (f32)D_00730610;
#endif
        pos.q = func_0011589C(D_006A5AA0);
        Input *input = &D_006496F8;
        if (input->x != 0.0f) {
            D_007303E4 -= input->x * 0.01f;
            if (D_007303E4 <= -3.1415927f)
                D_007303E4 += 6.2831855f;
            if (D_007303E4 >= 3.1415927f)
                D_007303E4 -= 6.2831855f;
        }
        f32 x = -sinf(D_007303E4) * 10.0f;
        f32 z = -cosf(D_007303E4) * 10.0f;
        D_00730620[0] = pos[0] + x;
        D_00730620[2] = pos[2] + z;
        if (input->y != 0.0f) {
            Table *table = func_002716BC();
            f32 rate = 0.1f;
            u8 differs = func_003713F8(table, func_0035AB88(D_006C90F8));
            differs ^= 1;
            if (differs)
                rate = -0.1f;
            D_007303EC += input->y * rate;
            if (D_007303EC >= 22.0f)
                D_007303EC = 22.0f;
            else if (D_007303EC <= -22.0f)
                D_007303EC = -22.0f;
        }
        D_00730620[1] = pos[1] - D_007303EC;
        /* matching device: read the object pointer before the other arguments, as a member call does. */
        Camera *camera = D_006A5AA0;
        func_001158B8(camera, D_00730620.q);
        f32 zoom = func_00115904(D_006A5AA0);
        if (input->axis != 0.0f) {
            zoom += input->axis * 0.4f;
            zoom = zoom >? 20.0f;
            zoom = zoom <? 60.0f;
        }
        if ((s32)(D_00730630 * 100.0f) != (s32)(zoom * 100.0f)) {
            if (D_00730634 >= 0.39999998f)
                D_00730634 = 0.44f;
            else
                D_00730634 += 0.04f;
        } else {
            if (D_00730634 <= 0.016f)
                D_00730634 = 0.0f;
            else
                D_00730634 -= 0.016f;
        }
        D_00730630 = zoom;
        func_001158EC(D_006A5AA0, zoom);
        func_001156B8(D_006A5AA0, D_00730470, D_00730610, func_0011589C(D_006A5AA0));
        func_00115738(D_006A5AA0, D_00730470, D_00730610, func_001158D0(D_006A5AA0));
        func_001157E4(D_006A5AA0, D_00730470, D_00730610, func_00115904(D_006A5AA0));
        func_00116970(D_006A5AA4, D_00730610);
    }
    if (cinema()->InPhase(2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_00133C00(0, 0);
        f32 t = func_00115904(D_006A5AA0);
        t -= 20.0f;
        t *= 0.0249999985f; /* 1 / 40, rounded down */
        /* matching device: keeps a saved register in use here, which moves the state address to the next one. */
        register s32 busy asm("$17");
        asm("" : "=r"(busy));
        asm("" : "+f"(t) : "r"(busy));
        f32 level = 1.0f - t;
        func_0038D9CC(D_00730638, 8);
        func_0038EFC8(D_00730638, level);
        /* matching device: keeps t in its own register up to here. */
        asm("" : : "f"(t));
    }
    if (cinema()->InPhase(3)) {
        func_00133D8C(D_00730610);
        if (skipped()) {
            func_0038D4FC(D_00730638);
            deleteGroup(D_00730638);
            func_0013296C(cinema(), func_0013AEB0);
        }
        if (D_00730614 <= D_00730610) {
            D_007303E8 = D_007303E4;
            D_007303F0 = D_007303EC;
            D_00730400.q = func_0011589C(D_006A5AA0);
            D_00730410.q = func_001158D0(D_006A5AA0);
            D_00730420 = func_00115904(D_006A5AA0);
            func_0038D4FC(D_00730638);
            deleteGroup(D_00730638);
            func_0013296C(cinema(), func_001393D0);
        }
        if (!D_006326B0) {
            D_00730610++;
            D_00730618++;
        }
    }
}
