/*
 * What only the files of the shop menus use: the functions of other areas, the tables, and the pieces that the four shops have in
 * common as inline functions.
 */
#ifndef GAME_MENUS_SHOP_MENU_INTERNAL_H
#define GAME_MENUS_SHOP_MENU_INTERNAL_H

#include "game/menus/shop_menu.h"
#include "game/menus/status_display.h"
#include "screen_layout.h"

/* The part of the state of the player that a shop reads or changes. */
struct PlayerState {
    enum { BOY = 0, GIRL = 1 };
    enum { OWNED = 2 };             /* of a costume or gadget */
    enum { MOST_LIVES = 99 };
    enum { SHELL_BOMB = 1, SHELL_HOMING = 2, SHELL_KINDS = 3 };

    s32 character;
    s32 lives;
    f32 energy;                     /* 0x08: up to 100, 20 for each cookie */
    s32 pad0C[2];
    f32 formEnergy;                 /* 0x14: what a costume uses up */
    f32 formEnergyLimit;            /* 0x18: 100 for each stock, up to 1100 */
    s32 costumes[8];                /* 0x1C */
    s32 noGadget;                   /* 0x3C */
    s32 gadgets[4];                 /* 0x40 */
    s32 slingshot;                  /* 0x50 */
    s32 pad54[12];
    s32 shells[SHELL_KINDS];        /* 0x84: how many of each kind; the first has no limit */
    s32 shellLimits[SHELL_KINDS];   /* 0x90 */
    s32 pad9C[10];
    s32 chips;                      /* 0xC4 */
};

struct ButtonDisplay;
struct NamedValues;
struct Random;
struct TextLabel;
struct StatusValues;
struct FileManager;
struct TextureManager;

/* An archive with layouts and textures. */
struct Archive {
    void *data;
    s32 pad[3];
};

struct UnpackedFile;
extern "C" {
void ArchiveReader_construct(UnpackedFile *, void *data) throw();
void ArchiveReader_destruct(UnpackedFile *) throw();
}

/* A picture of the archive of pictures. */
struct UnpackedFile {
    void *data;

    UnpackedFile(void *packed) { ArchiveReader_construct(this, packed); }
    ~UnpackedFile() { ArchiveReader_destruct(this); }
};

static const f32 FADE_STEP = 0.08f;     /* opacity for each frame: 13 frames */
enum { SHOP_LAYER = 24 };           /* the layer of sprites of the shop */

