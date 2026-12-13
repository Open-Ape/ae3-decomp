typedef struct { int first, second; } Pair;
typedef struct {
    void *vtable;
    int pad[10];
    void *current, *unknown[2], *saved;
    Pair *items;
} Object;
extern void *_Znwj(unsigned);
extern void *_Znaj(unsigned);
extern void func_00330658(void *, void *);
extern void func_003245A0(Object *, void *, void *);
extern char D_006B2A18[];
extern const Pair D_0070DD90;
extern const Pair D_0070DD98;
extern const Pair D_0070DDA0;
extern const Pair D_0070DDA8;
extern const Pair D_0070DDB0;
extern const Pair D_0070DDB8;
extern const Pair D_0070DDC0;
extern const Pair D_0070DDC8;
extern const Pair D_0070DDD0;

/* Both constructors initialize the same nine slots of the twelve-pair table. */
#define DEFINE_TABLE_INIT(name) \
void name(Object *self, void *context) \
{ \
    void *child = _Znwj(0x3C); \
    func_00330658(child, context); \
    func_003245A0(self, context, child); \
    self->vtable = D_006B2A18; \
    Pair *items = _Znaj(12 * sizeof(Pair)); \
    self->items = items; \
    self->saved = self->current; \
    items[0] = D_0070DD90; \
    items[1] = D_0070DD98; \
    items[2] = D_0070DDA0; \
    items[3] = D_0070DDA8; \
    items[4] = D_0070DDB0; \
    items[7] = D_0070DDB8; \
    items[5] = D_0070DDC0; \
    items[6] = D_0070DDC8; \
    items[11] = D_0070DDD0; \
}

DEFINE_TABLE_INIT(func_00330F10)
DEFINE_TABLE_INIT(func_0033108C)
