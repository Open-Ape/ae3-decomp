/*
 * The animated layouts of a menu: up to 32, each reached by a number. include/game/screen/layout_set.h explains the slots.
 */
#include "game/screen/layout_set.h"

/* A file of an archive, and the entries of one of its lists. */
struct FileChunks {
    u8 unknown_00[0x10];
};

struct ArchiveReader {
    void *contents;
    u8 unknown_04[12];
};

struct ArchiveEntry {
    const char *name;
    s32 unknown_04;
    LayoutFile *file;
    s32 unknown_0C;
};

struct ArchiveList {
    ArchiveEntry *entries;
    s32 index;
    u8 unknown_08[8];
};

extern "C" {
s32 strcmp(const char *, const char *);
void _ZdlPv(void *);

/* files that were loaded in one piece */
void *fileReader();                                          /* the owner of the files */
s32 FileReader_listDirectory(void *files, FileChunks *result, const char *folder, const char *kind); /* loads a folder */
void FileList_construct(FileChunks *self);                           /* constructor */
void FileList_destruct(FileChunks *self);                           /* destructor */
const void *FileList_findData(FileChunks *self, const char *name);  /* contents of a file */

/* the lists in such a file */
void PackageReader_construct(ArchiveReader *self, const void *contents);  /* constructor */
void PackageReader_destruct(ArchiveReader *self);                        /* destructor */
void PackageReader_getSection(ArchiveReader *self, const char *kind, ArchiveList *result);
void PackageSection_construct(ArchiveList *self);                          /* constructor */
void PackageSection_destruct(ArchiveList *self);                          /* destructor */
s32 PackageSection_getCount(ArchiveList *self);                           /* number of entries */
ArchiveEntry *PackageSection_getEntry(ArchiveList *self, s32 index);

/* a layout */
void Layout_setFile(Layout *self, const LayoutFile *file);       /* makes the pictures */
void Layout_clear(Layout *self);                               /* deletes them */
void Layout_createSprites(Layout *self, s32 layer);                    /* makes a sprite for each picture */
void Layout_clearFlags(Layout *self, s32 flags);                    /* takes away bits of all pictures (PictureFlag) */
s32 Layout_findPictureOrFirst(Layout *self, const char *picture);           /* the number of a picture; 0 if there is none of that name */
void *Layout_getSprite(Layout *self, s32 picture);                 /* its sprite */
void Layout_setOpacity(Layout *self, f32 opacity, u8 relative);
void Layout_setPictureOpacity(Layout *self, s32 picture, u8 relative, f32 opacity);
void Layout_setColor(Layout *self, f32 red, f32 green, f32 blue);
void Layout_setPictureColor(Layout *self, s32 picture, u8 fractions, f32 red, f32 green, f32 blue);
}

/* The values of one slot, seen from its first one: the lists lie behind each other in LayoutSlots. */
struct LayoutSlot {
    Layout *layout;
    u8 pad004[0x180 - 0x004];
    s32 picture;                    /* 0x180 */
};

/* matching device: the distance is added before the address of the lists. */
static inline LayoutSlot *slotOf(LayoutSlots *slots, s32 slot)
{
    return (LayoutSlot *)((u32)slot * 4 + (u32)slots);
}

LayoutSet::LayoutSet()
{
    /* matching device: a loop with goto; an ordinary one would count with a pointer. */
    s32 i = 0;
next:
    void **place = (void **)((u32)this + i * 4);
    i++;
    place[1] = 0;       /* slots.layouts[i] */
    if (i < LAYOUT_SLOT_COUNT)
        goto next;
    paused = 0;
}

LayoutSet::~LayoutSet()
{
    GameLayoutSet_clear(this);
}

static inline bool isAtEnd(const ArchiveList &list, s32 count)
{
    return list.index >= count;
}

