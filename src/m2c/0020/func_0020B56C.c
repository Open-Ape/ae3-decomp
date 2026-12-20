#include "common.h"
#include "m2c_ee_packed.h"

/* Layout inferred from the two names, packed vectors and list allocation. */
typedef struct { s128 lo, hi; } Name;
typedef struct Node { struct Node *next, *prev; void *value; } Node;
typedef struct {
    void *vt;
    Name key;
    s128 pos, zero, direction;
    Name other;
    f32 field80;
    f32 rate;
    f32 count;
    u32 extra;
    Node **head;
} Object;

extern u8 D_006ADDE8[];
void func_004DDD20(Node **, const void *);
void *_Znwj(u32);

void func_0020B56C(Object *o, const Name *key)
{
    /* The list constructor receives an empty allocator by address in a1. */
    u8 allocator;
    f32 zero = 0.0f;
    o->key = *key;
    o->vt = D_006ADDE8;

    s128 xy = m2c_ee_ppacw_bits(1.0f, zero);
    s128 zw = m2c_ee_ppacw_bits(zero, 1.0f);
    o->pos = m2c_ee_ppacw(zw, xy);
    o->zero = m2c_ee_vec4_bits(zero, zero, zero, zero);
    o->direction = m2c_ee_vec4_bits(zero, -1.0f, zero, zero);
    o->other.lo = 0;
    o->other.hi = 0;
    o->field80 = zero;
    o->rate = 60.0f;
    o->count = zero;
    o->extra = 0;

    Node **head = _Znwj(sizeof(*head));
    func_004DDD20(head, &allocator);
    o->head = head;
}
