#include "common.h"
extern "C" {

typedef struct { s32 w[4]; } Obj16;
typedef struct { s32 a; s32 i; s32 pad[2]; } List;
typedef struct { char *name; s32 pad; s32 a8; s32 aC; } Entry;
typedef struct { s128 a; s128 b; } Blk32;
typedef struct { Blk32 *blk; char *name; } Slot;
typedef struct { Slot *slots; s32 count; } SeqTab;
typedef struct { u8 pad[0x1328]; SeqTab tab[42]; } SysData;

extern s32 fileReader(void);
extern s32 FileReader_getDefaultAllocator(s32);
extern s32 FileReader_load(s32, void *, s32, s32);
extern void PackageReader_construct(Obj16 *, s32);
extern s32 PackageSection_construct(List *);
extern void PackageReader_getSection(Obj16 *, void *, List *);
extern s32 PackageSection_getCount(List *);
extern Entry *PackageSection_getEntry(List *, s32);
extern s32 PackageSection_destruct(List *);
extern s32 PackageReader_destruct(Obj16 *);
extern s32 strcmp(const char *, const char *);
extern s32 strlen(const char *);
extern char *strcpy(char *, const char *);
extern void *operator_new(s32);
extern void operator_delete(void *);
extern s32 ExdbAnimSequence_construct(void *, s32, s32);
extern s32 ExdbAnimSequence_getRowCount(void *);
extern u8 *ExdbAnimSequence_getRow(void *, s32);
extern s32 ExdbAnimSequence_destruct(void *);
extern void *MemoryManager_allocate(s32 size, const char *file, const char *func);
extern char D_006D07F8[];
extern char D_006D0818[];
extern char D_006D0820[];
extern char D_006D07C8[];
extern char *D_0063DC60[];
extern SysData D_0063DD10;

}
static inline bool done(const List &l, s32 n) { return l.i >= n; }
extern "C" void _ZN5enemy6System16loadAnimSequenceEv(void)
{
    void *seq[42];
    Obj16 a;
    List list;
    s32 r;
    s32 i;
    s32 i2;
    s32 j;
    s32 n;
    s32 total;
    s32 size;
    u8 *buf;
    Slot *slot;
    Blk32 *blk;
    char *str;

    size = 0;
    total = 0;
    r = fileReader();
    PackageReader_construct(&a, FileReader_load(r, D_006D07F8, FileReader_getDefaultAllocator(r), 0));
    for (i = 0; i < 42; i++) {
        seq[i] = 0;
        PackageSection_construct(&list);
        list.i = 0;
        PackageReader_getSection(&a, D_006D0818, &list);
        for (; !done(list, PackageSection_getCount(&list)); list.i++) {
            Entry *e = PackageSection_getEntry(&list, list.i);
            if (strcmp(e->name, D_0063DC60[i]) == 0) {
                void *p = operator_new(4);
                Entry *e1 = PackageSection_getEntry(&list, list.i);
                Entry *e2 = PackageSection_getEntry(&list, list.i);
                ExdbAnimSequence_construct(p, e1->a8, e2->aC);
                seq[i] = p;
                break;
            }
        }
        PackageSection_destruct(&list);
        n = ExdbAnimSequence_getRowCount(seq[i]);
        total += n;
        size += n << 5;
        {
            s32 k;
            for (k = 0; k < n; k++) {
                size += strlen((char *)ExdbAnimSequence_getRow(seq[i], k) + 0x20) + 1;
            }
        }
    }
    buf = (u8 *)MemoryManager_allocate((total << 3) + size, D_006D0820, D_006D07C8);
    slot = (Slot *)buf;
    blk = (Blk32 *)(buf + (total << 3));
    str = (char *)(blk + total);
    for (i2 = 0; i2 < 42; i2++) {
        n = ExdbAnimSequence_getRowCount(seq[i2]);
        D_0063DD10.tab[i2].slots = slot;
        D_0063DD10.tab[i2].count = n;
        for (j = 0; j < n; j++) {
            slot->blk = blk;
            slot->name = str;
            slot++;
            *blk++ = *(Blk32 *)ExdbAnimSequence_getRow(seq[i2], j);
            strcpy(str, (char *)ExdbAnimSequence_getRow(seq[i2], j) + 0x20);
            str += strlen((char *)ExdbAnimSequence_getRow(seq[i2], j) + 0x20) + 1;
        }
        {
            void *p = seq[i2];
            if (p) {
                ExdbAnimSequence_destruct(p);
                operator_delete(p);
            }
        }
    }
    PackageReader_destruct(&a);
}
