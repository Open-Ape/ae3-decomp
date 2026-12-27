#include "common.h"

/* Handle layouts follow the constructors and the 16-byte table stride. */
struct File { void *entries; u8 pad[12]; };
struct Reader { void *table; u8 pad[12]; };
struct List { void *items; s32 index; u8 pad[8]; };
struct Entry { const char *name; s32 field4; s32 value; s32 fieldC; };

extern "C" {
void FileList_construct(File *);
void FileList_destruct(File *);
void **fileReader();
s32 FileReader_listDirectory(void **, File *, const char *, const char *);
s32 FileList_findData(File *, const char *);
void PackageReader_construct(Reader *, s32);
void PackageSection_construct(List *);
void PackageReader_getSection(Reader *, const char *, List *);
s32 PackageSection_getCount(List *);
/* matching device: the definition returns this address as s32. */
Entry *PackageSection_getEntry(List *, s32);
void PackageSection_destruct(List *);
void PackageReader_destruct(Reader *);
s32 strcmp(const char *, const char *);
}

static inline bool done(const List &list, s32 count) { return list.index >= count; }

struct Resource { u8 data[0xC8]; };
struct Archive { u8 data[8]; };

extern "C" {
void TaskList_construct_base(void *);
void MenuMusic_construct(void *);
void MonkeyPacks_construct(Resource *);
void MonkeyPacks_open(Resource *, s32, s32);
void MonkeyDB_construct(Archive *, s32, s32, s32);
}

/* matching device: the callback pair can be loaded at word alignment. */
struct __attribute__((packed)) Pair { s64 value; };
struct Table { void *data; };
struct Record { u8 pad[32]; f32 values[33]; s32 id; };
struct Row { s32 id; f32 values[33]; };

extern "C" {
s32 FileList_findSize(File *, const char *);
s32 FileReader_getDefaultAllocator(void **);
s32 FileReader_load(void **, const char *, s32, s32);
s32 FileReader_free(void **, const char *);
void text_addFile(s32, s32, const char *, s32);
void ExdbApeFistCharParam_construct(Table *, s32, s32);
/* matching device: the definition returns this address as s32. */
Record *ExdbApeFistCharParam_getRow(Table *, s32);
void ExdbApeFistCharParam_destruct(Table *);
void _ZdlPv(void *);
/* matching device: the definition takes the name address as s32 and the packed pair as a struct. */
void *ApeFist_addTask(void *, const char *, s64, s32);
extern Archive *D_0064968C;
extern const Pair D_007014E0;
extern u8 ApeFist_vtable[];
extern const char D_007014E8[], D_007014F8[], D_00701508[], D_00701528[], D_00701530[];
extern const char D_00701550[], D_00701560[], D_00701588[], D_00701590[], D_00701598[];
extern const char D_00701460[], D_007015A0[], D_00701458[];
extern Row D_006957E0[12];
}

/* Prepares the minigame Ape Fist: music, monkey book data and texts, the values of its twelve fighters, and the task
 * that leads through its screens. */
extern "C" void ApeFist_construct(u8 *self)
{
    Reader reader;
    List list;
    File file;
    TaskList_construct_base(self);
    *(void **)self = ApeFist_vtable;
    MenuMusic_construct(self + 0x260);
    Resource *res = new Resource;
    MonkeyPacks_construct(res);
    *(Resource **)(self + 0x244) = res;
    MonkeyPacks_open(res, 0, 4);

    void **mgr = fileReader();
    FileList_construct(&file);
    FileReader_load(mgr, D_00701508, FileReader_getDefaultAllocator(mgr), 0);
    FileReader_listDirectory(mgr, &file, D_007014E8, D_00701528);
    s32 data = FileList_findData(&file, D_007014F8);
    s32 size = FileList_findSize(&file, D_007014F8);
    /* The assignment target is taken before the allocation, as `D_0064968C = new Archive(data, size, 2)` does
       (an out-of-line constructor declared with an asm name gives the same bytes but leaves its symbol unresolved). */
    Archive **slot = &D_0064968C;
    Archive *archive = new Archive;
    MonkeyDB_construct(archive, data, size, 2);
    *slot = archive;
    FileReader_free(mgr, D_00701530);
    FileReader_load(mgr, D_00701560, FileReader_getDefaultAllocator(mgr), 0);
    FileReader_listDirectory(mgr, &file, D_007014E8, D_00701588);
    s32 other = FileList_findData(&file, D_00701550);
    text_addFile(other, FileList_findSize(&file, D_00701550), D_00701550, 2);
    FileReader_listDirectory(mgr, &file, D_00701460, D_00701598);
    PackageReader_construct(&reader, FileList_findData(&file, D_00701590));
    PackageSection_construct(&list);
    list.index = 0;
    PackageReader_getSection(&reader, D_00701590, &list);
    for (; !done(list, PackageSection_getCount(&list)); ++list.index) {
        if (!strcmp(PackageSection_getEntry(&list, list.index)->name, D_007015A0)) {
            Table *table = new Table;
            Entry *first = PackageSection_getEntry(&list, list.index);
            Entry *second = PackageSection_getEntry(&list, list.index);
            ExdbApeFistCharParam_construct(table, first->value, second->fieldC);
            for (s32 i = 0; i < 12; ++i) {
                Record *r = ExdbApeFistCharParam_getRow(table, i);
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
                ExdbApeFistCharParam_destruct(table);
                _ZdlPv(table);
            }
            break;
        }
    }
    PackageSection_destruct(&list);
    *(s32 *)(self + 0x254) = 0;
    *(s32 *)(self + 0x240) = 0;
    ApeFist_addTask(self, D_00701458, D_007014E0.value, 16);
    PackageReader_destruct(&reader);
    FileList_destruct(&file);
}
