#include "common.h"

/* Field offsets inferred from the picture initializers and iterator accesses. */
struct File { u8 data[16]; };
struct Reader { u8 data[16]; };
struct List { s32 pad; s32 index; s32 rest[2]; };
struct Entry { s32 pad[2]; s32 value; };
struct Picture { u8 data[0x18]; };
struct Object {
    u8 pad[0x20];
    s32 mode;
    u8 pad24[12];
    f32 amount;
    u8 pad34[0x1C];
    u64 flags;
    u8 pad58[12];
    Picture pictures[2];
    s32 a, b;
    bool active;
    s32 value;
    u8 padA4[12];
    u8 x, y;
    s32 index, id, slots[5];
};

extern "C" {
void func_0024DA28(File *);
void func_0024DAC0(File *);
void **func_00252E1C();
s32 func_00252BC4(void **, File *, const char *, const char *);
s32 func_0024DC84(File *, const char *);
void func_0026DD4C(Reader *, s32);
void func_0026D030(List *);
void func_0026DF38(Reader *, const char *, List *);
s32 func_0026D120(List *);
Entry *func_0026D214(List *, s32);
void func_0026D0D0(List *);
void func_0026DDC8(Reader *);
void func_002B43A0(Object *, const char *, const char *, s32);
void func_002B5588(Object *);
void _ZN8Ipicture10initializeEii(Picture *, s32, s32);
extern char D_006F2D80[], D_006F2D88[], D_006F2D90[], D_006F2D98[];
}

static inline bool done(const List &list, s32 count) { return list.index >= count; }

extern "C" void func_00535724(Object *self, const char *name, s32 mode, s32 id)
{
    if (!self->active) {
        Reader reader;
        List list;
        File file;
        self->x = 0;
        self->y = 0;
        func_002B43A0(self, name, D_006F2D80, mode);
        _ZN8Ipicture10initializeEii(&self->pictures[0], 512, 448);
        _ZN8Ipicture10initializeEii(&self->pictures[1], 512, 448);
        self->a = 0;
        self->b = 0;
        func_0024DA28(&file);
        func_00252BC4(func_00252E1C(), &file, name, D_006F2D88);
        func_0026DD4C(&reader, func_0024DC84(&file, D_006F2D90));
        func_0026D030(&list);
        list.index = 0;
        func_0026DF38(&reader, D_006F2D98, &list);
        /* matching device: retain the iterator test even though only the first entry is used. */
        while (!done(list, func_0026D120(&list))) {
            self->value = func_0026D214(&list, list.index)->value;
            break;
        }
        func_0026D0D0(&list);
        self->mode = 1;
        self->flags |= 6;
        self->amount = 91.0f;
        func_002B5588(self);
        self->active = true;
        self->id = id;
        self->index = -1;
        self->slots[1] = 0;
        self->slots[2] = 0;
        self->slots[3] = 0;
        self->slots[4] = 0;
        self->slots[0] = 0;
        func_0026DDC8(&reader);
        func_0024DAC0(&file);
    }
}
