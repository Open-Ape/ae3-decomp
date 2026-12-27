#ifndef GAME_MENUS_GALLERY_INTERNAL_H
#define GAME_MENUS_GALLERY_INTERNAL_H

/*
 * What only the sources of the gallery share: the functions of other files that they call, and small helpers. The classes
 * are in include/game/menus/gallery.h.
 */

#include "game/menus/edition.h"
#include "game/menus/gallery.h"
#include "demo_disc.h"
#include "m2c_ee_packed.h"
#include "screen_layout.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* The rows are the directions of X, Y and Z and the position. */
struct Matrix {
    s128 row[4];
};

/* ---- Classes of other files, as far as they are used here ------------------------------------------------------------ */

struct FileManager;                 /* loads files and keeps them until they are freed */

/* A file of which only some pages are in memory. */
struct PagedFile {
    u8 pad00[0x14];
    s32 unknown_14, unknown_18;     /* numbers from its head, for FileReader_setChunkSize */
};

struct PictureFile {
    void *data;
};

struct TextureTable;

/* A model in a scene of its own, or a car. */
struct StageModel {
    u8 pad00[0x30];
    bool isVisible;                 /* 0x30 */
    u8 pad31[0xFC - 0x31];
    void *motion;                   /* 0xFC */
};

struct ModelScene;
struct ModelScenes;
struct View;

struct Camera {
    simd::Octaword name;            /* 0x10 */
    u128 position, target;          /* 0x30 */
    u8 pad50[0xA0 - 0x50];

    virtual ~Camera();
    virtual void unknown_08();
    virtual void unknown_0C();
    virtual void update();          /* 0x10 */
};

/* A camera that shows one object of the gallery. */
struct ItemCamera : Camera {
    u128 fixedPosition;             /* 0xA0: update copies the two to the camera */
    u128 fixedTarget;               /* 0xB0 */
};

/* sizeof is 0xC0. */

/* The part of an object of the stage that the gallery talks to; query gives it for the name "galleryItemIF". */
struct GalleryItemIF {
    virtual ~GalleryItemIF();
    virtual void setChosen(bool isChosen);  /* 0x08 */
    virtual void getMatrix(u128 *matrix);   /* 0x0C */
};

/* An object of the stage; see include/game/entity.h, which cannot be included together with the headers of the menus. */
struct RoomObject {
    virtual ~RoomObject();
    virtual void *query(u128 part);                     /* 0x08 */
    virtual bool getMatrix(u128 point, Matrix *matrix); /* 0x0C */
};

