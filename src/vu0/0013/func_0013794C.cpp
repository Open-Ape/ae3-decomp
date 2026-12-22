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
extern Vec4 D_00730460;
extern s32 D_00730450, D_00730474;
/* matching device: pass vectors as u128; the definition uses s128. */
void func_00115884(void *, u128);
/* matching device: pass vectors as u128; the definition uses s128. */
void func_001158B8(void *, u128);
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

static inline void show_frame(int frame)
{
    Timeline *line = D_006A59F8;
    line->frame = frame;
    line->time = (f32)(frame + 1) * 0.016666666f;
#ifndef VERSION_SCPS_15096
    line->position = (f32)frame;
#endif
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

struct RecordState;
struct RecordResource {
    int unknown[2];
    f32 length;
};
struct ResourceLoader { char unknown; };

extern "C" {
void func_0038D4FC(RecordState *);
}

/* The recording that plays along with the studio camera. */
struct RecordState {
    RecordResource *resource;
    int unknown4, unknown8, unknownC, unknown10, unknown14, unknown18;
    RecordState()
    {
        resource = 0;
        unknown8 = 0;
        unknown4 = 0;
        unknownC = 0;
        unknown10 = 0;
        unknown14 = 0;
    }
    ~RecordState() { func_0038D4FC(this); }
};

extern "C" {
extern Subject D_00730430;
extern s32 D_00730454, D_00730470;
extern Vec4 D_00730410, D_007305C0, D_007305D0;
extern f32 D_007303E4, D_007303E8, D_007303EC, D_007303F0, D_00730420;
extern f32 D_007305B0, D_007305B4, D_007305E8, D_007305EC;
extern s8 D_00730598, D_007305A0;
extern u8 D_007305A8, D_007305E0;
extern int D_007305AC;
extern RecordState *D_007305E4;
extern ResourceLoader *D_006A3320;
extern Input D_006496F8;
extern CinemaName D_006C8FF0, D_006C9010, D_006C9030, D_006C9050, D_006C9070;
extern char D_006C8B78[], D_006C8B88[], D_006C9090[], D_006C90D8[];
extern char D_006C90A8[], D_006C90C0[], D_006C90C8[], D_006C90F0[], D_006C90F8[];
void func_0011587C(void *, int);
/* matching device: return the vector as u128; the definition uses s128. */
u128 func_0011589C(void *);
/* matching device: return the vector as u128; the definition uses s128. */
u128 func_001158D0(void *);
/* matching device: pass the field of view as a float; the definition omits the second argument. */
void func_001158EC(void *, f32);
f32 func_00115904(void *);
/* matching device: pass vectors as u128; the definition uses s128. */
void func_00117A28(void *, int, u128);
/* matching device: type the cast as a pointer; the definition uses an integer. */
void func_00117AC8(void *, int, int);
void func_00117B8C(void *, int, CinemaName *, f32);
void func_0026CD6C(f32);
void *func_002716BC(void);
CinemaName func_0035AB88(char *);
s32 func_003713F8(void *, CinemaName *);
/* matching device: use the result as a pointer; the definition returns an integer. */
void *func_0038FCC4(ResourceLoader *, char *, char *, char *);
void func_0038D280(RecordState *);
void func_0038D2DC(RecordState *, void *);
void func_0038D610(RecordState *, int);
void func_0038D9CC(RecordState *, int);
void func_0038DA5C(RecordState *, int);
/* matching device: pass the scaled flag as an int; the definition takes a byte. */
void func_0038DC78(RecordState *, int, int, f32);
int func_0038E4BC(RecordState *, char *);
/* matching device: type the recording as a pointer; the definition uses an integer. */
void func_0038EFC8(RecordState *, f32);
f32 sinf(f32);
f32 cosf(f32);
void func_0013AEB0(void);
void func_001367A4(void);
void func_00138638(void);
void func_0013794C(void);
}

static inline ResourceLoader *loader()
{
    if (!D_006A3320)
        D_006A3320 = new ResourceLoader;
    return D_006A3320;
}

static inline bool is_reversed(void *settings, CinemaName *name)
{
    return (u8)func_003713F8(settings, name) ^ 1;
}

static inline void release_state_register()
{
    /* matching device: keep the state address out of s1, which the last phase uses again. */
    register int held __asm__("$17");
    __asm__ volatile ("" : "=r"(held));
}

static inline void release()
{
    func_0038D4FC(D_007305E4);
    delete D_007305E4;
}

extern "C" void func_0013794C(void)
{
    MenuManager *m = manager();
    if (!D_00730598)
        D_00730598 = 1;
    if (!D_007305A0)
        D_007305A0 = 1;
    if (start(cinema())) {
        D_007305A8 = 0;
        D_007303E4 = 0.0f;
        D_007303EC = 0.0f;
        void *view = D_006A5AA0;
        func_0011587C(view, D_00730470);
        if (D_00730430.start) {
            {
                void *view = D_006A5AA0;
                func_00115884(view, D_00730430.from.q);
            }
            {
                void *view = D_006A5AA0;
                func_001158B8(view, D_00730410.q);
            }
            if ((D_00730420 < 20.0f) | (D_00730420 > 60.0f))
                D_00730420 = 60.0f;
            {
                void *view = D_006A5AA0;
                func_001158EC(view, D_00730420);
            }
            {
                void *view = D_006A5AA0;
                D_007305C0.q = func_0011589C(view);
            }
            {
                void *view = D_006A5AA0;
                D_007305D0.q = func_001158D0(view);
            }
            D_007303E4 = D_007303E8;
            D_007303EC = D_007303F0;
        } else {
            D_007305C0.q = D_00730430.from.q;
            D_007305C0[1] = 8.0f;
            void *camera = D_006A5AA0;
            func_00115884(camera, D_007305C0.q);
            D_007305D0.q = D_00730430.from.q;
            D_007305D0[2] = 1.0f;
            D_007305D0[1] = 8.0f;
            {
                void *view = D_006A5AA0;
                func_001158B8(view, D_007305D0.q);
            }
            {
                void *view = D_006A5AA0;
                D_007305B4 = func_00115904(view);
            }
            camera = D_006A5AA0;
            func_001158EC(camera, 60.0f);
            f32 high = 22.0f;
            D_007303EC = 0.0f;
            /* matching device: refer to the upper limit once more so that it takes the first float register. */
            __asm__("" : "+m"(D_007303EC) : "f"(high));
            if (D_007303EC >= high)
                D_007303EC = high;
            else if (D_007303EC <= -22.0f)
                D_007303EC = -22.0f;
        }
        CinemaName name;
        CinemaName *key = &name;
        D_007305AC = func_0038AE10(m, 4, 16);
        __builtin_memcpy(key, &D_006C8FF0, sizeof(*key));
        func_0038B5C0(m, D_007305AC, D_006C8B78, D_006C9090, key);
        func_0038BC28(m, D_007305AC, MakeVec4(0.7f, 0.7f, 0.7f, 0.7f));
        RecordState *record = new RecordState;
        D_007305E4 = record;
        func_0038D2DC(record, func_0038FCC4(loader(), D_006C90C8, D_006C90A8, D_006C90C0));
        func_0038D610(record, 16);
        func_0038DA5C(D_007305E4, 12);
        func_0038D280(D_007305E4);
        D_007305E8 = D_007305E4->resource->length - 1.0f;
        D_007305EC = 0.0f;
        D_007305E0 = 1;
        show_frame(D_00730450);
        D_007305B0 = 0.0f;
        func_0026CD6C(0.1f);
        func_00125F60(func_00497C90(0), 0, D_006C8B88, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_006326B0)
            return;
        char *pad = D_00699D38;
        Input *stick = &D_006496F8;
        func_0038AA78(pad, 0);
        if (D_007305E0) {
            if (func_001256E0(func_00497C90(0))) {
                CinemaName name = D_006C9010;
                func_00362178(&name);
                func_0038B048(m, D_007305AC);
                D_007305E0 = 0;
                func_00125F60(func_00497C90(0), 1, D_006C90D8, 0, -1.0f);
                func_00125E90(func_00497C90(0), 4);
            }
        } else {
            if (func_0038AA78(pad, 0) == 5) {
                CinemaName name = D_006C9030;
                func_00362178(&name);
                D_007305A8 = 1;
            } else if (func_0038AA78(pad, 0) == 6) {
                CinemaName name = D_006C9050;
                func_00362178(&name);
                func_00117AC8(D_006A5AA4, D_00730474, 1);
                func_00117A28(D_006A5AA4, D_00730474, D_00730460.q);
                name = D_006C9070;
                {
                    void *cast = D_006A5AA4;
                    func_00117B8C(cast, D_00730474, &name, 1.0f);
                }
                show_frame(D_00730454);
                func_0013296C(cinema(), func_001367A4);
            } else if (func_0038AA78(pad, 0) == 10) {
                func_00125EC8(func_00497C90(0));
            }
            if (stick->x != 0.0f) {
                D_007303E4 -= stick->x * 0.01f;
                if (D_007303E4 <= -3.1415927f)
                    D_007303E4 += 6.2831855f;
                if (D_007303E4 >= 3.1415927f)
                    D_007303E4 -= 6.2831855f;
            }
            if (stick->y != 0.0f) {
                void *settings = func_002716BC();
                f32 rate = 0.1f;
                CinemaName name = func_0035AB88(D_006C90F8);
                if (is_reversed(settings, &name))
                    rate = -0.1f;
                D_007303EC += stick->y * rate;
                if (D_007303EC >= 22.0f)
                    D_007303EC = 22.0f;
                else if (D_007303EC <= -22.0f)
                    D_007303EC = -22.0f;
            }
        }
        f32 x = -sinf(D_007303E4) * 10.0f;
        f32 z = -cosf(D_007303E4) * 10.0f;
        D_007305D0[0] = D_007305C0[0] + x;
        D_007305D0[2] = D_007305C0[2] + z;
        D_007305D0[1] = D_007305C0[1] - D_007303EC;
        void *camera = D_006A5AA0;
        func_001158B8(camera, D_007305D0.q);
        f32 zoom = func_00115904(D_006A5AA0);
        if (stick->axis != 0.0f) {
            zoom += stick->axis * 0.4f;
            zoom >?= 20.0f;
            zoom <?= 60.0f;
        }
        if ((s32)(D_007305B4 * 100.0f) != (s32)(zoom * 100.0f)) {
            if (D_007305B0 >= 0.44f - 0.04f)
                D_007305B0 = 0.44f;
            else
                D_007305B0 += 0.04f;
        } else {
            if (D_007305B0 <= 0.016f)
                D_007305B0 = 0.0f;
            else
                D_007305B0 -= 0.016f;
        }
        camera = D_006A5AA0;
        D_007305B4 = zoom;
        func_001158EC(camera, zoom);
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        f32 zoom = func_00115904(D_006A5AA0);
        zoom -= 20.0f;
        zoom *= (1.0f / 40.0f);
        func_0038D9CC(D_007305E4, 8);
        func_0038EFC8(D_007305E4, 1.0f - zoom);
        func_0038DC78(D_007305E4, func_0038E4BC(D_007305E4, D_006C90F0), 0, 0.7f);
        release_state_register();
    }
    if (in_phase(cinema(), 3)) {
        func_00133D8C(D_00730450);
        if (skipped()) {
            release();
            func_0013296C(cinema(), func_0013AEB0);
        }
        if (D_007305A8) {
            release();
            func_0013296C(cinema(), func_00138638);
        }
    }
}
