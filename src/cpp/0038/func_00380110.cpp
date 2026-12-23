#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Name {
    u128 a, b;
    bool operator==(const Name &o) const { return Eq128((v4si)a, (v4si)o.a) && Eq128((v4si)b, (v4si)o.b); }
};

struct Value { f32 v; };
struct Group { void *first; };
struct Node { void *vtbl; s32 pad[15]; };
struct Root { Group *group; s32 pad[35]; Name name; s32 id; };

struct Obj {
    Root *root;
    bool flag;
    Name name;
};

extern "C" {
extern char D_0071A0B0[], D_0071A0C0[], D_0071A0D8[], D_0071A0E8[], D_0071A0F8[], D_0071A108[], D_0071A118[];
extern char D_0071A130[], D_0071A140[], D_0071A158[], D_0071A178[], D_0071A188[], D_0071A1A0[], D_0071A1A8[];
extern char D_0071A1B8[], D_0071A1D0[], D_0071A1D8[], D_0071A1E8[], D_0071A1F8[], D_0071A210[], D_0071A220[];
extern void *RoundTripPathBehavior_vtable[], *LoopTrip_vtable[], *D_006B5AF8[], *DragPathBehavior_vtable[], *IdleState_006B5AC0_vtable[], *RollerHandlePathBehavior_vtable[];
extern void *TriggerPathBehavior_vtable[], *VStop_006B5A18_vtable[], *BreathPathBehavior_vtable[], *CosPathBehavior_vtable[], *BoatPathBehavior_vtable[], *D_006B5970[];
void *_Znwj(unsigned) throw();
Name Octaword_fromText(const char *s) throw();
void IdlePathBehavior_create(Root *, Obj *) throw();
void EntityState_construct_base(void *, const Name &) throw();
void Timer_set(void *, f32) throw();
void EntityStateMachine_change(Group *, void *) throw();
void func_00378AEC(s32 **, s32) throw();
void *func_0025F0CC(void) throw();
s32 func_0025F14C(void *, Name *) throw();
void func_0037FAF0(Obj *, f32) throw();
}

struct NodeA : Node { s32 f40; Value v44; Value v48; f32 f4C; Value v50; };
struct NodeB : Node { Value v40; s32 f44; };
struct NodeC : Node { Value v40; Value v44; Value v48; Group *group; };
struct NodeD : Node { Value v40; Group *group; };
struct NodeE : Node { Value v40; Value v44; f32 f48; };
struct NodeF : Node { f32 f40; s32 f44; };

