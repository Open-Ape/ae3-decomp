/* matching device: -mvu0-use-vf1-vf31 enables full-width camera interpolation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct CinemaState {
    int unknown;
    u8 pending;
    int phase;
    int tail[2];
};
struct MenuManager;
struct CinemaName { s128 name[2]; };
struct Timeline {
    int unknown;
    f32 time;
    int pad, count, frame, field14;
#ifndef VERSION_SCPS_15096
    f32 position;
#endif
};

extern "C" {
/* matching device: weak linkage preserves the conditional loads in the branch delay slots. */
extern CinemaState *D_006A5A98 __attribute__((weak));
void *_Znwj(unsigned int);
void func_00132930(CinemaState *);
void func_0038ADB4(MenuManager *);
f32 func_0044BD5C(u128, s32);
u128 func_0044BD80(u128, s32, f32);
extern MenuManager *D_006A5B08;
}

static inline CinemaState *cinema()
{
    if (!D_006A5A98) {
        CinemaState *state = (CinemaState *)_Znwj(sizeof(CinemaState));
        func_00132930(state);
        D_006A5A98 = state;
    }
    return D_006A5A98;
}

static inline u8 start(CinemaState *state)
{
    if (state->pending) {
        state->pending = 0;
        return 1;
    }
    return 0;
}

static inline u8 in_phase(CinemaState *state, int phase) { return state->phase == phase; }

