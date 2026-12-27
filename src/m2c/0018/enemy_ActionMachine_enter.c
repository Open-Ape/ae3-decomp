typedef struct Obj Obj;
typedef struct Vt {
    void (*f00)(void *, void *, void *);
    void (*f04)(void *, void *, int, int, int);
    int (*f08)(void *);
    int (*f0C)(void *);
    Obj *(*f10)(void *, void *, void *);
} Vt;
typedef struct Mgr {
    Vt *vt;
} Mgr;
struct Obj {
    Vt *vt;
};
typedef struct Self {
    void *f0;
    Obj *f4;
    Obj *f8;
} Self;

typedef struct Vt2 {
    int (*f00)(void *, void *, int, int);
    void (*f04)(void *, void *, int, int, int);
} Vt2;




/* Resolves choices, asks the tracer for permission and enters an approved action state, reporting whether a transition
 * occurred. */
int enemy_ActionMachine_enter(Self *self, Obj *node)
{
    int a, b;
    while (node != 0) {
        if (node->vt->f0C(node)) {
            node = node->vt->f10(node, self, self->f0);
            continue;
        }
        a = self->f4->vt->f08(self->f4);
        b = ((Vt2 *)self->f8->vt)->f00(self->f8, self, a, node->vt->f08(node));
        if (b != 0) {
            void *p = self->f0;
            self->f4 = node;
            node->vt->f00(node, self, p);
        } else {
            node = 0;
        }
        ((Vt2 *)self->f8->vt)->f04(self->f8, self, a, self->f4->vt->f08(self->f4), b);
        break;
    }
    return node != 0;
}
