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
struct Record { u8 pad[32]; f32 values[6]; s32 id; };
struct Row { s32 id; f32 values[6]; };

extern "C" {
s32 FileList_findSize(File *, const char *);
s32 FileReader_getDefaultAllocator(void **);
s32 FileReader_load(void **, const char *, s32, s32);
s32 FileReader_free(void **, const char *);
void text_addFile(s32, s32, const char *, s32);
void ApeThrowRanking_construct(void *);
void ExdbApeThrowCharParam_construct(Table *, s32, s32);
Record *ExdbApeThrowCharParam_getRow(Table *, s32);
void ExdbApeThrowCharParam_destruct(Table *);
void _ZdlPv(void *);
void *ApeThrow_addTask(void *, const char *, s64, s32);
extern Archive *D_0064968C;
extern const Pair D_00702E90;
extern u8 ApeThrow_vtable[];
extern const char D_00702E98[], D_00702EA8[], D_00702EB8[], D_00702ED8[], D_00702EE0[];
extern const char D_00702F00[], D_00702F10[], D_00702F38[], D_00702F40[], D_00702F48[];
extern const char D_00702E10[], D_00702F50[], D_00702E00[];
extern Row D_00696690[2][8];
}

/* Prepares the minigame Ape Throw: records, music, monkey book data, the values of the throwers and thrown apes, and
 * the task that leads through its screens. */
extern "C" void ApeThrow_construct(u8 *self)
{
    Reader reader;
    List list;
    File file;
    TaskList_construct_base(self);
    *(void **)self = ApeThrow_vtable;
    ApeThrowRanking_construct(self + 0x240);
    MenuMusic_construct(self + 0x290);
    Resource *res = new Resource;
    MonkeyPacks_construct(res);
    *(Resource **)(self + 0x284) = res;

    void **mgr = fileReader();
    FileList_construct(&file);
    FileReader_load(mgr, D_00702EB8, FileReader_getDefaultAllocator(mgr), 0);
    FileReader_listDirectory(mgr, &file, D_00702E98, D_00702ED8);
    s32 data = FileList_findData(&file, D_00702EA8);
    s32 size = FileList_findSize(&file, D_00702EA8);
    /* The assignment target is taken before the allocation, as `D_0064968C = new Archive(data, size, 2)` does
       (an out-of-line constructor declared with an asm name gives the same bytes but leaves its symbol unresolved). */
    Archive **slot = &D_0064968C;
    Archive *archive = new Archive;
    MonkeyDB_construct(archive, data, size, 2);
    *slot = archive;
    FileReader_free(mgr, D_00702EE0);
    FileReader_load(mgr, D_00702F10, FileReader_getDefaultAllocator(mgr), 0);
    FileReader_listDirectory(mgr, &file, D_00702E98, D_00702F38);
    s32 other = FileList_findData(&file, D_00702F00);
    text_addFile(other, FileList_findSize(&file, D_00702F00), D_00702F00, 2);
    FileReader_listDirectory(mgr, &file, D_00702E10, D_00702F48);
    PackageReader_construct(&reader, FileList_findData(&file, D_00702F40));
    PackageSection_construct(&list);
    list.index = 0;
    PackageReader_getSection(&reader, D_00702F40, &list);
    for (; !done(list, PackageSection_getCount(&list)); ++list.index) {
        if (!strcmp(PackageSection_getEntry(&list, list.index)->name, D_00702F50)) {
            Table *table = new Table;
            Entry *first = PackageSection_getEntry(&list, list.index);
            Entry *second = PackageSection_getEntry(&list, list.index);
            ExdbApeThrowCharParam_construct(table, first->value, second->fieldC);
            for (s32 i = 0; i < 2; ++i) {
                for (s32 j = 0; j < 8; ++j) {
                    Record *r = ExdbApeThrowCharParam_getRow(table, 8 * i + j);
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
                ExdbApeThrowCharParam_destruct(table);
                _ZdlPv(table);
            }
            break;
        }
    }
    PackageSection_destruct(&list);
    *(s32 *)(self + 0x280) = 0;
    ApeThrow_addTask(self, D_00702E00, D_00702E90.value, 16);
    PackageReader_destruct(&reader);
    FileList_destruct(&file);
}
