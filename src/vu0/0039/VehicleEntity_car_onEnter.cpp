/* matching device: -mvu0-use-vf1-vf31 enables the vector transforms. */
#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

struct File { void *entries; };
extern "C" {
void FileList_construct(File *);
void FileList_destruct(File *);
void **fileReader();
s32 FileReader_listDirectory(void **, File *, const char *, const char *);
s32 FileList_findData(File *, const char *);
s32 FileList_findSize(File *, const char *);
s32 FileReader_getDefaultAllocator(void **);
s32 FileReader_load(void **, const char *, s32, s32);
void FileReader_free(void **, const char *);
void text_addFile(s32, s32, const char *, s32);
}

struct Reader { void *table; u8 pad[12]; };
struct List { void *items; };
struct Entry { const char *name; s32 other, value, size; };
struct Name { s128 lo, hi; };
struct Group { u32 field0, field4; };
struct Clip { s32 pad[2]; f32 end; };
struct Item { u8 pad[0x2C]; f32 start, end; u8 gap[0x54]; Clip **resource; };
extern "C" {
s32 FileList_atEnd(File *);
s32 FileList_getData(File *);
s32 FileList_getSize(File *);
const char *FileList_getName(File *);
void FileList_next(File *);
void FileReader_endPreload(void **);
void PackageReader_construct(Reader *, s32);
void PackageSection_construct(List *);
void PackageReader_getSection(Reader *, const char *, List *);
s32 PackageSection_getCount(List *);
Entry *PackageSection_getEntry(List *, s32);
void PackageSection_destruct(List *);
void PackageReader_destruct(Reader *);
void PackageReader_addResources(Reader *);
s32 strcmp(const char *, const char *);
void spriteLayers_create(s32, s32, s32);
void Octaword_fromText(Name *, const char *);
void LayoutSet_construct(Group *);
Item *LayoutSet_add(Group *, const Name *, s32, s32);
Item *LayoutSet_find(Group *, const Name *);
void AnimatedLayout_show(Item *, s32);
void Layout_visitPictures(void *);
}

typedef int Words __attribute__((vector_size(16)));

