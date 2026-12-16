/* matching device: -fno-expensive-optimizations preserves the instruction order. */
#include "common.h"
extern "C" int strcmp(const char *, const char *);

struct File { u8 pad[16]; };
struct Reader { u8 pad[16]; };
struct List { s32 pad; s32 index; s32 rest[2]; };
struct Entry { char *name; s32 pad; s32 value, value2; };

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
s32 func_0026D214(List *, s32);
void func_0026D0D0(List *);
void func_0026DDC8(Reader *);
extern char D_006F2350[], D_006F2328[], D_006F2360[], D_006F2370[], D_006F2380[], D_006F2388[];
extern char D_006F2398[], D_006F23A0[], D_006F23A8[], D_00649910[];
s32 func_0036EDAC(s32, void *, void *);
s32 func_005319A8(void *, void *, s32);
s32 func_0026FCF0(void *, s32);
void *func_002716BC();
s32 func_003713C8(void *, s32);
void func_0036C630(void *, s32, s32, s32);
}

struct Item { s32 id; u8 a, b, c; u64 flags; };
struct Buffer { s32 a, b; };
struct State {
    u8 pad[0x10];
    s32 header, a, b;
    s32 x, y, x2, y2;
    Buffer *buffer;
    s32 data;
    u8 pad34[9];
    u8 active, first, second;
    s32 index;
    Item items[6];
};

static inline bool Done(const List &l, s32 n) { return l.index >= n; }

extern "C" void func_00531A54(State *s)
{
    if (!s->header) {
        Reader reader;
        List list;
        File file;
        s->header = func_0036EDAC(640, D_006F2350, D_006F2328);
        s->a = 0;
        s->b = 0;
        s->active = 0;
        s32 i = 0;
        do {
            Item *item = s->items + i;
            item->id = 0;
            item->a = 0;
            item->b = 0;
            item->c = 0;
            item->flags = 0;
            item->id = func_0036EDAC(0x2800, D_006F2360, D_006F2328);
            func_005319A8((void *)item->id, 0, 0);
        } while (++i < 6);
        s->data = func_0036EDAC(0x10000, D_006F2370, D_006F2328);
        s32 size = func_0026FCF0(D_00649910, s->data);
        size += func_003713C8(func_002716BC(), s->data + size);
        Buffer *buf = new Buffer;
        func_0036C630(buf, s->data, size, 6);
        s->buffer = buf;
        func_0024DA28(&file);
        func_00252BC4(func_00252E1C(), &file, D_006F2388, D_006F2380);
        func_0026DD4C(&reader, func_0024DC84(&file, D_006F2398));
        func_0026D030(&list);
        list.index = 0;
        func_0026DF38(&reader, D_006F23A0, &list);
        while (!Done(list, func_0026D120(&list))) {
            s->x = ((Entry *)func_0026D214(&list, list.index))->value;
            s->y = ((Entry *)func_0026D214(&list, list.index))->value2;
            break;
        }
        func_0026D0D0(&list);
        func_0026D030(&list);
        list.index = 0;
        func_0026DF38(&reader, D_006F23A8, &list);
        while (!Done(list, func_0026D120(&list))) {
            s->x2 = ((Entry *)func_0026D214(&list, list.index))->value;
            s->y2 = ((Entry *)func_0026D214(&list, list.index))->value2;
            break;
        }
        func_0026D0D0(&list);
        s->first = 0;
        s->second = 0;
        s->index = 0;
        func_0026DDC8(&reader);
        func_0024DAC0(&file);
    }
}
