#include "cinema_state.h"
#include "m2c_ee_packed.h"

/* Types inferred from the menu initialization and controller dispatch. */
typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef struct { s128 name[2]; } CinemaName;
typedef union { s128 bits; f32 lane[4]; } Position;

extern MenuManager *D_006A5B08;
extern char D_00699D38[];
extern void *D_006A5AAC, *D_006A5AA0, *D_00731184;
extern CinemaName D_006CBC20, D_006CBC40, D_006CBC60, D_006CBC80, D_006CBCA0;
extern char D_006CBCC0[], D_006CBCD0[], D_006CBCE0[];
extern int D_00731188;
extern CinemaChoice *D_007311EC;
extern _Bool D_007311E8;
extern u8 D_007311D4, D_007311D8;
extern f32 D_00649708, D_007311D0;
extern Position D_007311C0;

void func_0038ADB4(MenuManager *);
int func_0038AE10(MenuManager *, int, int);
void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
void func_0038B954(MenuManager *, int, int);
void func_0038C780(CinemaChoice *);
void func_0038C7A0(CinemaChoice *);
void func_0038C7B4(CinemaChoice *, int, int, int);
void func_0038CB18(CinemaChoice *, s128);
void func_0038CB90(CinemaChoice *, int, float);
int func_0038CC8C(CinemaChoice *);
void func_0038CC98(CinemaChoice *);
void func_0038CCB0(CinemaChoice *);
void *func_00497C90(int);
void func_00125F60(void *, int, void *, int, float);
void func_00125E90(void *, int);
void func_00125EC8(void *);
int func_0038AA78(void *, int);
s32 func_00362178(const CinemaName *);
void func_0013296C(CinemaState *, void (*)(void));
u8 *func_0012FB3C(void *);
void func_001158B8(void *, s128);
void func_0038D9CC(void *, s32);
void func_00150F44(void);
void func_0015119C(void);
void _ZdlPv(void *);

/* matching device: inline the lazy menu allocation at entry. */
static inline MenuManager *manager(void)
{
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

/* matching device: align each lane reference to one quadword. */
typedef struct { Position *p; int i; } Lane __attribute__((aligned(16)));

/* matching device: keep the first phase comparison byte-sized. */
static inline u8 in_first_phase(CinemaState *state)
{
    return state->phase == 1;
}

/* matching device: get and set a lane as in func_0044BD5C and func_0044BD80. */
static inline void *shift_x(Position *p, float step, Lane *r, Lane *w)
{
    void *actor = D_006A5AA0;
    s128 pos = p->bits;
    u128 t;
    f32 f;
    /* matching device: keep the scalar in t7 through both lane rotations. */
    register m2c_ee_v2di bits asm("t7");
    m2c_ee_v2di mask = (m2c_ee_v2di)(u128)0xFFFFFFFF;

    r->i = 0;
    /* matching device: keep the three delay instructions before the lane shift. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
            : "=r"(t) : "r"(r->i * 4), "r"(pos));
    /* matching device: extract the low word from the rotated vector. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    f += step;
    w->i = 0;
    /* matching device: use only the defined low word of the scalar. */
    asm("pand %0,%1,%2" : "=r"(bits) : "r"(f), "r"(mask));
    /* matching device: keep the three delay instructions before the lane shift. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(bits), "+r"(mask) : "r"(16 - w->i * 4));
    mask = __builtin_mips5900_pnor(mask, (m2c_ee_v2di)(u128)0);
    r->p = p;
    w->p = p;
    w->p->bits = (s128)__builtin_mips5900_por(__builtin_mips5900_pand((m2c_ee_v2di)pos, mask), bits);
    return actor;
}

void func_001508F0(void)
{
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00731188 = func_0038AE10(m, 4, 16);
        __builtin_memcpy(key, &D_006CBC20, sizeof(*key));
        func_0038B5C0(m, D_00731188, D_006CBCD0, D_006CBCC0, key);
        func_0038B954(m, D_00731188, 1);
        item = _Znwj(0x30);
        func_0038C780(item);
        D_007311EC = item;
        func_0038C7B4(item, 16, 1, 0);
        /* matching device: pack the low word of each float into a vector. */
        func_0038CB18(D_007311EC, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        func_0038CB90(D_007311EC, 1, 1.0f);
        func_00125F60(func_00497C90(0), 2, D_006CBCE0, 0, -1.0f);
        func_00125E90(func_00497C90(0), 6);
        D_007311E8 = 0;
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad = D_00699D38;
        Lane read, write;
        Position point;
        float stick;
        if (func_0038AA78(pad, 0) == 5) {
            u8 *record;
            name = D_006CBC40;
            func_00362178(&name);
            /* matching device: sequence the owner load before the confirmation store. */
            void *owner = *(void *volatile *)&D_006A5AAC;
            *(volatile _Bool *)&D_007311E8 = 1;
            /* matching device: leave s2 free through the choice lookup. */
            preserve_camera_register();
            record = func_0012FB3C(owner);
            if (func_0038CC8C(D_007311EC)) {
                record[0x70] = D_007311D4;
                record[0x80] = 1;
                func_0013296C(cinema(), func_00150F44);
            } else {
                record[0x70] = D_007311D8;
                func_0013296C(cinema(), func_0015119C);
            }
        } else if (func_0038AA78(pad, 0) == 10) {
            func_00125EC8(func_00497C90(0));
        } else if (func_0038AA78(pad, 0) == 6) {
            func_0038CB90(D_007311EC, 1, 0.2f);
            name = D_006CBC60;
            func_00362178(&name);
        } else if (func_0038AA78(pad, 0) == 3) {
            func_0038CB90(D_007311EC, 0, 0.2f);
            name = D_006CBC80;
            func_00362178(&name);
        } else if (func_0038AA78(pad, 0) == 4) {
            func_0038CB90(D_007311EC, 1, 0.2f);
            name = D_006CBCA0;
            func_00362178(&name);
        }
        point = D_007311C0;
        stick = D_00649708;
        if ((s32)(stick * 10.0f) == 0) {
            if ((s32)(D_007311D0 * 10.0f) == 0)
                D_007311D0 = 0.0f;
            if (D_007311D0 < 0.0f)
                D_007311D0 += 0.16f;
            else if (D_007311D0 > 0.0f)
                D_007311D0 -= 0.16f;
        } else {
            D_007311D0 += stick * 0.86f;
            if (D_007311D0 >= 24.0f)
                D_007311D0 = 24.0f;
            if (D_007311D0 <= -24.0f)
                D_007311D0 = -24.0f;
        }
        void *actor = shift_x(&point, D_007311D0, &read, &write);
        func_001158B8(actor, point.bits);
    }
    if (in_phase(cinema(), 2)) {
        func_0038D9CC(D_00731184, 8);
        func_0038CCB0(D_007311EC);
    }
    if (in_phase(cinema(), 3)) {
        func_0038CC98(D_007311EC);
        if (D_007311E8) {
            CinemaChoice *item = D_007311EC;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
        }
    }
}
