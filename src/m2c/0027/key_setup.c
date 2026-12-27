typedef int Quad __attribute__((mode(TI)));
typedef struct { Quad a, b; } Key;
typedef struct { void *buffer; char pad[0x48]; } Slot;
typedef struct {
    int a, b;
    char reserved[0xBC];
    int *values;
    char pad[8];
    int *index;
    char gap[0x14];
    Slot slots[2];
} Object;
extern void *_Znwj(unsigned);
extern void Octaword_fromText(Key *, int);
extern void Puppet_initialize(Object *, void *, const Key *, Quad, Quad, int, const Key *, int);

/* All overloads allocate the same two blocks and two 36-byte buffers.
 * Keep the object and selected arguments in the retail saved registers. */
#define INIT_COMMON() \
    register Object *self __asm__("$17") = obj; \
    int i; \
    self->a = 0; \
    self->b = 0; \
    int *values = _Znwj(16); \
    values[0] = 0; \
    values[1] = 0; \
    values[2] = 0; \
    values[3] = 0; \
    self->values = values; \
    int *index = _Znwj(8); \
    index[0] = -1; \
    index[1] = 0; \
    self->index = index; \
    __asm__("" : "+r"(self) : : "memory");

#define DEFINE_SINGLE_KEY(name) \
void name(Object *obj, void *owner, const Key *key, Quad a, Quad b, int x, int argy) \
{ \
    Key empty; \
    register int y __asm__("$23") = argy; \
    INIT_COMMON(); \
    __asm__("" : "+r"(y)); \
    for (i = 0; i < 2; i++) self->slots[i].buffer = _Znwj(36); \
    Octaword_fromText(&empty, 0); \
    Puppet_initialize(self, owner, key, a, b, x, &empty, y); \
}

#define DEFINE_TWO_KEYS(name) \
void name(Object *obj, void *owner, const Key *key, Quad a, Quad b, int x, const Key *other, int argy) \
{ \
    register int y __asm__("$23") = argy; \
    INIT_COMMON(); \
    for (i = 0; i < 2; i++) self->slots[i].buffer = _Znwj(36); \
    __asm__("" : : "r"(y)); \
    Puppet_initialize(self, owner, key, a, b, x, other, y); \
}

extern Key Puppet_defaultSceneFar;
#define DEFINE_DEFAULT_KEY(name) \
void name(Object *obj, void *in_owner, Quad a, Quad b, int x, const Key *other, int y) \
{ \
    register void *owner asm("s5") = in_owner; \
    Key key; \
    INIT_COMMON(); \
    __asm__("" : "+r"(owner)); \
    for (i = 0; i < 2; i++) self->slots[i].buffer = _Znwj(36); \
    Key *p = &key; \
    *p = Puppet_defaultSceneFar; \
    Puppet_initialize(self, owner, p, a, b, x, other, y); \
}

DEFINE_SINGLE_KEY(Puppet_constructInScene_base)
DEFINE_SINGLE_KEY(Puppet_constructInScene)
DEFINE_DEFAULT_KEY(Puppet_constructWithFar_base)
DEFINE_DEFAULT_KEY(Puppet_constructWithFar)
DEFINE_TWO_KEYS(Puppet_constructWithFarInScene_base)
DEFINE_TWO_KEYS(Puppet_constructWithFarInScene)
