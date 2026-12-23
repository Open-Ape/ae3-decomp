// func_00531A54: void <unnamed>::McAccess::initialize() (name from the game's own debug text at 0x006F2328). Makes
// room for the saved games of the memory card, keeps a copy of the state of the game and finds the icon files.
/* matching device: -fno-expensive-optimizations preserves the instruction order. */
#include "mc_access.h"

struct GZDeflator { void *m_data; int m_size; };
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
void *func_0036EDAC(s32 size, const char *name, const char *function);
s32 func_005319A8(SaveData *, const void *data, s32 size); /* fills a saved game; without data it is an empty one */
s32 func_0026FCF0(void *, u8 *target); /* writes the player's state; returns the number of bytes */
void *func_002716BC();
s32 func_003713C8(void *, u8 *target); /* writes the table of named values; returns the number of bytes */
void func_0036C630(GZDeflator *, const void *source, s32 size, s32 level); /* compresses */
}

enum { MAX_FILES = 10 };

static inline bool Done(const List &l, s32 n) { return l.index >= n; }

void McAccess::initialize()
{
    if (!files) {
        Reader reader;
        List list;
        File file;
        files = (CardFile *)func_0036EDAC(MAX_FILES * sizeof(CardFile), D_006F2350, D_006F2328);
        chosen = 0;
        fileCount = 0;
        found = 0;
        s32 i = 0;
        do {
            SaveSlot *slot = slots + i;
            slot->save = 0;
            slot->present = 0;
            slot->loaded = 0;
            slot->dirty = 0;
            slot->modified = 0;
            slot->save = (SaveData *)func_0036EDAC(sizeof(SaveData), D_006F2360, D_006F2328);
            func_005319A8(slot->save, 0, 0);
        } while (++i < MC_SLOTS);
        work = (u8 *)func_0036EDAC(0x10000, D_006F2370, D_006F2328);
        s32 size = func_0026FCF0(D_00649910, work);
        size += func_003713C8(func_002716BC(), work + size);
        GZDeflator *compressed = new GZDeflator;
        func_0036C630(compressed, work, size, 6);
        backup = compressed;
        func_0024DA28(&file);
        func_00252BC4(func_00252E1C(), &file, D_006F2388, D_006F2380);
        func_0026DD4C(&reader, func_0024DC84(&file, D_006F2398));
        func_0026D030(&list);
        list.index = 0;
        func_0026DF38(&reader, D_006F23A0, &list);
        while (!Done(list, func_0026D120(&list))) {
            iconSys = (void *)((Entry *)func_0026D214(&list, list.index))->value;
            iconSysSize = ((Entry *)func_0026D214(&list, list.index))->value2;
            break;
        }
        func_0026D0D0(&list);
        func_0026D030(&list);
        list.index = 0;
        func_0026DF38(&reader, D_006F23A8, &list);
        while (!Done(list, func_0026D120(&list))) {
            icon = (void *)((Entry *)func_0026D214(&list, list.index))->value;
            iconSize = ((Entry *)func_0026D214(&list, list.index))->value2;
            break;
        }
        func_0026D0D0(&list);
        hasIcon = 0;
        hasIconSys = 0;
        error = 0;
        func_0026DDC8(&reader);
        func_0024DAC0(&file);
    }
}