extern "C" {

void GameLayoutSet_load(LayoutSet *self, s32 slot, s32 layer, const char *folder, const char *file, const char *name)
{
    ArchiveReader reader;
    ArchiveList list;
    FileChunks archive;
    void *files = fileReader();
    FileList_construct(&archive);
    FileReader_listDirectory(files, &archive, folder, "pck");
    PackageReader_construct(&reader, FileList_findData(&archive, file));
    const char *kind = "uis";
    PackageSection_construct(&list);
    list.index = 0;
    PackageReader_getSection(&reader, kind, &list);
    for (; !isAtEnd(list, PackageSection_getCount(&list)); list.index++) {
        if (strcmp(PackageSection_getEntry(&list, list.index)->name, name) == 0) {
            LayoutSlots *slots = &self->slots;
            if (slots->layouts[slot] && slots->pictures[slot] == WHOLE_LAYOUT)
                GameLayoutSet_remove(self, slot);
            Layout *layout = new Layout;
            slots->layouts[slot] = layout;
            Layout_setFile(layout, PackageSection_getEntry(&list, list.index)->file);
            Layout_createSprites(layout, layer);
            Layout_clearFlags(slots->layouts[slot], PICTURE_SHOWN);
            slots->modes[slot] = LAYOUT_STILL;
            slots->tracks[slot] = TRACK_PLACE | TRACK_TEXTURE | TRACK_SIZE | TRACK_OPACITY;
            slots->pictures[slot] = WHOLE_LAYOUT;
            slots->steps[slot] = 1.0f;
            slots->ends[slot] = slots->layouts[slot]->file->length - 1.0f;
            slots->starts[slot] = 0;
            slots->times[slot] = 0;
            slots->offsetX[slot] = 0;
            slots->offsetY[slot] = 0;
        }
    }
    PackageSection_destruct(&list);
    PackageReader_destruct(&reader);
    FileList_destruct(&archive);
}

/* GameLayoutSet_takePicture is in src/game/screen/layout_set/own_constant/GameLayoutSet_takePicture.cpp. */

void GameLayoutSet_clear(LayoutSet *self)
{
    for (s32 i = 0; i < LAYOUT_SLOT_COUNT; i++)
        GameLayoutSet_remove(self, i);
}

/* If the slot owns its layout, the layout is deleted and all slots that share it are freed as well. */
void GameLayoutSet_remove(LayoutSet *self, s32 slot)
{
    if (slotOf(&self->slots, slot)->layout && slotOf(&self->slots, slot)->picture == WHOLE_LAYOUT) {
        LayoutSlots *slots = &self->slots;
        for (s32 i = 0; i < LAYOUT_SLOT_COUNT; i++) {
            if (slot != i && slots->layouts[i] == slotOf(&self->slots, slot)->layout)
                slots->layouts[i] = 0;
        }
        Layout_clear(slotOf(&self->slots, slot)->layout);
        Layout *layout = slotOf(&self->slots, slot)->layout;
        if (layout) {
            Layout_clear(layout);
            _ZdlPv(layout);
        }
        slotOf(&self->slots, slot)->layout = 0;
    } else {
        slotOf(&self->slots, slot)->picture = WHOLE_LAYOUT;
        slotOf(&self->slots, slot)->layout = 0;
    }
}

/* GameLayoutSet_getSprite is in src/game/screen/layout_set/no_schedule/GameLayoutSet_getSprite.cpp. */

void GameLayoutSet_setOpacity(LayoutSet *self, s32 slot, const char *picture, f32 opacity)
{
    LayoutSlot *entry = slotOf(&self->slots, slot);
    if (!entry->layout)
        return;
    s32 number = entry->picture;
    if (number == WHOLE_LAYOUT) {
        if (picture) {
            Layout_setPictureOpacity(entry->layout, Layout_findPictureOrFirst(entry->layout, picture), false, opacity);
            return;
        } else {
            Layout_setOpacity(entry->layout, opacity, false);
            return;
        }
    }
    Layout_setPictureOpacity(entry->layout, number, false, opacity);
}

void GameLayoutSet_setColor(LayoutSet *self, s32 slot, const char *picture, f32 red, f32 green, f32 blue)
{
    LayoutSlot *entry = slotOf(&self->slots, slot);
    if (!entry->layout)
        return;
    s32 number = entry->picture;
    if (number == WHOLE_LAYOUT) {
        if (picture) {
            Layout_setPictureColor(entry->layout, Layout_findPictureOrFirst(entry->layout, picture), true, red, green, blue);
            return;
        } else {
            Layout_setColor(entry->layout, red, green, blue);
            return;
        }
    }
    Layout_setPictureColor(entry->layout, number, true, red, green, blue);
}

/* GameLayoutSet_update is in src/game/screen/layout_set/GameLayoutSet_update.cpp. */

/* Nobody calls it. */
void GameLayoutSet_doNothing()
{
}

}
