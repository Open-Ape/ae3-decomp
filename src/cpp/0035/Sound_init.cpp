#include "common.h"
extern "C" {

typedef struct { s32 w[4]; } Obj16;
typedef struct { s32 a; s32 i; s32 pad[2]; } List;
typedef struct { char *name; s32 pad; s32 a8; s32 aC; } Entry;
typedef struct {
    s32 a0;
    s32 a4;
    s32 a8;
    s32 aC;
    s32 a10;
    s32 a14;
    void *a18;
} Sys;

extern Sys *D_00697F10;
extern s32 D_00697F0C;
extern void *D_006981A8;
extern void *D_006981D0;
extern void *D_006981D8;
extern void *D_006981C8;
extern void *D_00697D4C;
extern char D_00714078[];
extern char D_00714088[];
extern char D_007140A0[];
extern char D_007140A8[];

extern s32 loadedMusicBanks_create(void);
extern s32 genieSongs_create(void);
extern s32 soundFilter_start(void);
extern void *operator_new(s32);
extern s32 SoundConfig_construct(void *);
extern s32 SpuCache_construct(void *);
extern s32 SoundBdLoader_construct(void *);
extern s32 SpuLocalMemory_construct(void *);
extern s32 SoundEffectManager_construct(void *);
extern s32 CSoundTask_construct(void *);
extern s32 tasks_getRoot(void);
extern s32 SHandle_h2p(s32);
extern s32 CTask_AddTask(s32, void *);
extern s32 CTask_setName(s32, const char *);
extern s32 fileReader(void);
extern s32 FileReader_getDefaultAllocator(s32);
extern s32 FileReader_load(s32, void *, s32, s32);
extern s32 sound_getTablePackage(void);
extern void PackageReader_construct(Obj16 *, s32);
extern s32 PackageSection_construct(List *);
extern void PackageReader_getSection(Obj16 *, void *, List *);
extern s32 PackageSection_getCount(List *);
extern Entry *PackageSection_getEntry(List *, s32);
extern s32 PackageSection_destruct(List *);
extern s32 PackageReader_destruct(Obj16 *);
extern s32 strcmp(const char *, const char *);
extern s32 ExdbBgmDesc_construct(void *, s32, s32);

}
static inline bool done(const List &l, s32 n) { return l.i >= n; }
/* Builds the parts of the sound system at the start of the game: volume, sound memory, loaders, the task CSoundTask
 * and the table of the music. */
extern "C" void Sound_init(void)
{
    Obj16 a;
    List list;
    void *p1, *p2, *p3, *p4, *p5, *p6;
    Sys *s;
    s32 r;

    D_00697F10->a10 = 0;
    loadedMusicBanks_create();
    genieSongs_create();
    soundFilter_start();
    p1 = operator_new(4);
    SoundConfig_construct(p1);
    D_006981A8 = p1;
    p2 = operator_new(4);
    SpuCache_construct(p2);
    D_006981D0 = p2;
    p3 = operator_new(0x24);
    SoundBdLoader_construct(p3);
    D_006981D8 = p3;
    p4 = operator_new(0x14);
    SpuLocalMemory_construct(p4);
    D_006981C8 = p4;
    p5 = operator_new(4);
    SoundEffectManager_construct(p5);
    D_00697D4C = p5;
    s = D_00697F10;
    p6 = operator_new(0x1C);
    CSoundTask_construct(p6);
    s->aC = CTask_AddTask(SHandle_h2p(tasks_getRoot()), p6);
    CTask_setName(SHandle_h2p(D_00697F10->aC), D_00714078);
    r = fileReader();
    D_00697F0C = FileReader_load(r, D_00714088, FileReader_getDefaultAllocator(r), 0);
    PackageReader_construct(&a, sound_getTablePackage());
    {char *nm = D_007140A0;
    PackageSection_construct(&list);
    list.i = 0;
    PackageReader_getSection(&a, nm, &list);}
    for (; !done(list, PackageSection_getCount(&list)); list.i++) {
        Entry *e = PackageSection_getEntry(&list, list.i);
        if (strcmp(e->name, D_007140A8) == 0) {
            s = D_00697F10;
            void *q = operator_new(4);
            Entry *e1 = PackageSection_getEntry(&list, list.i);
            Entry *e2 = PackageSection_getEntry(&list, list.i);
            ExdbBgmDesc_construct(q, e1->a8, e2->aC);
            s->a18 = q;
        }
    }
    PackageSection_destruct(&list);
    PackageReader_destruct(&a);
}
