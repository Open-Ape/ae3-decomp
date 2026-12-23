/* Start-tag handler of the wave script reader: a Wave tag opens an entry with its name and time, the two list tags
   select which key list follows and each Key tag adds a time and value pair to the selected list. */
#include "common.h"

typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct Attribute;
struct Name;

/* std::pair<f32, f32> and two std::vector types over it (GCC 3.2 libstdc++ shape). */
struct Key {
    f32 time, value;
    Key(f32 t, f32 v) : time(t), value(v) {}
};
struct KeyAllocator;
struct ActuatorKeys;
struct HeavyKeys;

extern "C" {
extern const char D_006EF408[]; /* "Wave" */
extern const char D_006EF410[]; /* "ActuatorLite" */
extern const char D_006EF420[]; /* "name" */
extern const char D_006EF428[]; /* "time" */
extern const char D_006EF430[]; /* "ActuatorHeavy" */
extern const char D_006EF440[]; /* "Key" */
extern const char D_006EF448[]; /* "value" */
s32 strcmp(const char *, const char *) throw();
double atof(const char *) throw();
/* matching device: the definition returns the text address as an integer. */
const char *func_004FDD54(Attribute **, const char *) throw();
void Octaword_fromText(Name *, const char *) throw();
void func_00522694(ActuatorKeys *, Key *, const Key &) throw();
/* matching device: the definition does not read the allocator that the constructor passes. */
void func_00522B3C(HeavyKeys *, const KeyAllocator &) throw();
/* matching device: the empty destructor is declared with the object its caller passes. */
void func_00522B4C(KeyAllocator *) throw();
void func_00522BE8(HeavyKeys *, const Key &) throw();
}

struct Name {
    u128 lo, hi;
    Name(const char *s) { Octaword_fromText(this, s); }
};

/* matching device: the size puts the allocator temporary below the key pair on the stack, as in retail. */
struct KeyAllocator {
    s32 pad[4];
    KeyAllocator() {}
    ~KeyAllocator() { func_00522B4C(this); }
};

struct ActuatorKeys {
    Key *start, *finish, *end_of_storage;
};

struct HeavyKeys {
    Key *start, *finish, *end_of_storage;
    void init(const KeyAllocator &a = KeyAllocator()) { func_00522B3C(this, a); }
};

struct Wave {
    Name name;
    f32 time;
    ActuatorKeys lite;
    HeavyKeys heavy;
    Wave(const char *n, f32 t) throw() : name(n), time(t)
    {
        lite.start = 0;
        lite.finish = 0;
        lite.end_of_storage = 0;
        heavy.init();
    }
};

/* push_back expanded in place: the list fields are read from the entry itself. */
static inline void push(Wave *w, const Key &x)
{
    ActuatorKeys *v = &w->lite;
    if (w->lite.finish != w->lite.end_of_storage) {
        new (w->lite.finish) Key(x.time, x.value);
        ++w->lite.finish;
    } else
        func_00522694(v, w->lite.finish, x);
}

struct AttributeList {
    Attribute *list;
    s32 index;
    AttributeList(Attribute *l) : list(l), index(-1) {}
    const char *get(const char *name) { return func_004FDD54(&list, name); }
};

struct WaveReader {
    u8 pad0[8];
    Wave *pending;
    s32 mode;
};

extern "C" void func_0028F684(WaveReader *self, const char *tag, Attribute *list)
{
    if (!strcmp(tag, D_006EF408)) {
        AttributeList a(list);
        const char *name = a.get(D_006EF420);
        const char *time = a.get(D_006EF428);
        self->pending = new Wave(name, atof(time));
    } else if (!strcmp(tag, D_006EF410)) {
        self->mode = 1;
    } else if (!strcmp(tag, D_006EF430)) {
        self->mode = 2;
    } else if (!strcmp(tag, D_006EF440)) {
        AttributeList a(list);
        f32 time = atof(a.get(D_006EF428));
        f32 value = atof(a.get(D_006EF448));
        Key key(time, value);
        switch (self->mode) {
        case 1:
            push(self->pending, key);
            break;
        case 2:
            func_00522BE8(&self->pending->heavy, key);
            break;
        }
    }
}