extern "C" {

/* ---- Data ------------------------------------------------------------------------------------------------------------ */

extern PlayerStatus playerStatus;
extern MenuPad menuKeys[2];
extern s32 language_current;              /* Edition */
extern u8 language_isEuropean;               /* the disc is the European one */
extern s32 D_006499AC;              /* number of the car */
extern s32 D_006499C0;              /* number of the song of the genie */
extern f32 game_pictureTime;              /* seconds for one frame */
extern View *D_0064943C;            /* what the player sees */
extern void **renderContexts;           /* the parts of the drawing system */
extern void *D_006981A8;            /* the settings of the sound */
extern void *D_006981D8;            /* loads the music */
extern void *D_006A3318;            /* StatusEnergy */
extern void *gadgetButtons_instance;

extern const GalleryEntry galleryEntries_theater[3];
extern const GalleryEntry galleryEntries_games[3];
extern const GalleryEntry galleryEntries_exhibits[9];
extern const GalleryMovie galleryMovies[30];
extern const TutorialEntry tutorialEntries[TutorialMenu::ENTRIES];
extern s32 galleryMovies_lastIndex;
extern const char *gallery_layoutFiles[4];
extern const char *gallery_minigames[3];
extern const char *gameMonitor_textures[3];
extern const char *galleryQuestions[4];     /* names of the texts, by QuestionPanel::Question */
extern const char *gallery_titles[31];      /* names of the names of all objects and trainings */
#ifdef VERSION_SCPS_15096
extern const s8 hint_pages[20];     /* read-only, so that the load may move ahead of the stores before it */
#else
extern s8 hint_pages[20], hint_pagesWestern[20]; /* how many pages the text of a hint has */
#endif
extern const SongEntry songEntries[SongPanel::SONGS];
extern const CarEntry carEntries[CarPanel::CARS];
extern const u128 NAME_galleryItemIF;
extern const simd::Octaword NAME_mpegdemo;              /* "mpegdemo_" */
extern const simd::Octaword NAME_strdemo;               /* "strdemo_" */
extern const simd::Octaword NAME_entryScene_station;    /* "travel_a" */
extern const simd::Octaword NAME_bookScene_room;        /* "player_gallery" */
extern const simd::Octaword NAME_bookScene_station;     /* "travel_a" */

extern const void *GalleryViewer_vtable[], *TextViewer_vtable[], *PictureViewer_vtable[], *HintViewer_vtable[],
    *MusicViewer_vtable[];
extern const void *GalleryPanel_vtable[], *PuzzlePanel_vtable[], *QuestionPanel_vtable[], *SongPanel_vtable[],
    *CarPanel_vtable[];
extern const void *GalleryMenu_vtable[], *TheaterMenu_vtable[], *GameMenu_vtable[], *ExhibitMenu_vtable[],
    *TutorialMenu_vtable[], *EntryMenu_vtable[];
extern const void *ItemCamera_vtable[], *GalleryLauncher_vtable[], *EntryScene_vtable[], *BookScene_vtable[];
extern const void *ModalScreen_vtable[];    /* the table of ModalScreen */
extern const void *Scene_vtable[];    /* the table of GameScene */

/* ---- Functions of other files ---------------------------------------------------------------------------------------- */

void *_Znwj(u32 size);
void _ZdlPv(void *);

/* Octaword_fromText under two names, for the two ways to take its result: the caller of such a function gives the place for it
 * as the first argument. */
void setName(simd::Octaword *, const char *text) asm("Octaword_fromText");
simd::Octaword makeName(const char *text) asm("Octaword_fromText");

s32 MenuKeys_get(MenuPad *, s32 repeat);           /* what the player asks for (MenuInput) */
s32 sound_play(const simd::Octaword &name);      /* plays a sound */

/* texts on the screen, by handle */
s32 text_create(const char *file, const char *key, const simd::Octaword *style); /* makes one, returns its handle */
s32 SHandle_isAlive(s32 handle);                      /* does it still exist: a truth value in the low byte */
void *SHandle_h2p(s32 handle);
void CTask_kill(void *text);                     /* removes it */
void TextLabel_setCentred(void *text, s32 isCentred);
void TextLabel_setStays(void *text, s32 stays);
void TextLabel_setScale(void *text, s128 scale);
void TextLabel_setShowsNextPage(void *text, s32);
u8 TextLabel_mute(void *text);
void TextLabel_ignoreButtons(void *text);

/* files */
FileManager *fileReader();
s32 FileReader_getDefaultAllocator(FileManager *);                   /* the heap that is in use (probably) */
void FileReader_endPreload(FileManager *);
void *FileReader_load(FileManager *, const char *path, s32 heap, s32);   /* loads a file */
void FileReader_free(FileManager *, const char *path);                   /* frees it */
void FileReader_preload(FileManager *, const char *path);                   /* asks for it: it is loaded in the background */
s32 FileReader_openChunkFile(FileManager *, const char *path, s32 heap, s32, s32, s32); /* opens a file of pages, returns its number */
void FileReader_closeChunkFile(FileManager *, s32 file);                           /* closes it */
void FileReader_requestChunk(FileManager *, s32 file, s32 page);                 /* asks for a page */
void FileReader_releaseChunk(FileManager *, s32 file, s32 page);                 /* frees a page */
void *FileReader_getChunk(FileManager *, s32 file, s32 page);                /* the page, or null while it is not there */
void FileReader_updateChunkFiles(FileManager *, s32);
PagedFile *FileReader_getChunkFileHead(FileManager *, s32 file);
void FileReader_setChunkSize(FileManager *, s32 file, s32, s32, s32);

/* pictures and textures */
void ArchiveReader_construct(PictureFile *, void *data);      /* constructor */
void ArchiveReader_destruct(PictureFile *);                  /* destructor */
s32 ArchiveReader_getTextureData(PictureFile *, s32 index);        /* one of its pictures */
TextureTable *getTexDb();
s32 TexDb_add(TextureTable *, const char *name, s32 picture, s32);  /* puts a picture in the place of a texture */
void TexDb_remove(TextureTable *, const char *name, s32 picture);      /* takes it away again */

/* parts of layouts, see parts.h */
void Layout_visitPictures(UiLayout *);
void Layout_setFlags(UiLayout *, s32 flags);
void Layout_setPictureFlags(UiLayout *, s32 part, s32 flags);
void Layout_clearPictureFlags(UiLayout *, s32 part, s32 flags);
void Layout_setPictureColor(UiLayout *, s32 part, u8, f32 red, f32 green, f32 blue);
void Layout_setPriority(UiLayout *, s32 priority);
s32 Layout_findPicture(UiLayout *, const char *name);
s32 Layout_findPictureOrFirst(UiLayout *, const char *name);
void Layout_setOffset(UiLayout *, f32 x, f32 y);
u128 Layout_getPicturePoint(UiLayout *, s32 part, s32 corner);
void Layout_setPicturePlaceFrame(UiLayout *, s32 part, f32 time);
void Layout_setPictureScaleFrame(UiLayout *, s32 part, f32 time, f32, f32);
void Layout_setPictureScale(UiLayout *, s32 part, f32 scaleX, f32 scaleY);

/* the picture as a whole: it fades to black or white and back */
s32 screenFade_isBusy();                                /* is it still changing */
void screenFade_toBlack(f32 seconds);                    /* out */
void screenFade_fromBlack(f32 seconds);                    /* in */
void screenFade_toWhite(f32 seconds);                    /* to white */
void screenFade_fromLast(f32 seconds);                    /* and back */

/* music and sounds */
void music_fadeTo(f32 volume, f32 seconds);        /* fades the music of the stage */
void music_prepare(const simd::Octaword *stage, s32 plays); /* prepares its music */
void music_endAll();
s32 SoundStream_open(const char *name);                /* opens a stream, returns its number */
void SoundStream_close(s32 stream);                     /* stops it */
void SoundStream_play(s32 stream);                     /* starts it */
s32 SoundStream_setLoop(s32 stream, s32 loops);
void SoundStream_setVolume(s32 stream, s32 percent);        /* its volume */
s32 bgm_load(const simd::Octaword *name, s32); /* loads music of a stage, returns its handle */
void bgm_unload(s32 music);
void bgm_play(s32 music);                      /* starts it */
void bgm_stop(s32 music, s32);                 /* stops it */
void bgm_kill(s32 music);                      /* frees it */
void costumeBgm_forgetName();
void costumeBgm_unload();
f32 SoundConfig_getMusicVolume(void *settings, f32);             /* the volume that the player has set */
s32 SoundBdLoader_requestMusic(void *, const char *name);
s32 SoundBdLoader_isRequestDone(void *, s32 request);
void genieSongs_select(s32 song);                       /* the genie takes the song */

/* models and what shows them */
ModelScenes *getSceneManager();
ModelScene *SceneManager_create(ModelScenes *, const simd::Octaword *name);  /* makes a scene */
ModelScene *SceneManager_getFirst(ModelScenes *);
void SceneManager_remove(ModelScenes *, const simd::Octaword *name);         /* removes it */
void SceneManager_draw(ModelScenes *);                                     /* draws all */
void Scene_addDefaultLights(ModelScene *);
StageModel *Scene_createModel(ModelScene *, const simd::Octaword *name, const Matrix *, s32);
StageModel *Scene_findModel(ModelScene *, const simd::Octaword &name);   /* finds a model */
StageModel *screenModels_create(const simd::Octaword *name, const Matrix *); /* makes a model outside of the scenes */
void screenModels_deleteAll();                                                  /* removes all of these */
void Model_setMatrix(StageModel *, const Matrix *);
void Model_setTint(StageModel *, s128 color, f32 opacity);
u8 Model_replaceTexture(StageModel *, const simd::Octaword &texture, const simd::Octaword &other); /* changes a texture */
void Model_restoreTextures(StageModel *);                                      /* back to its own textures */
void Animator_setMotionByName(void *motion, const simd::Octaword *name);          /* plays a motion */
void Animator_advance(void *motion, s32, s32, f32 seconds);
void SceneCamera_setSize(View *, s32 width, s32 height);
void SceneCamera_setAngle(View *, f32);
void SceneCamera_lookAt(View *, s128 position, s128 direction, s128 up, f32);
void SceneCamera_update(View *);
void SceneCamera_setWide(View *, s32);
s128 SceneCamera_toScreen(View *, s128 position);          /* where a place of the stage is on the screen, -1 to 1 */

/* cameras and objects of the stage */
void Camera_construct_base(Camera *, const simd::Octaword &name);   /* constructor */
void Camera_destruct_base(Camera *);                               /* destructor */
void cameras_add(Camera *);                               /* adds it to the cameras of the stage */
void cameras_remove(Camera *);                               /* removes and deletes it */
Camera *cameras_getCurrent();                                    /* the present one */
Camera *cameras_find(const simd::Octaword *name);
void cameras_changeByName(const simd::Octaword &name, s32, f32 seconds); /* flies to it */
RoomObject *entities_find(const simd::Octaword &name);
RoomObject *entities_findByName(const simd::Octaword *name);

/* matrices */
void Matrix_construct(Matrix *);                       /* sets the unit matrix; most callers write over it at once */
Matrix *Matrix_multiply(Matrix *result, const Matrix *, const Matrix *);
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
s32 simd_matchesPattern(s128 value, s128 pattern);        /* the same with only the bytes that the pattern has */
f32 fastSin(f32);
f32 fastCos(f32);

/* messages of the trainer */
void StationCommentSlot_construct(MessageHolder *);                                    /* constructor */
void StationCommentSlot_destruct(MessageHolder *);                                    /* destructor */
void StationCommentSlot_startIfNew(MessageHolder *, const char *name);                  /* shows it if it was never shown */
void StationCommentSlot_update(MessageHolder *);                                    /* update */
void StationCommentSlot_add(MessageHolder *, const char *file, const char *key); /* shows a text */
s32 StationCommentSlot_isRunning(MessageHolder *);                                     /* is there still one */

/* what the player chooses here */
void stageCommand_enterTutorial(const simd::Octaword *stage, s32);   /* starts a training */
void stageCommand_breakGame(const simd::Octaword *object);       /* leaves the station for an object or a minigame */
void rcCar_setKind(s32 car);                            /* changes the car */

/* the loop of a scene */
void text_addFile(void *data, s32 size, const char *name, s32);        /* adds a file of texts */
void text_removeFile(const char *name);                                   /* removes it */
void music_update();
void screenModels_draw();
void screenFade_create();
void screenFade_delete();
void screenFade_draw();
void screenFade_update();
void spriteLayers_create(s32 layer, s32, s32);            /* makes a layer of sprites */
void spriteLayers_delete(s32 layer);                      /* frees it */
void spriteLayers_draw();
void MemoryManager_pushGroup(const char *name);
void MemoryManager_popGroup();
GameScene *MpegDemoScene_create(const simd::Octaword &film, s32, s32);
GameScene *StrDemoScene_create(const simd::Octaword &scene, bool);
GameScene *createAreaScene(const simd::Octaword &stage, const simd::Octaword &place);
ModalScreen *MonkeyBook_create();                       /* the book of the caught monkeys */
void *ipicStreams_getTask();
void shadow_start(s32);
void shadow_stop();
void shadow_draw(void *);
void ProcessList_construct(void **drawList);                /* constructor */
void ProcessList_destruct(void **drawList);                /* destructor */
void ProcessList_add(void **drawList, void *);
void ProcessList_begin(void **drawList);
void ProcessList_end(void **drawList);
void ProcessList_update(void **drawList);
void ProcessList_draw(void **drawList);
void ProcessList_step(void **drawList);

void StatusEnergy_fadeTo(void *, f32 opacity, f32 speed);
void GadgetButtons_fadeTo(void *, f32 opacity, f32 speed);

s32 abs(s32);
s32 sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
s32 strcmp(const char *, const char *);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, u32);
u32 strlen(const char *);

