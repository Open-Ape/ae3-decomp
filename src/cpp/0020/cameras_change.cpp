#include "common.h"
#include "m2c_ee_packed.h"

/* Inferred from the key lookup and the two virtual calls. */
struct Name { s128 lo, hi; };
struct Item;
struct Methods {
    void *pad[2];
    void (*enter)(Item *, Item *);
    void (*leave)(Item *);
};
struct Item { Methods *methods; Name key; };
extern "C" {
Item *cameras_find(const Name &);
extern Item *D_00647A84;
extern Name D_00647A90;
extern f32 D_00647AB0, D_00647AB4, D_00647AE0, D_00647B20;
extern s128 D_00647AC0, D_00647AD0, D_00647AF0, D_00647B00;
}

static inline s128 point(s128 v)
{
    /* matching device: insert 1.0f into W while retaining XYZ. */
    s128 pair = m2c_ee_ppacw_bits(1.0f, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(pair), v);
}

/* Changes to another camera and blends the view for the given seconds, 0 for a cut; returns 0 if the camera is not in
 * the list. */
extern "C" Item *cameras_change(Item *next, f32 time)
{
    if (!next || !cameras_find(next->key))
        return 0;
    if (D_00647A84 == next)
        return next;

    D_00647AE0 = D_00647B20;
    D_00647AC0 = point(D_00647AF0);
    D_00647AD0 = point(D_00647B00);
    if (D_00647A84) {
        D_00647A84->methods->leave(D_00647A84);
        D_00647A90 = D_00647A84->key;
    }
    next->methods->enter(next, D_00647A84);
    D_00647A84 = next;

    /* matching device: share f0 between the zero case and the division. */
    register f32 rate asm("$f0") = 0.0f;
    if (time == 0.0f) {
        D_00647AB0 = 0.0f;
    } else {
        D_00647AB0 = time;
        rate = 2.0f / (time * time);
    }
    D_00647AB4 = rate;
    return next;
}
