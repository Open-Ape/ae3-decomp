#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 makes the constant row available in vf0. */
register Vec unit asm("vf0");

struct Name { s128 a, b; };
struct Matrix { s128 x, y, z, w; };
struct Labels { const char *items[2]; };
struct Model { u8 gap[0x11D], visible; };
struct Part { u8 gap[0x114]; s32 flag; u8 tail[0xD8]; };
struct boss_Goliac2 { u8 data[0x36C0]; };
struct boss_FlyingTatol { u8 data[0x830]; };
struct Track { u8 data[0xE0]; };
struct Camera {
    u8 gap[0xD4], finished, ready, pad[2];
    const char **names;
    u8 gapDC[4];
    s32 index;
};

/* The camera, parts and marker are inferred from their calls and field offsets. */
struct boss_StartDemo {
    u8 gap[0x58];
    s32 state;
    u8 gap5C[0x84];
    Model *model;
    u8 gapE4[0x4C], field130[0x60];
    Camera *camera;
    Part *first, *second;
    u8 gap19C[4];
    void *marker;
    u8 field1A4[0xC];
    Track tracks[4];
    u8 field530[0x80], field5B0[0x80], field630[0x80], field6B0[0x80];
};

extern "C" {
extern const char D_006BC0C0[], D_006BB7A0[], D_006BC870[], D_006BB988[], D_006BB8D0[], D_006BB8E0[];
extern const char D_006BB698[], D_006BC880[];
extern const Labels D_006BC868;
extern u8 D_006304B8[], D_00630518[];
extern void *D_0064943C;
f32 func_001044B8(boss_StartDemo *, s32);
void *func_00271764();
void Octaword_fromText(Name *, const char *);
s32 func_003713F8(void *, const Name *);
void func_00254040(void *, f32, f32, f32);
void func_00107FC0(Camera *);
void func_00108990(const char *, f32);
void func_00105378(void *);
void Entity_kill(boss_StartDemo *);
void boss_Goliac2_construct(boss_Goliac2 *, s32);
void func_0026CD6C(f32);
void boss_FlyingTatol_construct(boss_FlyingTatol *);
void func_00441F40(Matrix *);
f32 fastSin(f32);
f32 fastCos(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00105388(void *, const Matrix *);
void func_00207F90(void *);
s32 func_001057F4();
void func_0010B2AC(void *, const char *);
void func_0010E974(Part *);
void *func_0010F894(Model *);
void func_00105710(Matrix *, void *, const char *);
void func_0010611C(const Matrix *, s32);
s32 strcmp(const char *, const char *);
void func_0027651C(Model *, s32);
void func_00103F8C(boss_StartDemo *, void *);
void func_0010CD9C(void *);
void func_0010C940(Track *, s32);
void func_0010E4CC(Part *, boss_StartDemo *, const Name *, void *, s32);
void func_0010EFE0(Part *, const char *);
f32 func_002773D4(Part *, s32, s32);
f32 func_0010F7A8(Part *, s32, f32);
void func_0010CD64(void *, f32);
s32 func_0010BC3C();
void func_00267F8C(void *, const Matrix *);
}

static inline void Transition(boss_StartDemo *p, s32 state)
{
    func_00254040(D_0064943C, 60.0f, 0.1f, 16000.0f);
    if (p->camera)
        func_00107FC0(p->camera);
    func_00108990(D_006BB7A0, 0.0f);
    func_00105378(p->field130);
    Entity_kill(p);
    boss_Goliac2_construct(new boss_Goliac2, state);
    func_0026CD6C(0.2f);
    boss_FlyingTatol_construct(new boss_FlyingTatol);
    Entity_kill(p);
}

static inline void Identity(Matrix &m)
{
    Words rotated = __builtin_mips5900_prot3w((Words)unit);
    /* matching device: keep the zero row in t6 through both interleaves. */
    register Pair zero asm("t6") = (Pair)(s128)0;
    /* matching device: keep the homogeneous row in t7 for the three copies. */
    register Pair w asm("t7") = __builtin_mips5900_pcpyud(zero, (Pair)rotated);
    Pair y = __builtin_mips5900_pcpyud(w, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    /* matching device: finish the rotation before converting the rows for the matrix copies. */
    asm("" : "+r"(x));
    /* matching device: convert Z before X, then store X before Z. */
    s128 rowY = (s128)y;
    s128 rowW = (s128)w;
    s128 rowZ = (s128)z;
    s128 rowX = (s128)x;
    m.y = rowY;
    m.w = rowW;
    m.x = rowX;
    m.z = rowZ;
}

extern "C" void boss_StartDemo_doUpdate(boss_StartDemo *p)
{
    Name name;
    Labels labels;
    Matrix tmp, transform, marker;

    if (func_001044B8(p, 1) == 0.0f) {
        void *manager = func_00271764();
        Octaword_fromText(&name, D_006BC0C0);
        s32 state = func_003713F8(manager, &name);
        if (state) {
            Transition(p, state);
            return;
        }
        labels = D_006BC868;
        func_00441F40(&transform);
        f32 s = fastSin(0.0f);
        f32 c = fastCos(0.0f);
        s128 x = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
        s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
        s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
        s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
        transform.x = x;
        transform.y = y;
        transform.z = z;
        transform.w = w;
        tmp = transform;
        func_00105388(p->field130, &tmp);
        func_00207F90(p->field130);
        func_0010B2AC(p->field1A4, labels.items[func_001057F4()]);
        return;
    }
    if (p->state) {
        Transition(p, p->state);
        return;
    }
    if (p->first)
        func_0010E974(p->first);
    if (p->second)
        func_0010E974(p->second);
    func_00441F40(&transform);
    if (p->marker) {
        func_00105710(&tmp, func_0010F894(p->model), D_006BC870);
        transform = tmp;
    } else {
        func_00441F40(&marker);
        Identity(marker);
        tmp = marker;
        transform = tmp;
    }
    if (func_001044B8(p, 1) <= 0.5f)
        func_0010611C(&transform, 0);
    Camera *camera = p->camera;
    if (camera->ready && !strcmp(camera->names[camera->index], D_006BB988)) {
        Model *model = p->model;
        model->visible = 1;
        func_0027651C(model, 0);
        func_00103F8C(p, p->marker);
        p->marker = 0;
        func_0010CD9C(p->field530);
        for (s32 i = 0; i < 4; ++i) {
            func_0010C940(&p->tracks[i], 0);
            func_0010CD9C(&p->tracks[i]);
        }
        /* matching device: keep the shared name in s1 across both part constructors. */
        register const char *clip asm("s1") = D_006BB698;
        Part *part = new Part;
        Octaword_fromText(&name, D_006BB8D0);
        func_0010E4CC(part, p, &name, D_006304B8, 6);
        p->first = part;
        func_0010EFE0(part, clip);
        part = new Part;
        Octaword_fromText(&name, D_006BB8E0);
        func_0010E4CC(part, p, &name, D_00630518, 4);
        p->second = part;
        part->flag = 0;
        func_0010EFE0(part, clip);
        f32 value = func_002773D4(p->second, 0, 0);
        func_0010F7A8(p->second, 0, value);
        func_0010E974(p->second);
        func_0010E974(p->second);
        func_0010CD64(p->field5B0, 2.8f);
        func_0010CD64(p->field630, 6.1f);
        func_0010CD64(p->field6B0, 9.2f);
    }
    if (p->camera->finished) {
        Transition(p, 0);
        return;
    }
    if (func_0010BC3C() && func_001044B8(p, 0) > 0.2f) {
        Transition(p, 0);
        return;
    }
    if (p->marker) {
        func_00105710(&marker, func_0010F894(p->model), D_006BC880);
        func_00267F8C(p->marker, &marker);
    }
}