/* ---- Functions of the gallery ---------------------------------------------------------------------------------------- */

void galleryMovies_setLastIndex(s32 index);
s32 galleryMovies_getLastIndex();
void gallery_drawBackground(const simd::Octaword *texture, f32 x, f32 y);

void GalleryViewer_construct(GalleryViewer *self, GalleryMenu *menu, s32 firstItem, s32 count, s32 index);
void GalleryViewer_showHelp(GalleryViewer *self);
void GalleryViewer_hideHelp(GalleryViewer *self);
void GalleryViewer_showArrows(GalleryViewer *self, bool left, bool right);
void TextViewer_construct(TextViewer *self, const char *textPrefix, s32 firstItem, s32 count, s32 index, GalleryMenu *menu);
void TextViewer_showTexts(TextViewer *self);
void PictureViewer_construct(PictureViewer *self, const char *textPrefix, s32 firstItem, s32 count, s32 index, GalleryMenu *menu);
void PictureViewer_showTexts(PictureViewer *self);
void PictureViewer_setZoomed(PictureViewer *self, bool isZoomed);
void HintViewer_construct(HintViewer *self, const char *textPrefix, s32 firstItem, s32 count, s32 index, GalleryMenu *menu);
void HintViewer_setPictureOnly(HintViewer *self, bool isPictureOnly, bool showsTexts);
void HintViewer_showTexts(HintViewer *self);
void HintViewer_showPageArrows(HintViewer *self);
void MusicViewer_construct(MusicViewer *self, const char *textPrefix, s32 firstItem, s32 count, s32 index, GalleryMenu *menu);

