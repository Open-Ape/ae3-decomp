#include "common.h"

/* Layouts inferred from the matrix rows, the hit list and the virtual call. */
struct Target;
struct Attacker { u8 pad[0x7C0]; u8 model[0x1C0]; s64 serial; };
struct Entry { Target *target; s32 flags; };
struct Hits { Entry *entries; s32 count; u8 pad[8]; };
struct Matrix { s128 row[4]; };
struct Event { s128 axis, point; f32 value; s128 zero; s64 serial; };
struct Methods { u8 pad[0x18]; s32 (*receive)(Target *, Attacker *, s32, Event *); };
struct Target { Methods *vt; };
struct Name { s128 a, b; };

extern "C" {
extern Name D_0071F130;
void func_0028552C(Hits *, s128, f32, Attacker *, u8);
void func_00441F40(Matrix *);
void func_003A02D8(void *, Matrix *);
Target *func_00221644();
void func_0039F770(Attacker *);
void func_0039F7A4(Attacker *);
void func_0028FA34(s32, const Name &, f32, f32);
void func_0039CD40(Attacker *, s32);
void func_0044BE94(Hits *);

s32 func_0039C738(Attacker *a, const Matrix *pos, f32 radius, f32 strength)
{
    Hits hits;
    func_0028552C(&hits, pos->row[3], radius, a, 4);
    Matrix m;
    func_00441F40(&m);
    func_003A02D8(a->model, &m);
    s128 axis = m.row[2];
    s128 point = pos->row[3];

    for (s32 i = 0; i < hits.count; ++i) {
        Target *target = hits.entries[i].target;
        if (target == func_00221644())
            continue;

        Event e;
        e.axis = axis;
        e.point = point;
        e.value = strength;
        e.zero = 0;
        e.serial = a->serial;

        s32 r = target->vt->receive(target, a, 0, &e);
        /* matching device: preserve both response tests as XORs before branching. */
        if ((r ^ 1) != 0) {
            if ((r ^ 2) != 0)
                continue;
            /* matching device: reload the receiver for the second response. */
            asm("" : "+r"(a));
            func_0039F770(a);
        } else {
            func_0039F7A4(a);
        }

        Name key = D_0071F130;
        func_0028FA34(0, key, 1.0f, 1.0f);
        func_0039CD40(a, 12);
    }

    s32 count = hits.count;
    func_0044BE94(&hits);
    return count > 0;
}
}
