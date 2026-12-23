#include "common.h"

struct Attribute;
struct Name { u128 lo, hi; };
struct Matrix { u128 m[4]; };
struct Joint {
    Name name;
    Name parent;
    Matrix matrix;
    s32 kind;
    s32 flags;
    s32 pad88[2];
};

/* std::vector<Joint> with its allocator word in front. */
struct Joints {
    s32 alloc;
    Joint *start, *finish, *end_of_storage;
};
struct Target {
    u8 pad0[0x24];
    Joints joints;
};
struct Reader {
    u8 pad0[8];
    Target *target;
    u8 inside;
    u8 unkD;
};

extern "C" {
s32 strcmp(const char *, const char *) throw();
char *strrchr(const char *, int) throw();
const char *func_004FDD54(Attribute **, const char *);
void Octaword_fromText(Name *, const char *);
void func_00441F40(Matrix *);
void func_004FD6A4(Joints *, Joint *, const Joint &);
void func_004FDDFC(Joints *, const Joint &);
}

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct AttributeList {
    Attribute *list;
    s32 index;
    AttributeList(Attribute *l) : list(l), index(-1) {}
    const char *get(const char *name) { return func_004FDD54(&list, name); }
};

struct NewJoint : Joint {
    NewJoint(const char *n) { Octaword_fromText(&name, n); func_00441F40(&matrix); }
};

/* The parent name without its namespace prefix. */
static inline Name BaseName(AttributeList &a)
{
    const char *s = strrchr(a.get("parent"), ':');
    Name n;
    const char *base = s + 1;
    if (!s)
        base = a.get("parent");
    Octaword_fromText(&n, base);
    return n;
}

/* push_back expanded in place; func_004FDDFC is the out-of-line copy. */
static inline void push(Reader *self, const Joint &x)
{
    /* matching device: finish the joint before the target list is read. */
    __asm__ __volatile__("");
    Target *t = self->target;
    Joint *e = t->joints.end_of_storage;
    Joint *f = t->joints.finish;
    Joints *v = &t->joints;
    if (f != e) {
        new (f) Joint(x);
        /* matching device: read the end pointer again after the copy. */
        (*(Joint *volatile *)&v->finish)++;
    } else
        func_004FD6A4(v, f, x);
}

/* Start-tag handler: adds a joint for each sensor and mark tag. */
extern "C" void func_0023EF40(Reader *self, const char *tag, Attribute *list)
{
    AttributeList a(list);
    if (!strcmp(tag, "sensor")) {
        const char *prim = a.get("prim");
        s32 flags = 0;
        NewJoint j(a.get("name"));
        j.kind = 0;
        if (!strcmp(prim, "sphere"))
            j.kind = 1;
        else if (!strcmp(prim, "cylinder"))
            j.kind = 2;
        if (const char *v = a.get("damage"))
            if (!strcmp(v, "true"))
                flags |= 4;
        if (const char *v = a.get("touch"))
            if (!strcmp(v, "true"))
                flags |= 1;
        if (const char *v = a.get("drag"))
            if (!strcmp(v, "true"))
                flags |= 2;
        if (const char *v = a.get("getyou"))
            if (!strcmp(v, "true"))
                flags |= 8;
        if (const char *v = a.get("solid"))
            if (!strcmp(v, "true"))
                flags |= 0x10;
        j.parent = BaseName(a);
        j.flags = flags;
        push(self, j);
    } else if (!strcmp(tag, "mark")) {
        NewJoint j(a.get("name"));
        j.parent = BaseName(a);
        j.kind = 3;
        func_004FDDFC(&self->target->joints, j);
    } else if (!strcmp(tag, "transform")) {
        self->unkD = 0;
        self->inside = 1;
    }
}
