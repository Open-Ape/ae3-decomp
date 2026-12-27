/* matching device: a file of its own for the option -fno-expensive-optimizations, which gives the order of two instructions. */
#include "game/menus/memory_card_internal.h"

extern const char INITIALIZE[] = "void <unnamed>::McAccess::initialize()"; /* the owner of the blocks of memory */

static inline bool isAtEnd(const ArchiveSearch &search, s32 count)
{
    return search.index >= count;
}

/*
 * Makes room for the list of files and the saved games, packs the present state of the game (that is what will be saved) and
 * finds icon.sys and saru3.ico in the archive of the menu.
 */
extern "C" void McAccess_initialize(McAccess *self)
{
    if (self->files)
        return;
    self->files = (CardFile *)MemoryManager_allocate(MAX_CARD_FILES * sizeof(CardFile), "McAccess_dir", INITIALIZE);
    self->chosen = 0;
    self->fileCount = 0;
    self->isGameOnCard = 0;
    s32 i = 0;
    do {
        McAccess::Slot *slot = self->slots + i;
        slot->save = 0;
        slot->isPresent = false;
        slot->isRead = false;
        slot->isDirty = false;
        slot->modified = 0;
        slot->save = (SaveData *)MemoryManager_allocate(sizeof(SaveData), "McAccess_load", INITIALIZE);
        SaveData_fill(slot->save, 0, 0);
    } while (++i < SAVE_SLOTS);
    self->work = (u8 *)MemoryManager_allocate(SAVE_WORK_SIZE, "McAccess_tmp", INITIALIZE);
    s32 size = PlayerStatus_write(&playerStatus, self->work);
    size += Variables_write(getGameValues(), self->work + size);
    GZDeflator *state = (GZDeflator *)_Znwj(sizeof(GZDeflator));
    GZDeflator_construct(state, self->work, size, 6);
    self->gameState = state;

    Archive archive;
    ArchiveSearch search;
    FileHandle folder;
    FileList_construct(&folder);
    FileReader_listDirectory(fileReader(), &folder, "/etc/memorycard", "pck");
    PackageReader_construct(&archive, FileList_findData(&folder, "ui"));
    PackageSection_construct(&search);
    search.index = 0;
    PackageReader_getSection(&archive, "sys", &search);
    while (!isAtEnd(search, PackageSection_getCount(&search))) {
        self->iconSys = PackageSection_getEntry(&search, search.index)->data;
        self->iconSysSize = PackageSection_getEntry(&search, search.index)->size;
        break;
    }
    PackageSection_destruct(&search);
    PackageSection_construct(&search);
    search.index = 0;
    PackageReader_getSection(&archive, "ico", &search);
    while (!isAtEnd(search, PackageSection_getCount(&search))) {
        self->icon = PackageSection_getEntry(&search, search.index)->data;
        self->iconSize = PackageSection_getEntry(&search, search.index)->size;
        break;
    }
    PackageSection_destruct(&search);
    self->hasIcon = false;
    self->hasIconSys = false;
    self->error = 0;
    PackageReader_destruct(&archive);
    FileList_destruct(&folder);
}