void GalleryPanel_construct(GalleryPanel *self, s32 firstItem, s32 count, const char *textPrefix, s32 kind, GalleryMenu *menu);
void GalleryPanel_destruct_base(GalleryPanel *self);
void PuzzlePanel_construct(PuzzlePanel *self, s32 firstItem, s32 count, const char *textPrefix, s32 kind, GalleryMenu *menu,
                           const char *puzzle);
void PuzzlePanel_showPieces(PuzzlePanel *self);
void QuestionPanel_construct(QuestionPanel *self, s32 question, s32 number, GalleryMenu *menu);
void SongPanel_construct(SongPanel *self, GalleryMenu *menu);
void SongPanel_showTitle(SongPanel *self);
void CarPanel_construct(CarPanel *self, GalleryMenu *menu);
void CarPanel_takeCar(CarPanel *self);
void CarPanel_showTexts(CarPanel *self);

void GalleryMenu_construct(GalleryMenu *self);
void GalleryMenu_destruct_base(GalleryMenu *self);
void GalleryMenu_setPanel(GalleryMenu *self, GalleryPanel *panel);
void GalleryMenu_loadLayouts(GalleryMenu *self, GalleryMenu::LayoutFile layoutFile);
void GalleryMenu_updateLayouts(GalleryMenu *self);
void GalleryMenu_drawLayouts(GalleryMenu *self);
void GalleryMenu_freeLayouts(GalleryMenu *self);
void GalleryMenu_requestFiles(GalleryMenu *self);
void GalleryMenu_chooseFirst(GalleryMenu *self);
void GalleryMenu_showTitle(GalleryMenu *self);
void GameMenu_open(GameMenu *self);
void TutorialMenu_construct(TutorialMenu *self);
void TutorialMenu_findEntries(TutorialMenu *self);
void EntryMenu_construct(EntryMenu *self, const simd::Octaword *object);
void EntryMenu_open(EntryMenu *self);
void EntryMenu_close(EntryMenu *self);
void EntryMenu_update(EntryMenu *self);
GameScene *BookScene_update(BookScene *self);
void gameMonitor_show(u32 game);
const GalleryEntry *galleryEntries_find(const simd::Octaword *object);
s32 galleryEntries_isInTheater(const simd::Octaword *object);
}

