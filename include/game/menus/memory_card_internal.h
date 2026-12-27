#ifndef GAME_MENUS_MEMORY_CARD_INTERNAL_H
#define GAME_MENUS_MEMORY_CARD_INTERNAL_H

/*
 * What src/game/menus/memory_card.cpp and the small files in src/game/menus/memory_card/ share, and nobody else needs: the
 * functions of the menu, and those of other original files that it calls.
 */
#include "game/menus/memory_card.h"
#include "game/menus/player_status.h"
#include "game/menus/publisher_logo.h"
#include "game/menus/query_window.h"
#include "m2c_ee_packed.h"

typedef float Floats __attribute__((vector_size(16)));

/* A name that is known when the game is compiled, and a copy of it that a function can hand on. */
union Name32 {
    char text[32];
    simd::Octaword name;
};

struct NameCopy {
    /* matching device: a union, which gives the order of the stores. */
    union {
        u128 letters;
        char first;
    } half[2];

    NameCopy(const Name32 &name)
    {
        const u128 *from = (const u128 *)&name;
        half[0].letters = from[0];
        half[1].letters = from[1];
    }
    NameCopy(const NameCopy &name)
    {
        const u128 *from = (const u128 *)&name;
        half[0].letters = from[0];
        half[1].letters = from[1];
    }
};

/* A picture of the part "stageName" and the stage it is for. */
struct StageFrame {
    s32 frame;
    const char *stage;
};

struct StageInfo {
    u8 pad00[0x20];
    s32 scene;                      /* 0x20: the name of the scene, for createStageStartScene */
};

struct NamedValues;                 /* parts.h */
struct StatusEnergy;                /* status_energy.h */
struct GadgetButtons;               /* gadget_buttons.h */
struct FileManager;

