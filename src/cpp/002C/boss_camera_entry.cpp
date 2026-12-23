#include "m2c_ee_packed.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Vec {
    s128 q;
    Vec(f32 x, f32 y, f32 z, f32 w)
    {
        s128 xy = m2c_ee_ppacw_bits(y, x);
        s128 zw = m2c_ee_ppacw_bits(w, z);
        q = m2c_ee_ppacw(zw, xy);
    }
};

/* Only the value at 0x20 is known. Its role is a guess from the constant. */
struct Camera {
    u8 pad[0x20];
    f32 blend;
};

extern "C" {
extern const Name D_006F99A0, D_006F99C0, D_006F99E0; /* "BossCamera" */
extern const Name D_006F9A10, D_006F9A30, D_006F9A50; /* "BossCamera" */
extern const char D_006F9990[];                       /* "mgm_c02" */
s32 func_002BD2A0(Name, const Vec &, const Vec &, const Vec &, s32);
void func_002EA63C(s32);
void func_002EA688();
void func_002BD438(s32);
void func_002C0038(Camera *, s32);
void func_002BFFD0(Camera *, s32);
void func_002BFE44(Camera *, Name);
void func_002BD378(Name, s32);
Name Octaword_fromText(const char *);
void func_002EB344(Name);
}

extern "C" void func_002C04D8(s32 id, Camera *camera)
{
    func_002EA63C(id);
    func_002BD438(id);
    func_002BD2A0(D_006F99A0, Vec(0.0f, 0.0f, 0.0f, 0.0f), Vec(0.0f, 10.0f, 10.0f, 0.0f),
                  Vec(0.0f, -1.0f, 0.0f, 0.0f), 0x7F);
    camera->blend = 0.2f;
    func_002C0038(camera, 0);
    func_002BFE44(camera, D_006F99C0);
    func_002BD378(D_006F99E0, 0);
    func_002EB344(Octaword_fromText(D_006F9990));
}

extern "C" void func_002C05F0(s32 id, Camera *camera)
{
    func_002BD2A0(D_006F9A10, Vec(0.0f, 0.0f, 0.0f, 0.0f), Vec(0.0f, 10.0f, 10.0f, 0.0f),
                  Vec(0.0f, -1.0f, 0.0f, 0.0f), 0x7F);
    camera->blend = 0.2f;
    func_002BFFD0(camera, 0);
    func_002BFE44(camera, D_006F9A30);
    func_002BD378(D_006F9A50, 2);
    func_002EA688();
}
