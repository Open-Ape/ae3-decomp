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

extern u8 Camera_vtable[];
void *malloc(u32);
void *malloc_alloc_oom_malloc(u32);
void *_Znwj(u32);

/* Gives a new camera its name, initial position and orientation, a 60-degree field of view and an empty request list. */
void Camera_construct_base(Object *o, const Name *key)
{
    /* matching device: reserve the 16-byte stack slot below the saved registers. */
    u8 scratch[16];
    f32 zero = 0.0f;
    o->key = *key;
    o->vt = Camera_vtable;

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
    Node *node = malloc(sizeof(*node));
    if (!node)
        node = malloc_alloc_oom_malloc(sizeof(*node));
    o->head = head;
    /* matching device: publish the list before initializing its sentinel. */
    __asm__("" ::: "memory");
    *head = node;
    node->next = node;
    node->prev = node;
    /* matching device: keep the object live until both links have been stored. */
    __asm__("" : : "r"(o) : "memory");
}
