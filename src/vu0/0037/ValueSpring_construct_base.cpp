#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");
extern "C" void ValueSpring_setTarget(void *, s128);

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

struct ValueSpring {
    Pose pose;
    v4sf a, b, c;
    s128 pos;
    ValueSpring(const Pose &);
};

ValueSpring::ValueSpring(const Pose &p) : pose(p)
{
    pose = p;
    b = vz;
    a = vz;
    ValueSpring_setTarget(this, pose.q[4]);
    pos = pose.q[3];
}
