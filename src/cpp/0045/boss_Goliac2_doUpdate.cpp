#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack each pair of scalar components in a general register. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: keep the second packed pair in a separate register. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

struct Matrix { u128 x, y, z, w; };

struct Name { u128 a, b; };
/* matching device: reuse four matrix slots and two names across the joint and effect updates. */
struct Work {
    Matrix a, b;
    Name key, name;
    Matrix c, d;
};

/* Inferred from the frame, joint lookups, playback cursor and effect timers. */
struct boss_Goliac2;
struct Methods {
    u8 gap[0x2C];
    void (*world)(Matrix *, boss_Goliac2 *);
};
struct Object {
    u8 gap[0xA1];
    bool flag;
    u8 gapA2[0xDE];
    Matrix world;
};
struct Model {
    u8 gap[0xFC];
    void *joints;
};
struct Cursor { u8 gap[0x24]; f32 time; };
struct Playback { u8 gap[0x124]; Cursor *cursor; };
struct Sound { u8 gap[0x128]; f32 time; };
struct Track { u8 data[0x40]; };
struct Point { u8 gap[0x20]; u128 position; };
struct boss_Goliac2 {
    Methods *methods;
    u8 gap04[0x54];
    s32 state;
    u8 gap5C[0x84];
    Object *first;
    u8 gapE4[0x3C];
    f32 dt;
    Object *second;
    u8 gap128[12];
    Playback *playback;
    u8 gap138[0x28];
    Sound *sound;
    void *part[3];
    Track tracks[3];
    f32 elapsed, remaining;
    u8 gap238[4];
    f32 period;
    s32 count;
    u8 gap244[0x7EC];
    u8 left[0xE0], right[0x16E0], center[0xC40];
    u8 enabled[3], gap2E33[13];
    f32 angle[3];
};

extern "C" {
extern const char D_006BBC18[], D_006BBC28[], D_006BBC38[];
extern const char D_006BC0D0[], D_006BC0E0[], D_006BC0F0[], D_006BC100[];
extern const char D_006BC110[], D_006BC120[], D_006BC128[], D_006BC138[];
extern void *D_00649D60;
extern f32 D_0072C6E8;
Matrix *func_001092E0(Matrix *, Model *, const char *);
s32 func_0010B1FC();
void func_0010B974(const char *, s32, const char *, const char *, f32);
void func_0010CD14(void *);
void func_0010CD9C(void *);
void func_0010D080(void *, u128);
void func_0010E974(Object *);
Model *func_0010F894(Object *);
s32 func_001815AC();
s32 func_0023C194(void *, const Name &, s32);
Matrix *func_0023CDB4(void *);
void func_002464D0(Track *);
s32 func_00267F8C(void *, const Matrix *);
void func_0026B1E0(Model *, const Name &, s32, u128);
Point *func_0027240C(void *, const Name &);
void Octaword_fromText(Name *, const char *);
f32 fastSin(f32);
f32 fastCos(f32);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
u128 func_0044BD3C(f32, f32, f32, f32);
void func_0045D0F4(boss_Goliac2 *);
void func_0045D764(boss_Goliac2 *);
void func_0045CF34(boss_Goliac2 *);
void func_0045C98C(boss_Goliac2 *);
void func_0045CD38(boss_Goliac2 *);
void func_0045DA6C(boss_Goliac2 *);
void func_0045DD60(boss_Goliac2 *);
void func_0045DFD0(boss_Goliac2 *);
void func_0045E2F4(boss_Goliac2 *);
void func_0045E4B0(boss_Goliac2 *);
void func_0045E734(boss_Goliac2 *);
void func_0045E950(boss_Goliac2 *);
void func_0045ECB0(boss_Goliac2 *);
}

static inline Matrix &Joint(boss_Goliac2 *p, Name &key, const char *text)
{
    void *joints = func_0010F894(p->first)->joints;
    Octaword_fromText(&key, text);
    s32 index = func_0023C194(joints, key, 0);
    return func_0023CDB4(joints)[index];
}

static inline void StoreRotation(Matrix &out, Matrix &tmp, u128 x, u128 y, u128 z, u128 w)
{
    tmp.x = x;
    tmp.y = y;
    tmp.z = z;
    tmp.w = w;
    out = tmp;
}

static inline void RotateX(Matrix &out, Matrix &tmp, f32 angle)
{
    func_00441F40(&tmp);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = func_0044BD3C(0.0f, c, s, 0.0f);
    u128 z = func_0044BD3C(0.0f, -s, c, 0.0f);
    u128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    StoreRotation(out, tmp, x, y, z, w);
}

