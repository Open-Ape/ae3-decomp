#include "common.h"

/* The message handed to the callbacks: five quadwords. */
struct Message {
    u128 data[5];
};

struct Request {
    Message message; /* 0x00 */
    u128 a;          /* 0x50 */
    u128 b;          /* 0x60 */
    f32 radius;      /* 0x70 */
    void *target;    /* 0x74 */
    s32 kind;        /* 0x78 */
};

struct List;

extern "C" {
void func_00285494(List *, u128, void *, u8) throw();
void func_0028552C(List *, u128, f32, void *, u8) throw();
void func_002855C4(List *, u128, u128, void *, u8) throw();
void func_0028565C(List *, u128, u128, f32, void *, u8) throw();
void func_0044BE94(List *) throw();
}

/* A list of the objects a shape touches. Each constructor collects them for one kind of shape. */
struct List {
    void *entries;
    s32 count;
    u8 enabled;
    ~List() { func_0044BE94(this); }
};

struct PointList : List {
    PointList(u128 a, void *target) { func_00285494(this, a, target, 4); }
};
struct SphereList : List {
    SphereList(u128 a, void *const &target, const f32 &radius) { func_0028552C(this, a, radius, target, 4); }
};
struct LineList : List {
    LineList(u128 a, u128 b, void *target) { func_002855C4(this, a, b, target, 4); }
};
struct CapsuleList : List {
    CapsuleList(u128 a, u128 b, void *const &target, const f32 &radius) { func_0028565C(this, a, b, radius, target, 4); }
};

extern "C" {
s32 func_0010BF1C(PointList, void *, Message) throw();
s32 func_0010C028(LineList, void *, Message) throw();
s32 func_0010C134(SphereList, void *, Message) throw();
s32 func_0010C240(CapsuleList, void *, Message) throw();
s32 func_00108F0C(Request *);
}

/* Sends the request's message to every object its shape touches. Returns whether one of them took it. */
s32 func_00108F0C(Request *r)
{
    bool hit = false;
    switch (r->kind) {
    case 0:
        hit = func_0010BF1C(PointList(r->a, r->target), r->target, r->message);
        break;
    case 3:
        hit = func_0010C028(LineList(r->a, r->b, r->target), r->target, r->message);
        break;
    case 2:
        hit = func_0010C134(SphereList(r->a, r->target, r->radius), r->target, r->message);
        break;
    case 1:
        hit = func_0010C240(CapsuleList(r->a, r->b, r->target, r->radius), r->target, r->message);
        break;
    }
    return hit;
}
