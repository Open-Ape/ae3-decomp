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
/* matching device: the definition returns this address as s32. */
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
struct Record { u8 pad[32]; f32 values[33]; s32 id; };
struct Row { s32 id; f32 values[33]; };

extern "C" {
s32 func_0024DC9C(File *, const char *);
s32 func_00252C18(void **);
s32 func_00252B3C(void **, const char *, s32, s32);
s32 func_00252B8C(void **, const char *);
void func_001E825C(s32, s32, const char *, s32);
void func_001BF280(Table *, s32, s32);
/* matching device: the definition returns this address as s32. */
Record *func_001BF128(Table *, s32);
void func_001BF588(Table *);
void _ZdlPv(void *);
/* matching device: the definition takes the name address as s32 and the packed pair as a struct. */
void *func_00554BFC(void *, const char *, s64, s32);
extern Archive *D_0064968C;
extern const Pair D_007014E0;
extern u8 D_006B0960[];
extern const char D_007014E8[], D_007014F8[], D_00701508[], D_00701528[], D_00701530[];
extern const char D_00701550[], D_00701560[], D_00701588[], D_00701590[], D_00701598[];
extern const char D_00701460[], D_007015A0[], D_00701458[];
extern Row D_006957E0[12];
}

extern "C" void func_00554290(u8 *self)
{
    Reader reader;
    List list;
    File file;
    func_0025B550(self);
    *(void **)self = D_006B0960;
    func_0025A90C(self + 0x260);
    Resource *res = new Resource;
    func_0025D4FC(res);
    *(Resource **)(self + 0x244) = res;
    func_0025D55C(res, 0, 4);

    void **mgr = func_00252E1C();
    func_0024DA28(&file);
    func_00252B3C(mgr, D_00701508, func_00252C18(mgr), 0);
    func_00252BC4(mgr, &file, D_007014E8, D_00701528);
    s32 data = func_0024DC84(&file, D_007014F8);
    s32 size = func_0024DC9C(&file, D_007014F8);
    /* The assignment target is taken before the allocation, as `D_0064968C = new Archive(data, size, 2)` does
       (an out-of-line constructor declared with an asm name gives the same bytes but leaves its symbol unresolved). */
    Archive **slot = &D_0064968C;
    Archive *archive = new Archive;
    MonkeyDB_construct(archive, data, size, 2);
    *slot = archive;
    func_00252B8C(mgr, D_00701530);
    func_00252B3C(mgr, D_00701560, func_00252C18(mgr), 0);
    func_00252BC4(mgr, &file, D_007014E8, D_00701588);
    s32 other = func_0024DC84(&file, D_00701550);
    func_001E825C(other, func_0024DC9C(&file, D_00701550), D_00701550, 2);
    func_00252BC4(mgr, &file, D_00701460, D_00701598);
    func_0026DD4C(&reader, func_0024DC84(&file, D_00701590));
    func_0026D030(&list);
    list.index = 0;
    func_0026DF38(&reader, D_00701590, &list);
    for (; !done(list, func_0026D120(&list)); ++list.index) {
        if (!strcmp(func_0026D214(&list, list.index)->name, D_007015A0)) {
            Table *table = new Table;
            Entry *first = func_0026D214(&list, list.index);
            Entry *second = func_0026D214(&list, list.index);
            func_001BF280(table, first->value, second->fieldC);
            for (s32 i = 0; i < 12; ++i) {
                Record *r = func_001BF128(table, i);
                Row *row = &D_006957E0[i];
                /* matching device: keep the value array base distinct from the record id. */
                f32 *out = (f32 *)(i * 136 + (u32)&D_006957E0[0].values);
                row->id = r->id;
                out[0] = r->values[1];
                out[1] = r->values[2];
                out[2] = r->values[3];
                out[3] = r->values[4];
                out[4] = r->values[5];
                out[5] = r->values[16];
                out[6] = r->values[0];
                out[7] = r->values[23];
                out[8] = r->values[27];
                out[9] = r->values[28];
                out[10] = r->values[24];
                out[11] = r->values[26];
                out[12] = r->values[25];
                out[13] = r->values[19];
                out[14] = r->values[17];
                out[15] = r->values[18];
                out[16] = r->values[21];
                out[17] = r->values[22];
                out[18] = r->values[20];
                out[19] = r->values[32];
                out[20] = r->values[29];
                out[21] = r->values[31];
                out[22] = r->values[30];
                out[23] = r->values[10];
                out[24] = r->values[6];
                out[25] = r->values[11];
                out[26] = r->values[7];
                out[27] = r->values[9];
                out[28] = r->values[8];
                out[29] = r->values[12];
                out[30] = r->values[14];
                out[31] = r->values[15];
                out[32] = r->values[13];
            }
            if (table) {
                func_001BF588(table);
                _ZdlPv(table);
            }
            break;
        }
    }
    func_0026D0D0(&list);
    *(s32 *)(self + 0x254) = 0;
    *(s32 *)(self + 0x240) = 0;
    func_00554BFC(self, D_00701458, D_007014E0.value, 16);
    func_0026DDC8(&reader);
    func_0024DAC0(&file);
}