static inline bool same(const Name &a, const Name &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

typedef float Vec __attribute__((vector_size(16)));
struct Frame { Name name; Reader reader; Name target; char buf[64]; Name key; File file; List list; };
extern "C" {
/* matching device: this caller passes the object; the matched definition takes no arguments. */
void vehicle_playBoardingSounds(void *);
void vehicle_playRideSmoke(void *, s128);
void VehicleEntity_car_startEngineSound(void *);
void vibration_play(s32, Name *, f32, f32);
const char *stageFiles_getDirectory();
Name *stage_getAreaName();
void Layout_setPriority(void *, s32);
void AnimatedLayout_setPartFrame(Item *, const char *, f32);
s32 sprintf(char *, const char *, ...);
extern Name D_0071E8B0;
extern const char D_0071E8D0[], D_0071E8D8[], D_0071E8E8[], D_0071E8F0[];
extern const char D_0071E8F8[], D_0071E900[], D_0071E908[], D_0071E918[], D_0071E928[], D_0071E938[];
}

static inline s128 transform(u8 *self, Vec v)
{
    Vec acc = __builtin_mips5900_vmulbc(15, (*(Vec *)(self + 0x930)), v, 1, (*(Vec *)(self + 0x930)));
    acc = __builtin_mips5900_vmaddbc(15, acc, (*(Vec *)(self + 0x940)), v, 2, (*(Vec *)(self + 0x940)));
    acc = __builtin_mips5900_vmaddbc(15, acc, (*(Vec *)(self + 0x950)), v, 4, (*(Vec *)(self + 0x950)));
    return (s128)__builtin_mips5900_vmaddbc(15, acc, (*(Vec *)(self + 0x960)), v, 8, (*(Vec *)(self + 0x960)));
}

extern "C" void VehicleEntity_car_onEnter(u8 *self)
{
    Frame f;
    *(s32 *)(self + 0xA34) = 0;
    self[0xA24] = 1;
    *(s32 *)(self + 0xD90) = 30;
    vehicle_playBoardingSounds(self);
    vehicle_playRideSmoke(self, transform(self, *(Vec *)(self + 0xCC0)));
    VehicleEntity_car_startEngineSound(self);
    {
        /* matching device: the address and then the second half share one register,
           and the halves are stored as float vectors to keep the store order. */
        register const Words *source asm("$14") = (const Words *)&D_0071E8B0;
        Words lo = *(const Words *)&D_0071E8B0;
        register Words hi asm("$14") = source[1];
        *(s32 *)(self + 0xA28) = 2;
        ((Vec *)&f.name)[0] = (Vec)lo;
        ((Vec *)&f.name)[1] = (Vec)hi;
        vibration_play(0, &f.name, 1.0f, 1.0f);
    }
    spriteLayers_create(24, 16, 32);
    FileList_construct(&f.file);
    void **mgr = fileReader();
    FileReader_listDirectory(mgr, &f.file, stageFiles_getDirectory(), D_0071E8D0);
    s32 data = FileList_findData(&f.file, D_0071E8D8);
    if (data) {
        PackageReader_construct(&f.reader, data);
        PackageSection_construct(&f.list);
        PackageReader_getSection(&f.reader, D_0071E8E8, &f.list);
        for (s32 i = 0; i < PackageSection_getCount(&f.list); ++i) {
            Octaword_fromText(&f.name, PackageSection_getEntry(&f.list, i)->name);
            Octaword_fromText(&f.target, D_0071E918);
            if (same(f.name, f.target)) {
                for (s32 j = 0; j < 8; ++j) {
                    sprintf(f.buf, D_0071E928, j);
                    Octaword_fromText(&f.key, f.buf);
                    f.name = f.key;
                    LayoutSet_add((Group *)(self + 0xA3C), &f.name, PackageSection_getEntry(&f.list, i)->value, 24);
                    Item *item = LayoutSet_find((Group *)(self + 0xA3C), &f.name);
                    Layout_setPriority(item->resource, 3);
                    AnimatedLayout_show(item, 0);
                    Layout_visitPictures(item->resource);
                }
            } else {
                LayoutSet_add((Group *)(self + 0xA3C), &f.name, PackageSection_getEntry(&f.list, i)->value, 24);
                Item *item = LayoutSet_find((Group *)(self + 0xA3C), &f.name);
                Octaword_fromText(&f.key, D_0071E938);
                if (same(f.name, f.key))
                    AnimatedLayout_show(item, 0);
                else
                    AnimatedLayout_show(item, 1);
                item->end = (*item->resource)->end - 1.0f;
                item->start = 1.0f;
                Layout_setPriority(item->resource, 2);
                Layout_visitPictures(item->resource);
            }
        }
        PackageSection_destruct(&f.list);
        PackageReader_destruct(&f.reader);
    }
    Octaword_fromText(&f.key, D_0071E8F0);
    Item *item = LayoutSet_find((Group *)(self + 0xA3C), &f.key);
    Layout_setPriority(item->resource, 7);
#define mode (*(s32 *)(self + 0xB90))
#define a (*(s128 *)(self + 0xA50))
#define b (*(s128 *)(self + 0xA60))
    mode = 0;
    a = m2c_ee_vec4_bits(-0.000075f, 0, -0.00008f, 0);
    b = m2c_ee_vec4_bits(-0.01f, 0, 0.05f, 0);
    f.key = *stage_getAreaName();
    Octaword_fromText(&f.target, D_0071E8F8);
    if (same(f.key, f.target)) {
        a = m2c_ee_vec4_bits(0.000038f, 0, 0.000038f, 0);
        b = m2c_ee_vec4_bits(0.004f, 0, -0.01f, 0);
        mode = 2;
    } else {
        Octaword_fromText(&f.name, D_0071E908);
        if (same(f.key, f.name)) {
            a = m2c_ee_vec4_bits(0.000045f, 0, 0.00005f, 0);
            b = m2c_ee_vec4_bits(0.01f, 0, 0.05f, 0);
            mode = 1;
        }
    }
    AnimatedLayout_setPartFrame(item, D_0071E900, (f32)mode);
    FileList_destruct(&f.file);
}