extern "C" {
/* The number of the language is 4 to 13: probably the European ones. Then "you got it" comes before the name of the thing. */
extern u8 language_isEuropean;
extern s32 D_006499D4;              /* PlayerState::chips by its own address */
extern PlayerState playerStatus;
extern Random gameRandom;
extern MenuPad menuKeys[2];
extern StatusEnergy *D_006A3318;
extern ButtonDisplay *gadgetButtons_instance;
extern ShellDisplay *shellDisplay;
extern ChipCounter *chipCounter;

extern const char *const shopGoods_digitParts[4];       /* "chipNum1" to "chipNum4", thousands first */
extern const char *const shopLottery_kinds[5];          /* "TEXT", "DIRY", "PLOT", "SND", "HINT" */
extern const ShopConsolation shopLottery_consolations[15];
extern const ShopGoods varietyShop_goods[], soundShop_goods[], bookShop_goods[], hobbyShop_goods[];
extern const void *ShopMenu_vtable[], *VarietyShop_vtable[], *SoundShop_vtable[], *BookShop_vtable[], *HobbyShop_vtable[];
extern const void *ShopScreen_vtable[], *ModalScreen_vtable[];

void *_Znwj(u32) throw();
void _ZdlPv(void *) throw();
void free(void *);                             /* free */
s32 sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
char *strncpy(char *, const char *, u32);

simd::Octaword Octaword_fromText(const char *) throw();
void makeName(simd::Octaword *result, const char *) throw() asm("Octaword_fromText");  /* the same, straight to its place */
s32 Random_int(Random *, s32 low, s32 high);
s32 MenuKeys_get(MenuPad *, s32 repeat);
s32 sound_play(const simd::Octaword &);              /* plays a sound */
s32 playSound(const simd::Octaword *name) asm("sound_play");  /* the same */
NamedValues *getGameValues();
void Variables_setNumber(NamedValues *, const simd::Octaword *name, s32 value);
void Reference_set(s32 *handle, s32 value);

/* the state of the player; all of them keep to the limits */
s32 PlayerStatus_addLives(PlayerState *, s32 lives);
void PlayerStatus_raiseCostumeEnergyMax(PlayerState *);                      /* raises formEnergyLimit by 100 */
f32 PlayerStatus_addEnergy(PlayerState *, f32 energy);           /* returns the new energy, as the next one */
f32 PlayerStatus_addCostumeEnergy(PlayerState *, f32 formEnergy);
s32 PlayerStatus_addChips(PlayerState *, s32 chips);
void PlayerStatus_setPellets(PlayerState *, s32 kind, s32 shells); /* sets the number of shells of a kind */
s32 PlayerStatus_hasCostume(PlayerState *);                       /* the player has a costume */

/* the displays of the stage */
StatusValues *statusValues_get();
void StatusValues_setChips(StatusValues *, s32 chips);
void StatusValues_addChips(StatusValues *, s32 change);         /* of the chips */
void StatusValues_setRestPlayer(StatusValues *, s32 change);         /* of the lives */
void StatusValues_setEnergy(StatusValues *, f32 energy);
void StatusValues_setFormEnergy(StatusValues *, s32 atOnce, f32 formEnergy);
void StatusValues_readPlayer(StatusValues *);                     /* takes all values from the state of the player */
void GadgetButtons_fadeTo(ButtonDisplay *, f32 opacity, f32 step);

/* the stock, original file shop */
void ShopStock_construct(ShopStock **);                       /* constructor, destructor */
void ShopStock_destruct(ShopStock **);
s32 ShopStock_getStatus(ShopStock **, const char *kind);      /* ShopStatus of a kind */
s32 ShopStock_takeRandomItem(ShopStock **, const char *kind, ShopItem *result);    /* takes one of a kind by chance */
void ShopPictures_construct(ShopPictures **);                    /* constructor, destructor */
void ShopPictures_destruct(ShopPictures **);
void ShopPictures_update(ShopPictures **);                    /* every frame */
void ShopPictures_request(ShopPictures **, s32 number);        /* begins to load a picture */
void ShopPictures_free(ShopPictures **, s32 number);        /* frees it */
void *ShopPictures_getData(ShopPictures **, s32 number);       /* the picture as a file in memory */
s32 ShopPictures_isLoaded(ShopPictures **, s32 number);         /* it is loaded */

/* explanations */
void StationCommentSlot_construct(ShopExplanation **);                 /* constructor, destructor */
void StationCommentSlot_destruct(ShopExplanation **);
s32 StationCommentSlot_startIfNew(ShopExplanation **, const char *key); /* the text with this key if the player has not seen it yet */
void StationCommentSlot_update(ShopExplanation **);                 /* every frame */
void StationCommentSlot_add(ShopExplanation **, const char *file, const char *key);      /* one more text */
s32 StationCommentSlot_isRunning(ShopExplanation **);                  /* there is one */

/* cameras */
void Camera_construct(StillCamera *, const simd::Octaword *name);
void cameras_add(StillCamera *);
void cameras_remove(StillCamera *);
StillCamera *cameras_getCurrent();                           /* the present one */
void cameras_change(StillCamera *, s32, f32 seconds);
void cameras_changeByName(const simd::Octaword *name, s32, f32 seconds);

/* texts, see parts.h */
s32 text_create(const char *file, const char *key, simd::Octaword style);
s32 addText(const char *file, const char *key, const simd::Octaword *style) asm("text_create");  /* the same, with a copy made by hand */
void TextLabel_setShowsNextPage(TextLabel *, s32 on);                /* shows the sign for the next page */
s32 TextLabel_hasEnded(TextLabel *);                         /* the text has ended, by itself or by a button */
void TextLabel_setStays(TextLabel *, s32 stays);
void TextLabel_setCentred(TextLabel *, s32 isCentred);
void TextLabel_setInstant(TextLabel *, s32 isWholeAtOnce);     /* not letter by letter */
void CTask_kill(TextLabel *);
void text_removeFile(const char *file);                   /* frees a file of texts */
TextLabel *SHandle_h2p(s32 handle);
s32 SHandle_isAlive(s32 handle);                          /* only its lowest byte counts */

/* files, layouts and textures */
FileManager **fileReader();
s32 FileReader_load(FileManager **, const char *path, s32, s32);  /* the data of a file */
s32 FileReader_freeDirectory(FileManager **, const char *path);    /* frees it */
s32 FileReader_getDefaultAllocator(FileManager **);
void PackageReader_construct(Archive *, s32 data);
void PackageReader_destruct(Archive *);
void PackageReader_removeResources(Archive *);                          /* frees the textures of an archive */
s32 ArchiveReader_getTextureData(UnpackedFile *, s32 picture);         /* one picture of it */
TextureManager *getTexDb();
s32 TexDb_add(TextureManager *, const char *name, s32 picture, s32);        /* gives a texture other contents */
void TexDb_remove(TextureManager *, const char *name, s32 picture);            /* takes them back */
void spriteLayers_delete(s32 layer);
void Layout_setFlags(UiLayout *, s32 flags);
void Layout_setPriority(UiLayout *, s32 priority);
void Layout_setTextureFrame(UiLayout *, f32 frame);

void ShopDisplays_addLives(ShopDisplays *self, s32 lives);
void ShopDisplays_addHomingShells(ShopDisplays *self, s32 shells);
void ShopDisplays_addBombs(ShopDisplays *self, s32 shells);
void ShopDisplays_addFormEnergy(ShopDisplays *self, f32 energy);
void ShopDisplays_addChips(ShopDisplays *self, s32 chips);
void ShopDisplays_hideButtons(ShopDisplays *self);
void ShopDisplays_restore(ShopDisplays *self);
void ShopLottery_drawConsolation(ShopLottery *self);

void ShopMenu_construct_base(ShopMenu *self);
void ShopMenu_destruct_base(ShopMenu *self);
void ShopMenu_load(ShopMenu *self, const ShopGoods *goods, s32 count);
void VarietyShop_construct(VarietyShop *self);
void VarietyShop_updateGoods(VarietyShop *self);
void VarietyShop_buy(VarietyShop *self, s32 selected);
void SoundShop_updateGoods(SoundShop *self);
void SoundShop_buy(SoundShop *self, s32 index);
void BookShop_construct(BookShop *self);
void BookShop_updateGoods(BookShop *self);
void BookShop_buy(BookShop *self, s32 index);
void HobbyShop_construct(HobbyShop *self);
void HobbyShop_updateGoods(HobbyShop *self);
void HobbyShop_buy(HobbyShop *self, s32 index);
void shopGoodsPanels_free(ShopGoodsPanel *panels, s32 count);
void shopGoodsPanels_destroyRange(ShopGoodsPanel *first, ShopGoodsPanel *last, s32 tag);

/* ---- Pieces of code that the four shops share, as inline functions --------------------------------------------- */

static const f32 SHOP_ROW_STEP = 3.5999997f;    /* from one of the goods to the next, frames of the animation of its layout */
static const f32 DIM = 0.4f;                    /* the color of the goods that are not chosen */

static inline void removeText(const s32 &text)
{
    if ((u8)SHandle_isAlive(text))
        CTask_kill(SHandle_h2p(text));
}

/* Shows a text of the shop in the first line; it stays until it is removed. `style` takes the
 * copy of the style that is passed on. */
static inline __attribute__((always_inline)) void showText(ShopMenu *self, s32 &text, const char *key, simd::Octaword &style)
{
    style = self->textStyle;
    text = addText("shop_text", key, &style);
    TextLabel_setStays(SHandle_h2p(text), 1);
    PLACE_LABEL(SHandle_h2p(text), self->textPlace);
}

typedef float Vec __attribute__((vector_size(16)));

/* The places of the second and the third line; the first one is at textPlace. */
static inline u128 lineBelow(ShopMenu *self)
{
    Vec place = (Vec)self->textPlace.quad;
    return (u128)__builtin_mips5900_vadd(15, place, self->lineHeight, place);
}

static inline u128 twoLinesBelow(ShopMenu *self)
{
    Vec line = (Vec)self->lineHeight.quad;
    Vec place = (Vec)self->textPlace.quad;
    place = __builtin_mips5900_vadd(15, place, line, place);
    place = __builtin_mips5900_vadd(15, place, line, place);
    return (u128)place;
}

/* matching device: these two are panels.first[selected].status and goods[i], with the offset added to the address in the order of
 * the original. */
static inline s32 chosenStatus(const ShopMenu *self, s32 selected)
{
    const ShopGoodsPanel *panels = self->panels.first;
    s32 offset = selected * sizeof(ShopGoodsPanel);
    return ((const ShopGoodsPanel *)((const u8 *)panels + offset))->status;
}

static inline const ShopGoods *goodsAt(const ShopGoods *goods, s32 offset)
{
    return (const ShopGoods *)((const u8 *)goods + offset);
}

/* What open does after the files are loaded. The first time, the player gets an explanation of the shop; without any chips
 * they are told how to get some. The value `visited` is saved with the game. */
static inline void enterShop(ShopMenu *self, simd::Octaword &name, const char *explanation, const char *visited)
{
    StationCommentSlot_startIfNew(&self->explanation, explanation);
    if (!D_006499D4)
        StationCommentSlot_add(&self->explanation, "area", "c_u10");
    self->step = SHOP_OPENS;
    NamedValues *values = getGameValues();
    makeName(&name, visited);
    Variables_setNumber(values, &name, 1);
}

/* The bits of a number as an integer. */
static inline __attribute__((always_inline)) s32 bitsOf(f32 value)
{
    union { f32 number; s32 bits; } u;
    u.number = value;
    return u.bits;
}

/* Where the camera of the shop stands and what it looks at; both are at the same height. */
static inline __attribute__((always_inline)) void placeCamera(ShopMenu *self, f32 x, f32 height, f32 z, f32 targetX, f32 targetZ)
{
    /* matching device: the registers in which the original makes the two vectors. */
    register s32 y asm("t5") = bitsOf(height);
    register s32 lane asm("t7") = bitsOf(x);
    register s128 xy asm("t3") = m2c_ee_ppacw_bits(y, lane);
    register s32 zero asm("t4") = 0;
    lane = bitsOf(z);
    register s128 zw asm("t6") = m2c_ee_ppacw_bits(zero, lane);
    lane = bitsOf(targetX);
    register s128 targetXY asm("t5") = m2c_ee_ppacw_bits(y, lane);
    lane = bitsOf(targetZ);
    register s128 targetZW asm("t7") = m2c_ee_ppacw_bits(zero, lane);
    s128 position = m2c_ee_ppacw(zw, xy);
    s128 target = m2c_ee_ppacw(targetZW, targetXY);
    self->cameraTarget = (u128)target;
    self->cameraPosition = (u128)position;
}

/* Moves the view to the camera of the shop, in 0.8 seconds. */
static inline void turnCamera(ShopMenu *self, simd::Octaword &name)
{
    StillCamera *camera = (StillCamera *)_Znwj(sizeof(StillCamera));
    makeName(&name, "shop_camera");
    Camera_construct(camera, &name);
    self->camera = camera;
    camera->position = self->cameraPosition;
    camera->target = self->cameraTarget;
    cameras_add(camera);
    self->stageCamera = cameras_getCurrent()->name;
    cameras_change(self->camera, 0, 0.8f);
}

/* matching device: the empty statement keeps the call before it from becoming a jump. In the original the last call was that of
 * the destructor of the base class or of a member, which GCC never turns into a jump. */
static inline void endWithCall()
{
    asm("");
}

/* Goes back to the camera of the stage. */
static inline void leaveShop(ShopMenu *self)
{
    cameras_changeByName(&self->stageCamera, 0, 0.8f);
    cameras_remove(self->camera);
    ShopMenu_destruct_base(self);
}
}

#endif