static inline void RotateZ(Matrix &out, Matrix &tmp, f32 angle)
{
    func_00441F40(&tmp);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = MakeVec4(c, s, 0.0f, 0.0f);
    u128 y = func_0044BD3C(-s, c, 0.0f, 0.0f);
    u128 z = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    u128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    StoreRotation(out, tmp, x, y, z, w);
}

static inline void ApplyZ(boss_Goliac2 *p, Work &work, const char *text, s32 i)
{
    work.c = Joint(p, work.key, text);
    RotateZ(work.b, work.a, p->angle[i]);
    func_00441F40(&work.d);
    func_00441F70(&work.d, &work.c, &work.b);
    Joint(p, work.key, text) = work.d;
}

static inline void UpdatePart(boss_Goliac2 *p, Matrix &frame, const char *text, s32 index)
{
    func_001092E0(&frame, func_0010F894(p->first), text);
    func_00267F8C(p->part[index], &frame);
}

static inline void Scroll(boss_Goliac2 *p, Name &name, const char *text)
{
    u128 delta = MakeVec4(0.0f, D_0072C6E8, 0.0f, 0.0f);
    Model *model = func_0010F894(p->first);
    Octaword_fromText(&name, text);
    func_0026B1E0(model, name, 0, delta);
}

extern "C" void boss_Goliac2_doUpdate(boss_Goliac2 *p)
{
    Work work;
    if (p->second)
        func_0010E974(p->second);
    func_0045D0F4(p);
    switch (p->state) {
    case 0: break;
    case 1: func_0045D764(p); break;
    case 2: func_0045DA6C(p); break;
    case 3: func_0045DD60(p); break;
    case 4: func_0045DFD0(p); break;
    case 5: func_0045E2F4(p); break;
    case 6: func_0045E4B0(p); break;
    case 7: func_0045E734(p); break;
    case 8: func_0045E950(p); break;
    case 9: func_0045ECB0(p); break;
    }

    Object *first = p->first;
    first->flag = false;
    p->second->flag = false;
    p->methods->world(&work.a, p);
    first->world = work.a;
    Object *second = p->second;
    p->methods->world(&work.a, p);
    second->world = work.a;
    p->sound->time = p->playback->cursor->time;

    for (s32 i = 0; i < 3; ++i) {
        if (p->enabled[i]) {
            f32 value = p->angle[i] + p->dt * 6.0f;
            f32 cap = 0.5f;
            /* matching device: overwrite the bound with the minimum in the same FPU register. */
            asm("min.s %0,%1,%0" : "+f"(cap) : "f"(value));
            p->angle[i] = cap;
        }
        func_002464D0(&p->tracks[i]);
    }

    work.b = Joint(p, work.name, D_006BBC18);
    RotateX(work.c, work.d, p->angle[0]);
    func_00441F40(&work.a);
    func_00441F70(&work.a, &work.b, &work.c);
    Joint(p, work.key, D_006BBC18) = work.a;
    ApplyZ(p, work, D_006BBC28, 1);
    ApplyZ(p, work, D_006BBC38, 2);

    UpdatePart(p, work.d, D_006BBC18, 0);
    UpdatePart(p, work.d, D_006BBC28, 1);
    UpdatePart(p, work.d, D_006BBC38, 2);
    func_0045CF34(p);
    func_0045C98C(p);
    func_0045CD38(p);

    D_0072C6E8 -= p->dt * 0.5f;
    Scroll(p, work.name, D_006BC0D0);
    Scroll(p, work.name, D_006BC0E0);
    Scroll(p, work.name, D_006BC0F0);
    Scroll(p, work.name, D_006BC100);
    if (D_0072C6E8 >= 1.0f)
        D_0072C6E8 -= 1.0f;
    if (D_0072C6E8 <= -1.0f)
        D_0072C6E8 += 1.0f;

    if (func_0010B1FC()) {
        p->elapsed += p->dt;
        if (p->period < p->elapsed && func_001815AC() < p->count) {
            void *owner = D_00649D60;
            Octaword_fromText(&work.name, D_006BC110);
            Point *point = func_0027240C(owner, work.name);
            func_0010D080(p->left, point->position);
            func_0010D080(p->right, point->position);
            func_0010CD14(p->left);
            func_0010CD14(p->right);
            func_0010CD14(p->center);
            func_0010B974(D_006BC120, p->count, D_006BC128, D_006BC138, 10.0f);
            p->elapsed = 0.0f;
            p->remaining = 2.0f;
        }
    }
    if (p->remaining <= 0.0f) {
        p->remaining = 0.0f;
        func_0010CD9C(p->left);
        func_0010CD9C(p->right);
        func_0010CD9C(p->center);
    }
    p->remaining -= p->dt;
}
