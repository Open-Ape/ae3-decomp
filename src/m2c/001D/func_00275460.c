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
extern void func_00274F94(Object *, void *, const Key *, Quad, Quad, int, const Key *, int);

extern Key D_006ED7E0;

void func_00275460(Object *self, void *owner, Quad a, Quad b, int x, int y)
{
    Key key, empty;
    int i;
    self->a = 0;
    self->b = 0;
    int *values = _Znwj(16);
    values[0] = 0;
    values[1] = 0;
    values[2] = 0;
    values[3] = 0;
    self->values = values;
    int *index = _Znwj(8);
    index[0] = -1;
    index[1] = 0;
    self->index = index;
    for (i = 0; i < 2; i++)
        self->slots[i].buffer = _Znwj(36);
    Key *p = &key;
    *p = D_006ED7E0;
    Octaword_fromText(&empty, 0);
    func_00274F94(self, owner, p, a, b, x, &empty, y);
}
