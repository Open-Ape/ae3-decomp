// Constructor of an animation player bound to a model resource: sets up its two matrices and its
// Animator::NodeSet, reserves one node per bone (name and index) and fills the remap table with -1.
// Retail keeps both constructor copies: the base-object one (C2) at 0x0023B70C and the complete-object one (C1)
// at 0x0023B8C4.
// Needed for the match: pointer locals for the node set and for the model body (retail keeps both addresses in
// saved registers); the entry pointer advanced with += before its field is read; the remap table filled by
// index through a pointer local; ready = active = 1 and b = a = 0 as chained assignments.
#include "common.h"
struct Name {
    u128 a, b;
};
struct Entry {
    s16 *index;
    s32 pad[3];
};
struct Info {
    u8 pad[56];
    Entry *entries;
};
struct Body {
    u8 pad[8];
    Info *info;
    s16 *Index(s32 i)
    {
        Entry *e = info->entries;
        e += i;
        return e->index;
    }
};
struct Model {
    u8 pad[0x10];
    Body body;
};
struct Handle {
    s32 x;
    Model *model;
};
struct Item {
    Name name;
    s32 index;
};
extern "C" {
void func_00441F40(void *) throw();
void func_0023B58C(void *);
Handle *func_002689E8(void *, s32);
s32 func_00253680(Handle *);
Name Octaword_fromText(const char *) throw();
const char *func_003A74F0(Model *, s32);
void func_0023BEA8(void *, s32);
}
struct Matrix {
    u128 row[4];
    void Identity() throw() { func_00441F40(this); }
};
namespace Animator {
struct NodeSet {
    void *owner;
    s32 count, cap;
    bool flag;
    Item *items;
    s32 x, y;
    void SetCount(s32 n) { count = n; }
    void reserve(s32);
};
}
struct B_0023B70C {
    s32 kind, active, ready;
    u8 pad[0x44];
    s32 a, b;
    u8 pad58[0x28];
    Matrix matrix;
    Animator::NodeSet nodes;
    Matrix local;
    u8 pad120[12];
    s16 *indices;
    u8 pad130[8];
    void *src;
    Handle *handle;
    s32 state;
    B_0023B70C(void *data);
};

B_0023B70C::B_0023B70C(void *data)
{
    matrix.Identity();
    Animator::NodeSet *set = &nodes;
    nodes.owner = this;
    nodes.count = 0;
    nodes.cap = 0;
    nodes.flag = false;
    nodes.items = 0;
    nodes.x = 0;
    nodes.y = 0;
    local.Identity();
    src = data;
    state = 0;
    func_0023B58C(this);
    handle = func_002689E8(data, 0);
    s32 n = func_00253680(handle);
    set->reserve(n);
    nodes.count = n;
    Model *m = handle->model;
    Body *body = &m->body;
    for (s32 i = 0; i < n; ++i) {
        s16 *index = body->Index(i);
        nodes.items[i].name = Octaword_fromText(func_003A74F0(m, i));
        nodes.items[i].index = *index;
    }
    func_0023BEA8(this, n + 1);
    s16 *ind = indices;
    ind[0] = n;
    for (s32 i = 0; i < n; i++)
        ind[i + 1] = -1;
    kind = 2;
    ready = active = 1;
    b = a = 0;
}