extern "C" {
extern s32 memoryCard_lastSlot;
extern StatusMarshaler *memoryCard_loadedGame;
extern const StageFrame memoryCard_stageFrames[32];
extern const char *memoryCard_slotParts[SAVE_SLOTS];
extern const char *memoryCard_methodParts[MethodSelect::METHODS];
extern const char *memoryCard_methodMotions[MethodSelect::METHODS];
extern bool memoryCard_loadedInStage, memoryCard_savedInStage, memoryCard_loadedInQuery, memoryCard_savedInQuery;
extern bool memoryCard_savedInTitle, memoryCard_loadedAtStart, memoryCard_savedAtStart;
extern const void *MemoryCardMenu_vtable[], *SaveQueryScene_vtable[], *MemoryCardCheckScene_vtable[];
extern const void *Scene_vtable[];        /* the table of GameScene */
extern const void *ModalScreen_vtable[];        /* the table of ModalScreen */

extern f32 game_pictureRate, game_pictureTime;
extern PlayerStatus playerStatus;
extern MenuPad menuKeys[2];
extern u8 D_00647930;                   /* not 0: the card is not checked at the start */
extern StatusEnergy *D_006A3318;
extern GadgetButtons *gadgetButtons_instance; /* two displays of the stage, which fade out while the menu is open */
extern CardJob D_00771530;
extern s8 D_0072C798;                   /* D_00771530 is made */

void *_Znwj(u32);
void _ZdlPv(void *);
s32 snprintf(char *, u32, const char *, ...);
s32 strcmp(const char *, const char *);
s32 strncmp(const char *, const char *, u32);
char *strcpy(char *, const char *);
void *memcpy(void *, const void *, u32);
void *memset(void *, s32, u32);
u32 crc32(const void *, s32);

/* memory: pools with a name, and blocks with a name and the function that wants them */
void MemoryManager_pushGroup(const char *pool);
void MemoryManager_popGroup();
void *MemoryManager_allocate(s32 size, const char *name, const char *function);
void MemoryManager_free(void *);

/* scenes */
GameScene *createStageStartScene(s32 name, s32);
s32 simd_matchesPattern(u128 name, u128 start); /* is it the same, but for the zeros in `start`? */
StageInfo *findStage(const simd::Octaword *stage);
void spriteLayers_draw();                   /* draws all layers of sprites */
void stageCommand_restartGame();                   /* asks the stage to end: "breakGame", "restart" */
s32 gameProgress_isSurvival();                    /* is this a game in survival mode? */
void StatusMarshaler_construct(StatusMarshaler *, const void *data, s32 size); /* its constructor: copies the packed state */

/* the state of the game and its named values */
s32 PlayerStatus_write(PlayerStatus *, u8 *to);          /* writes it; returns the number of bytes */
s32 PlayerStatus_read(PlayerStatus *, const u8 *from);  /* reads it; returns the number of bytes */
NamedValues *getGlobalValues();
NamedValues *getGameValues();
void Variables_clear(NamedValues *);                  /* clears the table */
s32 Variables_write(NamedValues *, u8 *to);           /* as the two above */
s32 Variables_read(NamedValues *, const u8 *from);
s32 Variables_getNumber(NamedValues *, const simd::Octaword &);
void Variables_setNumber(NamedValues *, const simd::Octaword &, s32);
void Variables_getText(simd::Octaword *result, NamedValues *, const simd::Octaword &);
void Octaword_fromText(simd::Octaword *, const char *);
s32 stage_countCaughtMonkeys(const simd::Octaword &stage, s32);      /* how many of its monkeys are caught */

/* gzip */
void GZDeflator_construct(GZDeflator *, const void *from, s32 size, s32 level);
void GZDeflator_destruct(GZDeflator *);
s32 gzinf_getUnpackedSize(const u8 *packed);                /* the unpacked size */
void gzinf_unpack(const void *packed, s32 size, u8 *to, s32 room);

/* the card, see CardJob */
void MemoryCard_construct(CardJob *);                      /* constructor */
void MemoryCard_forgetCard(CardJob *);                      /* forgets the card, so that it is looked at again */
s32 MemoryCard_update(CardJob *);
void MemoryCard_setFolder(CardJob *, const char *folder);
s32 MemoryCard_format(CardJob *);
s32 MemoryCard_read(CardJob *, const char *, void *, s32);
s32 MemoryCard_write(CardJob *, const char *, void *, s32);
s32 MemoryCard_makeFolder(CardJob *, const char *);
s32 MemoryCard_remove(CardJob *, const char *);
s32 MemoryCard_list(CardJob *, const char *, s32, s32, CardFile *);

/* layouts, see NamedLayout */
void NamedLayout_construct(NamedLayout *);                  /* constructor */
void NamedLayout_visitParts(NamedLayout *);                  /* does nothing */
void Layout_clear(NamedLayout *);
f32 simd_getY(s128);                            /* y of a vector */

/* texts */
void TextMessage_construct(TextMessage *);                  /* constructor */
void TextMessage_destruct(TextMessage *);                  /* destructor */
void TextMessage_setStyle(TextMessage *, const char *style);
void TextMessage_showKey(TextMessage *, const char *file, const char *key); /* shows a text of a file */
void TextMessage_showText(TextMessage *, const simd::Octaword &text);              /* shows this text */
void TextMessage_remove(TextMessage *);                  /* removes the text */
void TextMessage_setPaged(TextMessage *, s32 waitsForButton);
s32 TextLabel_hasEnded(s32 label);                       /* has the player read it? */
void TextLabel_setStays(s32 label, s32);
void TextLabel_setScale(s32 label, s128 scale);
s32 SHandle_h2p(s32 handle);
s32 SHandle_isAlive(s32 handle);

/* the pointer, see parts.h */
void MenuPointer_construct(Pointer *);
void MenuPointer_destruct(Pointer *);
#ifdef VERSION_SCPS_15096
void MenuPointer_load(Pointer *, s32);
#else
void MenuPointer_load(Pointer *, s32, const char *, const char *);
#endif
void MenuPointer_unload(Pointer *);
void MenuPointer_show(Pointer *, s32);
void MenuPointer_moveTo(Pointer *, f32, f32, f32);
void MenuPointer_fadeTo(Pointer *, f32, f32);
s32 MenuPointer_update(Pointer *);
void MenuPointer_draw(Pointer *);
void YesNoAnswers_construct(s32 *);
void YesNoAnswers_destruct(s32 *);

/* files: archives (.pck) and what is in them */
struct FileHandle {
    u8 pad[16];
};
struct Archive {
    u8 pad[16];
};
struct ArchiveSearch {
    s32 pad00;
    s32 index;
    s32 pad08[2];
};
struct ArchiveEntry {
    const char *name;
    s32 pad04;
    void *data;
    s32 size;
};
FileManager **fileReader();
s32 FileReader_load(FileManager **, const char *path, s32, s32);  /* loads a file; returns a handle */
void FileReader_free(FileManager **, const char *path);           /* frees it */
s32 FileReader_listDirectory(FileManager **, FileHandle *, const char *folder, const char *extension);
s32 FileReader_getDefaultAllocator(FileManager **);
void stageFiles_endPreload();
void FileList_construct(FileHandle *);
void FileList_destruct(FileHandle *);
s32 FileList_findData(FileHandle *, const char *name);
void PackageSection_construct(ArchiveSearch *);
void PackageSection_destruct(ArchiveSearch *);
s32 PackageSection_getCount(ArchiveSearch *);                             /* how many were found */
ArchiveEntry *PackageSection_getEntry(ArchiveSearch *, s32);
void PackageReader_construct(Archive *, s32 handle);
void PackageReader_destruct(Archive *);
void PackageReader_getSection(Archive *, const char *extension, ArchiveSearch *);
void PackageReader_addResources(Archive *);                                  /* gives the textures in it to the library */
void PackageReader_removeResources(Archive *);                                  /* takes them back */

/* pictures, sounds, input */
s32 spriteLayers_exists(s32 layer);                                   /* does this layer exist? */
void spriteLayers_create(s32 layer, s32 textures, s32 sprites);
void spriteLayers_delete(s32 layer);
void StatusEnergy_fadeTo(StatusEnergy *, f32 opacity, f32 step);
void GadgetButtons_fadeTo(GadgetButtons *, f32 opacity, f32 step);
void screenFade_fromBlack(f32 seconds);
void drawTextureByName(NameCopy texture, s32 x, s32 y, u32 color, s32, s32 priority, s32); /* a picture over the whole screen */
void drawRectangle(s32 x, s32 y, s32 width, s32 height, u32 color, s32, s32 priority); /* a rectangle; 16 = one pixel */
s32 sound_play(NameCopy sound);
s32 MenuKeys_get(MenuPad *, s32 repeat);
}