/* ---- Helpers --------------------------------------------------------------------------------------------------------- */

static inline void setVtable(void *object, const void **vtable)
{
    *(const void ***)object = vtable;
}

/* Removes a text from the screen if it is still there. The handle is read twice. */
static inline void removeText(const s32 &handle)
{
    if ((u8)SHandle_isAlive(handle))
        CTask_kill(SHandle_h2p(handle));
}

/* Plays the animation of a layout from where it is to its end. */
static inline void playToEnd(AnimatedLayout *layout)
{
    f32 end = layout->layout->data->length - 1.0f;
    layout->time.step = 1.0f;
    layout->time.target = end;
}

/* And back to its first frame: in most layouts nothing is to be seen there. */
static inline void playBack(AnimatedLayout *layout)
{
    layout->time.step = 1.0f;
    layout->time.target = 0.0f;
}

/* first[index]. matching device: the offset is the first operand of the sum. */
template <class T>
static inline T &itemOf(T *first, s32 index)
{
    return *(T *)(index * sizeof(T) + (u32)first);
}

/* matching device: movedBy(self, i)->array[0] is self->array[i], but the offset and self are added first. */
template <class T>
static inline T *movedBy(T *self, s32 bytes)
{
    return (T *)(bytes + (u32)self);
}

/* The first lane of a vector as a float. */
static inline f32 lowWord(s128 vector)
{
    f32 value;
    /* matching device: the compiler has no operation for this. */
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(vector));
    return value;
}

static inline f32 secondWord(s128 vector) { return lowWord(m2c_ee_prot3w(vector)); }

#endif