static inline MenuManager *manager()
{
    if (!D_006A5B08) {
        MenuManager *m = (MenuManager *)_Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

struct Vec4;

/* A lane of a vector: reads shift it down, writes go through the out-of-line setter. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 f);
    void operator=(const ElemRef &other);
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    f32 f;
    /* matching device: retain the EE shift latency and extract the low float word. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 f) { p->q = func_0044BD80(p->q, i, f); }
inline void ElemRef::operator=(const ElemRef &other)
{
    f32 f = func_0044BD5C(other.p->q, other.i);
    p->q = func_0044BD80(p->q, i, f);
}

extern "C" {
extern Timeline *D_006A59F8;
extern void *D_006A5AA0, *D_006A5AA4;
extern char D_00699D38[];
extern u8 D_006326B0;
extern Vec4 D_00730460, D_00730480, D_00730490, D_007304A0;
extern f32 D_007304B0;
extern s32 D_00730474;
/* matching device: pass vectors as u128; the definition uses s128. */
void func_00115884(void *, u128);
/* matching device: pass vectors as u128; the definition uses s128. */
void func_001158B8(void *, u128);
/* matching device: type the cast as a pointer and the result as unsigned; the definition uses an integer and s128. */
u128 func_00117A54(void *, int);
/* matching device: pass the display; the definition ignores it. */
int func_001256E0(void *);
void func_00125E90(void *, int);
void func_00125EC8(void *);
void func_00125F60(void *, int, char *, int, f32);
void func_0013273C(void *, f32, f32, f32);
/* matching device: pass the next callback as a function pointer; the definition stores an integer. */
void func_0013296C(CinemaState *, void (*)(void));
/* matching device: pass the frame; the definition ignores it. */
void func_00133D8C(int);
int func_0026CC60(void);
s32 func_00362178(CinemaName *);
/* matching device: use the result as an integer; the definition returns a pointer. */
int func_0038AA78(void *, int);
int func_0038AE10(MenuManager *, int, int);
/* matching device: type the menu as a pointer; the definition uses an integer. */
void func_0038B048(MenuManager *, int);
/* matching device: pass the address of the caller's own copy; the definition takes the descriptor by value. */
void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
/* matching device: pass the color as u128; the definition takes an integer vector. */
void func_0038BC28(MenuManager *, int, u128);
void *func_00497C90(int);
}

static inline u8 skipped()
{
    if (D_006326B0)
        return func_0026CC60() ^ 1;
    return 0;
}

struct Input {
    int unknown, buttons;
    f32 x, y, z, axis;
};

/* The camera path of the subject and the frames it runs between. */
struct Subject {
    Vec4 from, to;
    s32 start, end;
};

extern "C" {
extern Subject D_00730430;
extern u8 D_00730584, D_0073058C;
extern int D_00730588;
extern Input D_006496F8;
extern CinemaName D_006C8E40, D_006C8E60, D_006C8E80, D_006C8EA0;
extern char D_006C8B78[], D_006C8B88[], D_006C8EC0[], D_006C8ED8[];
/* matching device: type the camera as a pointer; the definition uses an integer. */
int func_001159A4(void *, int);
/* matching device: pass the field of view as a float; the definition omits the second argument. */
void func_001158EC(void *, f32);
/* matching device: pass vectors as u128; the definition uses s128. */
void func_00117A28(void *, int, u128);
/* matching device: pass the unused blend value and ignore the result; the definition omits the one and returns the other. */
void func_00117B04(void *, int, int, f32);
/* matching device: pass the cast; the definition ignores it. */
void func_00118104(void *);
/* matching device: pass the bounded flag as an int; the definition takes a byte. */
void func_00118114(void *, int, int, int);
void func_0012576C(void *, u128, u128);
void func_0013AEB0(void);
void func_00135DDC(void);
void func_001373B4(void);
}

static inline u128 mix(u128 a, u128 b, f32 t)
{
    Vec from = (Vec)a, to = (Vec)b, delta;
    delta = __builtin_mips5900_vsub(15, to, from, delta);
    delta = __builtin_mips5900_vmulf(15, delta, t, delta);
    return (u128)__builtin_mips5900_vadd(15, from, delta, from);
}

static inline u128 where(void *cast, int id) { return func_00117A54(cast, id); }
static inline u8 in_first_phase(CinemaState *state) { return state->phase == 1; }

extern "C" void func_001367A4(void)
{
    MenuManager *m = manager();
    if (start(cinema())) {
        D_0073058C = 1;
        D_00730584 = 0;
        {
            void *cast = D_006A5AA4;
            func_00117A28(cast, D_00730474, D_00730460.q);
        }
        {
            void *view = D_006A5AA0;
            int bone = func_001159A4(view, 0);
            void *cast = D_006A5AA4;
            func_00118114(cast, bone, 1, 2);
        }
        D_00730460.q = func_00117A54(D_006A5AA4, D_00730474);
        D_00730480.q = D_00730460.q;
        D_00730480[1] = D_00730460[1] + 8.0f;
        D_00730490[0] = D_00730460[0];
        D_00730490[1] = D_00730460[1] + 18.0f;
        D_00730490[2] = D_00730460[2] + 30.0f;
        D_007304A0[0] = D_00730460[0];
        D_007304A0[1] = D_00730460[1] + 57.6f;
        D_007304A0[2] = D_00730460[2] + 120.0f;
        {
            void *view = D_006A5AA0;
            func_00115884(view, mix(D_00730490.q, D_007304A0.q, D_007304B0));
        }
        void *camera = D_006A5AA0;
        func_001158B8(camera, D_00730480.q);
        func_001158EC(D_006A5AA0, 60.0f);
        CinemaName name;
        CinemaName *key = &name;
        D_00730588 = func_0038AE10(m, 4, 16);
        __builtin_memcpy(key, &D_006C8E40, sizeof(*key));
        func_0038B5C0(m, D_00730588, D_006C8B78, D_006C8EC0, key);
        func_0038BC28(m, D_00730588, MakeVec4(0.7f, 0.7f, 0.7f, 0.7f));
        func_00125F60(func_00497C90(0), 0, D_006C8B88, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    if (in_first_phase(cinema())) {
        if (D_006326B0)
            return;
        char *pad = D_00699D38;
        Input *stick = &D_006496F8;
        if (func_0038AA78(pad, 0) != 9) {
            CinemaName name;
            if (func_001256E0(func_00497C90(0)) & D_0073058C) {
                name = D_006C8E60;
                func_00362178(&name);
                func_0038B048(m, D_00730588);
                func_00125F60(func_00497C90(0), 1, D_006C8ED8, 0, -1.0f);
                func_00125E90(func_00497C90(0), 4);
                D_0073058C = 0;
            } else if (func_0038AA78(pad, 0) == 5) {
                name = D_006C8E80;
                func_00362178(&name);
                D_00730584 = 1;
            } else if (func_0038AA78(pad, 0) == 6) {
                name = D_006C8EA0;
                func_00362178(&name);
                func_0013296C(cinema(), func_00135DDC);
                int frame = D_00730430.start;
#ifdef VERSION_SCPS_15096
                /* matching device: keep the frame store ahead of the time update. */
                volatile Timeline *line = D_006A59F8;
                line->frame = frame;
                line->time = (f32)(frame + 1) * 0.016666666f;
#else
                Timeline *line = D_006A59F8;
                line->frame = frame;
                f32 next = frame + 1;
                /* matching device: read the frame again only after the converted time is ready. */
                __asm__("" : "+r"(frame) : "f"(next));
                next *= 0.016666666f;
                line->time = next;
                line->position = (f32)frame;
#endif
                D_00730430.from[1] = 0.0f;
                void *cast = D_006A5AA4;
                func_00117A28(cast, D_00730474, D_00730430.from.q);
                func_00117B04(D_006A5AA4, D_00730474, 1, 1.0f);
            } else if (func_0038AA78(pad, 0) == 10) {
                func_00125EC8(func_00497C90(0));
            } else if (!D_0073058C) {
                {
                    void *cast = D_006A5AA4;
                    func_00117A28(cast, D_00730474, D_00730460.q);
                }
                func_00118114(D_006A5AA4, func_001159A4(D_006A5AA0, 0), 1, 2);
                D_00730460.q = where(D_006A5AA4, D_00730474);
                D_00730480.q = D_00730460.q;
                D_00730480[1] = D_00730460[1] + 8.0f;
                D_00730490[0] = D_00730460[0];
                D_00730490[1] = D_00730460[1] + 18.0f;
                D_00730490[2] = D_00730460[2] + 30.0f;
                D_007304A0[0] = D_00730460[0];
                D_007304A0[1] = D_00730460[1] + 57.6f;
                D_007304A0[2] = D_00730460[2] + 120.0f;
                D_007304B0 += stick->axis * 0.02f;
                if (D_007304B0 <= 0.0f)
                    D_007304B0 = 0.0f;
                if (D_007304B0 >= 1.0f)
                    D_007304B0 = 1.0f;
                Vec from = (Vec)D_00730490.q;
                Vec delta = (Vec)D_007304A0.q;
                delta = __builtin_mips5900_vsub(15, delta, from, delta);
                delta = __builtin_mips5900_vmulf(15, delta, D_007304B0, delta);
                func_00115884(D_006A5AA0, (u128)__builtin_mips5900_vadd(15, from, delta, from));
                void *camera = D_006A5AA0;
                func_001158B8(camera, D_00730480.q);
                func_0012576C(func_00497C90(0), D_00730430.from.q, D_00730460.q);
            } else {
                func_00118104(D_006A5AA4);
            }
        }
    }
    if (in_phase(cinema(), 2))
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        if (skipped())
            func_0013296C(cinema(), func_0013AEB0);
        func_00133D8C(D_00730430.start);
        if (D_00730584) {
            *(v4si *)&D_00730430.to = *(v4si *)&D_00730460;
            D_00730430.to[1] = 8.0f;
            func_00117B04(D_006A5AA4, D_00730474, 1, 1.0f);
            func_0013296C(cinema(), func_001373B4);
        }
    }
}