#define UI_FOLDER "etc/memorycard"
#define MESSAGES "monitor"              /* the file with the texts mc_... */

enum { MAX_CARD_FILES = 10 };

/* ---- The functions of the menu ------------------------------------------------------------------------------------------ */

extern "C" {
void dataSelect_showNumber(DataSelect *self, NamedLayout *layout, const char *format, s32 digits, s32 number);
void SaveQueryScene_destruct(SaveQueryScene *self);
void MemoryCardMenu_open(MemoryCardMenu *self);
void MemoryCardMenu_close(MemoryCardMenu *self);
void McAccess_initialize(McAccess *self);
void McAccess_update(McAccess *self);
void McAccess_close(McAccess *self);
void McAccess_readAtStart(McAccess *self);
void McAccess_readForMenu(McAccess *self);
void McAccess_applyUnlocks(McAccess *self);
s32 McAccess_firstSlot(McAccess *self);
u8 McAccess_decodeData(McAccess *self, s32 slot);
void McAccess_markMissing(McAccess *self);
s32 SaveData_fill(SaveData *save, const void *data, s32 size);
void memoryCard_unlockModes(McAccess *self);
void MethodSelect_open(MethodSelect *self, Pointer *pointer, NamedLayout *layout, s32 canReturn, u8 canSave, u8 canLoad);
void MethodSelect_update(MethodSelect *self);
void MethodSelect_refresh(MethodSelect *self, u8 isNew);
void MethodSelect_setEnabled(MethodSelect *self, u8 enabled);
void DataSelect_open(DataSelect *self, McAccess *card, Pointer *pointer, NamedLayout *base, NamedLayout *main,
                     NamedLayout *survival);
void DataSelect_update(DataSelect *self);
void DataSelect_updatePlayInfo(DataSelect *self);
void DataSelect_animateSlots(DataSelect *self);
void DataSelect_setEnabled(DataSelect *self, s32 enabled);
void SavePrompt_open(SavePrompt *self, Pointer *pointer, NamedLayout *layout, s32 question);
void SavePrompt_update(SavePrompt *self);
}

/* matching device: the slots are walked with the object as the base of the address. */
#define SLOT(i, field) \
    (*(__typeof__(self->slots[0].field) *)((u8 *)self->slots + (i) * sizeof(McAccess::Slot) + \
        (u32)&((McAccess::Slot *)0)->field))

static inline CardJob *cardJob()
{
    if (!D_0072C798) {
        MemoryCard_construct(&D_00771530);
        D_0072C798 = 1;
    }
    return &D_00771530;
}

/* The part of the layout "ui_memcard_base" for a slot, "mem1" to "mem6", or for a method, "ret", "save" and "load". */
static inline const char *slotPart(s32 slot)
{
    const char *part = memoryCard_slotParts[slot];
    return part;
}

static inline const char *methodPart(s32 method)
{
    const char *part = memoryCard_methodParts[method];
    return part;
}

/* x of a vector. */
static inline f32 getX(const s128 &v)
{
    f32 x;
    /* matching device: take the low word as it is. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* Moves the pointer to the middle of a part of a layout. */
static inline void pointAt(Pointer *&pointer, NamedLayout *&layout, const char *part, f32 speed)
{
    s128 place = NamedLayout_getCorner(layout, part, 4);
    f32 y = simd_getY(place);
    MenuPointer_moveTo(pointer, getX(place), y, speed);
}

/* Hides the face and what is in a slot, and darkens the parts "w...", as long as none is chosen. */
static inline void hideContents(MemoryCardMenu *self)
{
    self->slots.base->hiddenParts = 0;
    NamedLayout_hidePart(self->slots.base, "face");
    NamedLayout_setColorsLike(self->slots.base, "w", 0.5f, 0.5f, 0.5f);
    self->slots.main->isShown = false;
    self->slots.survival->isShown = false;
    TextMessage_remove(&self->slots.playerName);
}

#endif
