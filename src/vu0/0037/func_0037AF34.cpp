#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");
extern "C" void func_0037AE8C(void *, s128);

struct Pose {
    s128 q[6];
    Pose(const Pose &o) { *this = o; }
    Pose &operator=(const Pose &o) {
        q[0] = o.q[0];
        q[1] = o.q[1];
        q[2] = o.q[2];
        q[3] = o.q[3];
        q[4] = o.q[4];
        q[5] = o.q[5];
        return *this;
    }
};

struct B_0037AF34 {
    Pose pose;
    v4sf a, b, c;
    s128 pos;
    B_0037AF34(const Pose &);
};

B_0037AF34::B_0037AF34(const Pose &p) : pose(p)
{
    pose = p;
    b = vz;
    a = vz;
    func_0037AE8C(this, pose.q[4]);
    pos = pose.q[3];
}
