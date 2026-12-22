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

/* Layouts inferred from the insertion below and from func_00542B10. Field names are guesses. */
struct Node {
    u8 pad0[0xB8];
    Node *next;
    s32 priority;
};

struct List {
    u8 pad[0x144];
    Node *head;
    s32 defaultCamera;
};

extern "C" {
extern const Name D_006F9050, D_006F9070; /* "LuaCamera" */
void *_Znwj(__SIZE_TYPE__);
s32 func_002BD2A0(Name, const Vec &, const Vec &, const Vec &, u16);
s32 func_002BD32C(Name);
void func_00542B10(Node *, const Name &, s32, s32, s128, s128);
}

/* Creates a node and inserts it in ascending priority order. */
extern "C" Node *func_005425D8(List *self, const Name &name, s32 kind, s32 priority, const Vec &a, const Vec &b)
{
    Node *previous = self->head;
    Node *node = (Node *)_Znwj(sizeof(Node));
    func_00542B10(node, name, kind, priority, a.q, b.q);
    if (node == 0)
        return 0;
    if (self->defaultCamera == 0) {
        func_002BD2A0(D_006F9050, Vec(0.0f, 0.0f, 0.0f, 1.0f), Vec(0.0f, 0.0f, 1.0f, 1.0f),
                      Vec(0.0f, -1.0f, 0.0f, 0.0f), 0x41);
        self->defaultCamera = func_002BD32C(D_006F9070);
    }
    if (self->head == 0 || priority < self->head->priority) {
        node->next = self->head;
        self->head = node;
        return node;
    }
    while (previous->next != 0) {
        Node *next = previous->next;
        if (priority < next->priority)
            break;
        previous = next;
    }
    node->next = previous->next;
    previous->next = node;
    return node;
}