extern "C" void func_00380110(Obj *self, Name type, Name second, Name third, f32 f)
{
    bool ok = true;

    self->flag = 0;
    self->name = third;
    Root *root = (Root *)_Znwj(0x130);
    IdlePathBehavior_create(root, self);
    self->root = root;
    if (type == Octaword_fromText(D_0071A0B0)) {
        NodeA *n = (NodeA *)_Znwj(0x60);
        EntityState_construct_base(n, Octaword_fromText(D_0071A0C0));
        n->vtbl = RoundTripPathBehavior_vtable;
        Timer_set(&n->v44, 0.0f);
        Timer_set(&n->v48, 0.0f);
        n->f4C = 0.0f;
        Timer_set(&n->v50, f);
        n->f40 = 0;
        EntityStateMachine_change(self->root->group, n);
    } else if (type == Octaword_fromText(D_0071A0D8)) {
        NodeB *n = (NodeB *)_Znwj(0x50);
        EntityState_construct_base(n, Octaword_fromText(D_0071A0D8));
        n->vtbl = LoopTrip_vtable;
        Timer_set(&n->v40, f);
        n->f44 = 0;
        EntityStateMachine_change(self->root->group, n);
    } else if (type == Octaword_fromText(D_0071A0E8)) {
        NodeB *n = (NodeB *)_Znwj(0x50);
        EntityState_construct_base(n, Octaword_fromText(D_0071A0E8));
        n->vtbl = D_006B5AF8;
        Timer_set(&n->v40, f);
        n->f44 = 0;
        EntityStateMachine_change(self->root->group, n);
    } else if (type == Octaword_fromText(D_0071A0F8)) {
        ok = false;
    } else if (type == Octaword_fromText(D_0071A108)) {
        EntityStateMachine_change(self->root->group, ({
            NodeC *n = (NodeC *)_Znwj(0x50);
            EntityState_construct_base(n, Octaword_fromText(D_0071A118));
            n->vtbl = DragPathBehavior_vtable;
            Timer_set(&n->v40, 0.0f);
            Timer_set(&n->v44, 0.0f);
            Timer_set(&n->v48, f);
            Group *g = (Group *)_Znwj(sizeof(Group));
            func_00378AEC((s32 **)g, (s32)n);
            n->group = g;
            NodeB *c = (NodeB *)_Znwj(0x50);
            EntityState_construct_base(c, Octaword_fromText(D_0071A130));
            c->vtbl = IdleState_006B5AC0_vtable;
            Timer_set(&c->v40, 0.0f);
            EntityStateMachine_change(n->group, c);
            n;
        }));
    } else if (type == Octaword_fromText(D_0071A140)) {
        NodeB *n = (NodeB *)_Znwj(0x50);
        EntityState_construct_base(n, Octaword_fromText(D_0071A158));
        n->vtbl = RollerHandlePathBehavior_vtable;
        Timer_set(&n->v40, f);
        EntityStateMachine_change(self->root->group, n);
    } else if (type == Octaword_fromText(D_0071A178)) {
        EntityStateMachine_change(self->root->group, ({
            NodeD *n = (NodeD *)_Znwj(0x50);
            EntityState_construct_base(n, Octaword_fromText(D_0071A188));
            n->vtbl = TriggerPathBehavior_vtable;
            Timer_set(&n->v40, f);
            Group *g = (Group *)_Znwj(sizeof(Group));
            func_00378AEC((s32 **)g, (s32)n);
            n->group = g;
            Node *c = (Node *)_Znwj(0x40);
            EntityState_construct_base(c, Octaword_fromText(D_0071A1A0));
            c->vtbl = VStop_006B5A18_vtable;
            EntityStateMachine_change(n->group, c);
            n;
        }));
    } else if (type == Octaword_fromText(D_0071A1A8)) {
        Node *n = (Node *)_Znwj(0x40);
        EntityState_construct_base(n, Octaword_fromText(D_0071A1B8));
        n->vtbl = BreathPathBehavior_vtable;
        EntityStateMachine_change(self->root->group, n);
    } else if (type == Octaword_fromText(D_0071A1D0)) {
        NodeE *n = (NodeE *)_Znwj(0x50);
        EntityState_construct_base(n, Octaword_fromText(D_0071A1D8));
        n->vtbl = CosPathBehavior_vtable;
        Timer_set(&n->v40, 0.0f);
        Timer_set(&n->v44, f);
        n->f48 = 0.0f;
        EntityStateMachine_change(self->root->group, n);
    } else if (type == Octaword_fromText(D_0071A1E8)) {
        NodeF *n = (NodeF *)_Znwj(0x50);
        EntityState_construct_base(n, Octaword_fromText(D_0071A1F8));
        n->vtbl = BoatPathBehavior_vtable;
        n->f40 = f;
        n->f44 = 0;
        EntityStateMachine_change(self->root->group, n);
    } else if (type == Octaword_fromText(D_0071A210)) {
        Node *n = (Node *)_Znwj(0x40);
        EntityState_construct_base(n, Octaword_fromText(D_0071A220));
        n->vtbl = D_006B5970;
        EntityStateMachine_change(self->root->group, n);
    } else {
        Name none;
        none.a = 0;
        none.b = 0;
    }
    if (ok) {
        Root *r = self->root;
        r->name = second;
        r->id = func_0025F14C(func_0025F0CC(), &self->root->name);
        Value v;
        Timer_set(&v, 0.0f);
        func_0037FAF0(self, v.v);
    }
}
