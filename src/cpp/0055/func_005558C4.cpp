#include "common.h"

/* Handle layouts follow the constructors and the 16-byte table stride. */
struct File { void *entries; u8 pad[12]; };
struct Reader { void *table; u8 pad[12]; };
struct List { void *items; s32 index; u8 pad[8]; };
struct Entry { const char *name; s32 field4; s32 value; s32 fieldC; };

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
s32 strcmp(const char *, const char *);
}

static inline bool done(const List &list, s32 count) { return list.index >= count; }

struct Resource { u8 data[0xC8]; };
struct Archive { u8 data[8]; };

extern "C" {
void func_0025B550(void *);
void func_0025A90C(void *);
void func_0025D4FC(Resource *);
void func_0025D55C(Resource *, s32, s32);
void MonkeyDB_construct(Archive *, s32, s32, s32);
}

/* matching device: the callback pair can be loaded at word alignment. */
struct __attribute__((packed)) Pair { s64 value; };
struct Table { void *data; };
struct Record { u8 pad[32]; f32 values[6]; s32 id; };
struct Row { s32 id; f32 values[6]; };

extern "C" {
s32 func_0024DC9C(File *, const char *);
s32 func_00252C18(void **);
s32 func_00252B3C(void **, const char *, s32, s32);
s32 func_00252B8C(void **, const char *);
void func_001E825C(s32, s32, const char *, s32);
void func_003050C8(void *);
void func_001BFBDC(Table *, s32, s32);
Record *func_001BFA8C(Table *, s32);
void func_001BFED8(Table *);
void _ZdlPv(void *);
void *func_00556054(void *, const char *, s64, s32);
extern Archive *D_0064968C;
extern const Pair D_00702E90;
extern u8 D_006B0A90[];
extern const char D_00702E98[], D_00702EA8[], D_00702EB8[], D_00702ED8[], D_00702EE0[];
extern const char D_00702F00[], D_00702F10[], D_00702F38[], D_00702F40[], D_00702F48[];
extern const char D_00702E10[], D_00702F50[], D_00702E00[];
extern Row D_00696690[2][8];
}

extern "C" void func_005558C4(u8 *self)
{
    Reader reader;
    List list;
    File file;
    func_0025B550(self);
    *(void **)self = D_006B0A90;
    func_003050C8(self + 0x240);
    func_0025A90C(self + 0x290);
    Resource *res = new Resource;
    func_0025D4FC(res);
    *(Resource **)(self + 0x284) = res;

    void **mgr = func_00252E1C();
    func_0024DA28(&file);
    func_00252B3C(mgr, D_00702EB8, func_00252C18(mgr), 0);
    func_00252BC4(mgr, &file, D_00702E98, D_00702ED8);
    s32 data = func_0024DC84(&file, D_00702EA8);
    s32 size = func_0024DC9C(&file, D_00702EA8);
    /* The assignment target is taken before the allocation, as `D_0064968C = new Archive(data, size, 2)` does
       (an out-of-line constructor declared with an asm name gives the same bytes but leaves its symbol unresolved). */
    Archive **slot = &D_0064968C;
    Archive *archive = new Archive;
    MonkeyDB_construct(archive, data, size, 2);
    *slot = archive;
    func_00252B8C(mgr, D_00702EE0);
    func_00252B3C(mgr, D_00702F10, func_00252C18(mgr), 0);
    func_00252BC4(mgr, &file, D_00702E98, D_00702F38);
    s32 other = func_0024DC84(&file, D_00702F00);
    func_001E825C(other, func_0024DC9C(&file, D_00702F00), D_00702F00, 2);
    func_00252BC4(mgr, &file, D_00702E10, D_00702F48);
    func_0026DD4C(&reader, func_0024DC84(&file, D_00702F40));
    func_0026D030(&list);
    list.index = 0;
    func_0026DF38(&reader, D_00702F40, &list);
    for (; !done(list, func_0026D120(&list)); ++list.index) {
        if (!strcmp(func_0026D214(&list, list.index)->name, D_00702F50)) {
            Table *table = new Table;
            Entry *first = func_0026D214(&list, list.index);
            Entry *second = func_0026D214(&list, list.index);
            func_001BFBDC(table, first->value, second->fieldC);
            for (s32 i = 0; i < 2; ++i) {
                for (s32 j = 0; j < 8; ++j) {
                    Record *r = func_001BFA8C(table, 8 * i + j);
                    Row *row = &D_00696690[i][j];
                    /* matching device: keep the value array base distinct from the record id. */
                    f32 *out = (f32 *)(i * 224 + j * 28 + (u32)&D_00696690[0][0].values);
                    row->id = r->id;
                    out[0] = r->values[0];
                    out[1] = r->values[1];
                    out[2] = r->values[2];
                    out[3] = r->values[3];
                    out[4] = r->values[4];
                    out[5] = r->values[5];
                }
            }
            if (table) {
                func_001BFED8(table);
                _ZdlPv(table);
            }
            break;
        }
    }
    func_0026D0D0(&list);
    *(s32 *)(self + 0x280) = 0;
    func_00556054(self, D_00702E00, D_00702E90.value, 16);
    func_0026DDC8(&reader);
    func_0024DAC0(&file);
}
