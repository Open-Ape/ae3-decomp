#include "m2c_ee_packed.h"

/* Shared offsets across camera variants. Allocation sizes depend on the vtable. */
typedef struct {
    void *vtable;
    u8 pad[0x2C];
    s128 camera, reference;
    u8 pad50[0x44];
    float field94, field98;
    s128 vecA0, vecB0, vecC0;
} Camera;
extern void *func_0041B800(int);
extern char D_006BA518[], D_006BA528[], D_006BA538[], D_006BA548[];
extern char D_006A3C20[], D_006A3BF8[], D_006A3BD0[];
extern void func_00452AB8(Camera *);
extern void func_00452C14(Camera *, char *, int);
extern s128 func_0044BD3C(f32, f32, f32, f32);
extern char D_006BA4A8[], D_006BA4B0[], D_006A3CF0[];
extern void Octaword_fromText(void *, char *);
extern void func_0020B498(Camera *, void *);
extern s128 func_0010FC30(char *, char *);
extern void func_0020B8F0(Camera *);

extern char D_006BA5B8[], D_006BA5C0[];
static inline void fixed_camera(s128 *name, char *key) {
    Camera *cam = func_0041B800(0xA0);
    Octaword_fromText(name, key);
    func_0020B498(cam, name);
    cam->vtable = D_006A3CF0;
    s128 eye = func_0010FC30(key, D_006BA4A8);
    s128 target = func_0010FC30(key, D_006BA4B0);
    cam->camera = eye;
    cam->reference = target;
    func_0020B8F0(cam);
}

static inline void register_camera(void) {
    Camera *cam = func_0041B800(0xF0);
    func_00452AB8(cam);
    func_0020B8F0(cam);
}

void func_00110494(void) {
    s128 name[2];
    Camera *cam = func_0041B800(0xD0);
    Octaword_fromText(name, D_006BA518);
    func_0020B498(cam, name);
    cam->vtable = D_006A3C20;
    cam->vecA0 = func_0044BD3C(0, 0, 0, 0);
    cam->vecC0 = func_0044BD3C(0, 0, -1.0f, 0);
    func_0020B8F0(cam);

    register_camera();

    fixed_camera(name, D_006BA528);

    Camera *battle3 = func_0041B800(0xA0);
    Octaword_fromText(name, D_006BA538);
    func_0020B498(battle3, name);
    battle3->vtable = D_006A3BF8;
    battle3->field98 = battle3->field94 = 0;
    func_0020B8F0(battle3);

    Camera *battle2 = func_0041B800(0x110);
    func_00452C14(battle2, D_006BA548, 1);
    func_0020B8F0(battle2);

    Camera *red = func_0041B800(0xC0);
    Octaword_fromText(name, D_006BA518);
    func_0020B498(red, name);
    red->vtable = D_006A3BD0;
    red->vecB0 = red->vecA0 = func_0044BD3C(0, 0, 1.0f, 0);
    func_0020B8F0(red);
}

void func_00110884(void) {
    s128 name[2];
    register_camera();
    fixed_camera(name, D_006BA5B8);
    fixed_camera(name, D_006BA5C0);
}

extern char D_006BA490[], D_006BA498[], D_006A3BA8[];
extern void func_0010FCA0(void);

void func_0010FEDC(void) {
    s128 name[2];
    Camera *duel;
    func_0010FCA0();
    duel = func_0041B800(0xA0);
    Octaword_fromText(name, D_006BA490);
    func_0020B498(duel, name);
    duel->vtable = D_006A3BA8;
    duel->camera = m2c_ee_vec4_bits(0, 20, 0, 0);
    duel->reference = func_0044BD3C(0, 0, 850, 0);
    duel->field94 = 0;
    func_0020B8F0(duel);
    register_camera();
    fixed_camera(name, D_006BA498);
}

typedef struct {
    Camera base;
    u8 padD0[0x80];
    s128 path[11];
    float field200;
} JanetCamera;

extern char D_006BA4C0[], D_006BA4C8[], D_006BA4D0[], D_006BA488[];
extern char D_006A3CA0[], D_006A3C78[];
extern Camera *D_006302D4;
extern void func_00441F40(void *);
extern void func_0036F5F4(void *, s128, s128, s128, int);
extern void func_00452A18(void *, s128, s128, s128, int);
extern void func_0010FE38(void);

static inline void battle_camera(void) {
    Camera *cam = func_0041B800(0x110);
    func_00452C14(cam, D_006BA488, 2);
    func_0020B8F0(cam);
}

void func_00110018(void) {
    s128 name[2];
    JanetCamera *cam = func_0041B800(0x210);
    Octaword_fromText(name, D_006BA4C0);
    func_0020B498(&cam->base, name);
    cam->base.vtable = D_006A3CA0;
    s128 a = func_0044BD3C(230, 100, 0, 0);
    s128 b = func_0044BD3C(120, 100, 0, 0);
    s128 c = func_0044BD3C(60, 100, 0, 0);
    func_00441F40(&cam->base.vecA0);
    func_00441F40(&cam->padD0[16]);
    func_0036F5F4(&cam->base.vecA0, a, b, c, 1);
    s128 d = func_0044BD3C(180, 80, 0, 0);
    s128 e = func_0044BD3C(70, 80, 0, 0);
    s128 f = func_0044BD3C(-30, 80, 0, 0);
    func_00452A18(cam->path, d, e, f, 1);
    cam->base.camera = func_0044BD3C(240, 90, 0, 0);
    cam->base.reference = func_0044BD3C(0, 0, 0, 0);
    cam->field200 = 0;
    func_0020B8F0(&cam->base);

    Camera *janet3 = func_0041B800(0xA0);
    Octaword_fromText(name, D_006BA4C8);
    func_0020B498(janet3, name);
    janet3->vtable = D_006A3C78;
    D_006302D4 = janet3;
    func_0020B8F0(janet3);
    fixed_camera(name, D_006BA4D0);
    register_camera();
    battle_camera();
    battle_camera();
    func_0010FCA0();
    func_0010FE38();
}

typedef struct {
    Camera base;
    int track;
    float height, depth, scale;
} LaneCamera;

extern char D_006BA560[], D_006BA570[], D_006BA588[], D_006BA598[], D_006A3B80[];
extern void func_001072A4(void *, char *);
extern int func_00107898(void *, char *);

void func_0011069C(void) {
    s128 name[2];
    Camera *cam = func_0041B800(0xF0);
    func_00452AB8(cam);

    LaneCamera *first = func_0041B800(0xE0);
    Octaword_fromText(name, D_006BA588);
    func_0020B498(&first->base, name);
    first->base.vtable = D_006A3B80;
    func_001072A4(&first->base.vecA0, D_006BA570);
    first->height = 200;
    first->depth = -200;
    first->scale = 1;
    first->track = func_00107898(&first->base.vecA0, D_006BA560);
    func_0020B8F0(&first->base);

    LaneCamera *second = func_0041B800(0xE0);
    Octaword_fromText(name, D_006BA598);
    func_0020B498(&second->base, name);
    second->base.vtable = D_006A3B80;
    func_001072A4(&second->base.vecA0, D_006BA570);
    second->height = 200;
    second->depth = -400;
    second->scale = 1.5f;
    second->track = func_00107898(&second->base.vecA0, D_006BA560);
    func_0020B8F0(&second->base);

    fixed_camera(name, D_006BA528);
    func_0020B8F0(cam);
}
