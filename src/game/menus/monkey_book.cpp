/*
 * The book with all monkeys: the choice of a stage and of one of its monkeys, and the look at that monkey.
 * include/game/menus/monkey_book.h describes the parts. In a stage the object of the kind "monkeybook" shows it as a
 * ModalScreen (ScreenLauncherEntity_create), and BookScene_begin begins a scene with nothing else. MonkeyBook_update then does one step in each
 * frame until the player goes back from the choice of the stage.
 */
#include "game/menus/monkey_book.h"
#include "game/menus/edition.h"
#include "game/menus/player_status.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"
#include "screen_layout.h"

typedef float Floats __attribute__((vector_size(16)));

/* matching device: the register of the vector unit that always has (0, 0, 0, 1). */
register Floats vf0 asm("vf0");

struct FileManager;                 /* loads files, one after the other in the background */
struct NamedValues;                 /* see parts.h */
struct Camera;
struct Scene;
struct TextureTable;
struct Matrix;
struct FileSet { u8 data[16]; };    /* the files of a folder with one ending */
struct FileReader { u8 data[16]; }; /* finds the parts of a file by their kinds and names */

/* Entries of one kind in a file. */
struct EntryList {
    s32 pad0;
    s32 index;
    s32 pad8[2];
};

struct FileEntry {
    s32 pad0[2];
    s32 value;
};

/* A group of pictures or models in memory. */
struct FileGroup {
    u8 pad00[0x14];
    s32 first, count;               /* 0x14 */
};

/* The object of the animated figure of a monkey, as far as it is used here. */
struct Model {
    u8 pad00[0x80];
    simd::Vector scale;             /* 0x80 */
    u8 pad90[0xAC - 0x90];
    bool unknown_AC;                /* all of these are switched off for the book */
    u8 padAD[0x11D - 0xAD];
    bool unknown_11D;
    u8 pad11E[0x121 - 0x11E];
    bool unknown_121;
    u8 pad122[0x176 - 0x122];
    bool waitsForMotion;            /* 0x176 (probably) */
    u8 pad177[0x180 - 0x177];
};

extern "C" {
extern PlayerStatus playerStatus;
extern MenuPad menuKeys[2];
extern PadState pads_states[2];
extern Camera *D_0064943C;
extern u32 language_current;                  /* Edition */
extern s32 game_tvSystem;                  /* 0: NTSC, 448 lines; otherwise PAL, 512 lines */
extern s32 game_buildKind;                  /* not 0: the player has the second controller */
extern f32 game_pictureTime;                  /* seconds for each frame */
extern const char *bookPlacement_elements[5];
extern const void *BookPlacement_vtable[], *MonkeyBook_vtable[], *BookPreviewView_vtable[];
extern const void *ModalScreen_vtable[];        /* the table of ModalScreen */

void *_Znwj(u32);
void _ZdlPv(void *);
void _ZdaPv(void *);
s32 strcmp(const char *, const char *);
s32 strncmp(const char *, const char *, u32);
char *strncpy(char *, const char *, u32);
f32 atoff(const char *);
s32 sprintf(char *, const char *, ...);
s32 snprintf(char *, u32, const char *, ...);
s32 snprintf_pointer(char *, u32, const char *, void *) __asm__("snprintf");   /* the same */
void FlushCache(s32);
simd::Octaword Octaword_fromText(const char *) throw();

s32 MenuKeys_get(MenuPad *, s32 repeat);
void sound_play(const simd::Octaword &sound);
void screenFade_toBlack(f32 seconds);
void screenFade_fromBlack(f32 seconds);
NamedValues *getGameValues();
simd::Octaword *Variables_getText(simd::Octaword *result, NamedValues *, const simd::Octaword &name);
s32 stage_countCaughtMonkeys(const simd::Octaword *stage, s32 withoutSpecial);     /* caught monkeys of a stage */

/* readers of XML */
void XmlReader_destruct_base(XmlReader *);        /* the destructor */
void XmlReader_parse(XmlReader *, void *text, s32 size, s32 isLast);

/* files */
FileManager *fileReader();
s32 FileReader_getDefaultAllocator(FileManager *);
s32 FileReader_load(FileManager *, const char *path, s32 heap, s32);      /* loads a file, returns its address */
void FileReader_free(FileManager *, const char *path);                    /* frees it */
void FileReader_listDirectory(FileManager *, FileSet *, const char *folder, const char *ending);
s32 FileReader_openChunkFile(FileManager *, const char *path, s32 heap, s32, s32, s32); /* opens an archive, returns its number */
void FileReader_closeChunkFile(FileManager *, s32 archive);
void FileReader_requestChunk(FileManager *, s32 archive, s32 index);              /* begins to load a file of it */
void FileReader_releaseChunk(FileManager *, s32 archive, s32 index);              /* frees that */
void *FileReader_getChunk(FileManager *, s32 archive, s32 index);             /* its address, null while it is loaded */
void FileReader_updateChunkFiles(FileManager *, s32);                                 /* waits until all is loaded */
FileGroup *FileReader_getChunkFileHead(FileManager *, s32 archive);
void FileReader_setChunkSize(FileManager *, s32 archive, s32 first, s32, s32 count);
void FileList_construct(FileSet *);
void FileList_destruct(FileSet *);
s32 FileList_findData(FileSet *, const char *name);                         /* address and size of a file */
s32 FileList_findSize(FileSet *, const char *name);
void PackageReader_construct(FileReader *, s32 data);
void PackageReader_destruct(FileReader *);
void PackageReader_getSection(FileReader *, const char *kind, EntryList *);
void PackageReader_addResources(FileReader *);       /* its layouts become known to the game, and unknown again */
void PackageReader_removeResources(FileReader *);
void PackageSection_construct(EntryList *);
void PackageSection_destruct(EntryList *);
s32 PackageSection_getCount(EntryList *);
FileEntry *PackageSection_getEntry(EntryList *, s32);
void ArchiveReader_construct(FileReader *, void *data);
void ArchiveReader_destruct(FileReader *);
void ArchiveReader_addResources(FileReader *);       /* makes the textures of a file, and frees them */
void ArchiveReader_removeResources(FileReader *);
const char *ArchiveReader_getTexture(FileReader *, s32 texture);                   /* the name of a texture */

/* texts */
void text_addFile(s32 data, s32 size, const char *name, s32);
void text_removeFile(const char *name);
s32 text_create(const char *file, const char *key, simd::Octaword style);
s32 text_createUtf8(const char *style, const char *text);
s32 SHandle_isAlive(s32 text);
void *SHandle_h2p(s32 text);
void CTask_kill(void *text);
void TextLabel_setStays(void *text, s32 stays);
void TextLabel_setCentred(void *text, s32 isCentred);
void TextLabel_setInstant(void *text, s32 isInstant);
void TextLabel_setFadesIn(void *text, s32);
f32 TextLabel_setOpacity(void *text, f32 opacity);
void TextLabel_setScale(void *text, s128 size);

/* pictures */
void Layout_clear(UiLayout *);
bool spriteLayers_create(s32 layer, s32 textures, s32 sprites);
void spriteLayers_delete(s32 layer);
s32 spriteLayers_addTexture(s32 layer, const char *texture);
UiSprite *spriteLayers_newSprite(s32 layer);
void Sprite_setTexture(UiSprite *, s32 texture, s32, s32);
void Sprite_setPriority(UiSprite *, s32 priority, u8);
TextureTable *getTexDb();
s32 TexDb_add(TextureTable *, const char *name, void *data, s32);
void *TexDb_getPixels(TextureTable *, s32 texture);
s32 TexDb_find(TextureTable *, const char *name);
void TexDb_getSize(TextureTable *, s32 texture, s32 *width, s32 *height);
void TexDb_removeAt(TextureTable *, s32 texture, s32);
void drawTextureInSize(s32 texture, s32 x, s32 y, s32 width, s32 height, u32 color, s32 depth, s32 pass, s32);
void drawTexture(s32 texture, s32 x, s32 y, u32 color, s32 depth, s32 pass, s32); /* in the size of the texture */
s32 tim2_getSize(s32 width, s32 height);                               /* bytes of a picture */
void tim2_writeHeader(void *buffer, s32 width, s32 height);
void Tim2_free(BookCursorImage *);
void _ZN4Tim211initialize2EiiPKc(BookCursorImage *, s32 width, s32 height, const char *name);
void _ZN8Ipicture10initializeEii(BookImage *, s32 width, s32 height);
void Ipicture_construct(BookImage *);        /* constructor and destructor */
void Ipicture_destruct(BookImage *);
void Ipicture_close(BookImage *);        /* stops and frees it */
s32 Ipicture_startDecoding(BookImage *, void *picture);                          /* begins to unpack */
void Ipicture_update(BookImage *);
s32 ipicture_readSize(void *picture, s32 *width, s32 *height);
void screenShot_save(const char *path);   /* saves a picture of the screen */
void *MemoryManager_allocate(s32 size, const char *what, const char *where);
void MemoryManager_free(void *);
void NamedLayout_construct(NamedLayout *);

/* scenes and cameras */
void *getSceneManager();
Scene *SceneManager_create(void *, const simd::Octaword *name);               /* makes one, finds it, deletes it */
Scene *SceneManager_find(void *, const simd::Octaword *name);
Scene *SceneManager_getFirst(void *);
void SceneManager_remove(void *, const simd::Octaword *name);
void Scene_addDefaultLights(Scene *);
void Scene_addSubScreen(Scene *, BookPreviewView *);                         /* adds a view and takes it away */
void Scene_removeSubScreen(Scene *, BookPreviewView *);
void SceneCamera_setPlaceOnScreen(Camera *, s32, s32);
void SceneCamera_centerOnScreen(Camera *);
void SceneCamera_setSize(Camera *, s32 width, s32 height);
void SceneCamera_lookAt(Camera *, u128 eye, u128 target, u128 down, f32 roll);
void SceneCamera_update(Camera *);
void SceneCamera_setWide(Camera *, s32);

/* the monkeys and their models */
void MonkeyDB_construct(MonkeyDB *, s32 data, s32 size, s32 mode);
void MonkeyDB_destruct(MonkeyDB *);
MonkeyInfo *MonkeyDB_find(MonkeyDB *, s32 number);
s32 MonkeyDescription_getAbilityNumber(MonkeyInfo *);        /* the number of its attack */
void StageMonkeyList_construct(StageMonkeyList *, const simd::Octaword *stage);     /* constructor */
void MonkeyPacks_construct(MonkeyModels *);
void MonkeyPacks_destruct(MonkeyModels *);
void MonkeyPacks_open(MonkeyModels *, s32, s32 count);
void MonkeyPacks_close(MonkeyModels *);
s32 MonkeyPacks_request(MonkeyModels *, s32 monkey);                          /* begins to load a monkey, returns the slot */
void MonkeyPacks_release(MonkeyModels *, s32 slot);                           /* frees its file */
bool MonkeyPacks_isLoaded(MonkeyModels *, s32 slot, u8 waits);                 /* whether it is loaded */
void MonkeyPacks_getMotionName(simd::Octaword *motion, MonkeyModels *, s32 slot, s32 index);
Model *MonkeyPacks_makePuppet(MonkeyModels *, s32 slot, const simd::Octaword &scene);
Model *MonkeyPacks_createPuppet(MonkeyModels *, s32 slot, const simd::Octaword *scene); /* the same; the slot keeps the model */
Model *MonkeyPacks_getPuppet(MonkeyModels *, s32 slot);
void MonkeyPacks_deletePuppet(MonkeyModels *, s32 slot);
void *MonkeyPacks_getIpcData(MonkeyModels *, s32 slot);                          /* the picture of the stage in its file */
void *MonkeyPacks_getXmlData(MonkeyModels *, s32 slot);                          /* the XML text and its size */
s32 MonkeyPacks_getXmlSize(MonkeyModels *, s32 slot);
f32 getMonkeyScale();                    /* the size of a monkey */
void Puppet_destruct(Model *);            /* destructor */
const BookMatrix *Puppet_getMatrix(Model *);
void Puppet_setPosition(Model *, const simd::Vector *position);
void Puppet_setFog(Model *, u128 color, f32 strength);
BookMatrix *Puppet_getNodeMatrixByName(BookMatrix *, Model *, const simd::Octaword &joint);
void Puppet_setDirection(Model *, u128 direction);
s32 Puppet_setMotion(Model *, const simd::Octaword &motion, u8, u32, f32);
void Puppet_applyMotions(Model *);
void Puppet_replaceTexture(Model *, const simd::Octaword &texture, const simd::Octaword &replacement);
void Puppet_createSimulations(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
void Puppet_preDraw(Model *);            /* draws it */
void Puppet_update(Model *);
void Puppet_updateSimulations(Model *);
void shadow_addAt(const BookMatrix *, f32 radius, f32 opacity);
void shadow_setClipFar(f32);
void BookPlacement_construct(BookPlacement *);    /* its constructor */
Matrix *Matrix_fromQuaternion(Matrix *, u128 quaternion);
f32 angleOfDirection(u128 direction);

extern const char monkeyPage_japaneseDate[], monkeyPage_koreanDate[];     /* month and day with the signs for them: Japanese, Korean */
extern const simd::Octaword monkeyBook_stageProgressKey, monkeyBook_secondRound;
extern const simd::Octaword monkeyBook_enterListSound, monkeyBook_leaveSound, monkeyBook_refuseSound;
extern const simd::Octaword monkeyBook_lookSound, monkeyBook_leaveListSound, monkeyBook_stopLookingSound;
extern const simd::Octaword monkeyPage_nameStyle, monkeyPage_noteStyle, monkeyList_shadowJoint;
extern const simd::Octaword monkeyList_figureNewTexture, monkeyList_figureOldTexture;
extern const simd::Octaword monkeyList_modelNewTexture, monkeyList_modelOldTexture;
extern const simd::Octaword monkeyList_moveSound, stageChooser_moveSound;
}

/* Where the picture of each attack is in the texture of the part "kougeki_spec". */
struct IconPlace {
    f32 u, v;
};
extern "C" const IconPlace monkeyPage_attackIcons[];

enum {
    TITLE_LAYER = 0x1D,             /* layers of sprites */
    LIST_LAYER = 0x1E
};

static const u32 BLACK = 0x80000000, DARK = 0x80505050, FULL = 0x80808080;     /* colors of pictures */

/* ---- Helpers --------------------------------------------------------------------------------------------------------- */

static inline bool textExists(s32 text)
{
    return SHandle_isAlive(text) & 0xFF;
}

static inline void removeText(const s32 &text)
{
    if (textExists(text))
        CTask_kill(SHandle_h2p(text));
}

static inline void showText(const s32 &text, const bool &isVisible)
{
    if (textExists(text)) {
        void *label = SHandle_h2p(text);
        TextLabel_setOpacity(label, isVisible ? 1.0f : 0.0f);
    }
}

static inline void hideText(const s32 &text)
{
    if (textExists(text))
        TextLabel_setOpacity(SHandle_h2p(text), 0.0f);
}

/* Writes a name directly to its place. */
static inline void makeName(simd::Octaword *name, const char *text)
{
    ((void (*)(simd::Octaword *, const char *))Octaword_fromText)(name, text);
}

/* A vector whose first two lanes are packed first. */
static inline s128 packVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 getX(u128 vector)
{
    f32 x;
    /* matching device: the compiler has no operation that takes the low word as a float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(vector));
    return x;
}

static inline f32 getY(u128 vector) { return getX(m2c_ee_prot3w(vector)); }
static inline f32 getZ(u128 vector) { return getX(m2c_ee_pcpyud(vector, 0)); }

static inline Floats axisY()
{
    Floats axis;
    axis = __builtin_mips5900_vsub(13, vf0, vf0, axis);
    return __builtin_mips5900_vaddbc(2, vf0, vf0, 8, axis);
}

static inline Floats axisZ()
{
    Floats axis;
    axis = __builtin_mips5900_vsub(11, vf0, vf0, axis);
    axis = __builtin_mips5900_vaddbc(4, vf0, vf0, 8, axis);
    return axis;
}

/* The direction down, which the cameras want. */
static inline u128 downwards()
{
    Floats zero;
    zero = __builtin_mips5900_vsub(15, vf0, vf0, zero);
    Floats up = axisY();
    return (u128)__builtin_mips5900_vsub(15, zero, up, zero);
}

/* 1 if 16 letters are the same. */
static inline s32 sameHalf(u128 a, u128 b)
{
    s32 same;
    /* matching device: as sameNameAsm2, with t6 kept free. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(same) : "r"(equalWords(a, b)) : "t6");
    return same;
}

static inline bool sameHalves(const simd::Octaword *a, const simd::Octaword *b)
{
    return sameHalf(a->lo, b->lo) && sameHalf(a->hi, b->hi);
}

static inline bool isCaught(s32 monkey)
{
    return playerStatus.caught[monkey];
}

/* ---- The stages ------------------------------------------------------------------------------------------------------ */

extern "C" {

/* Whether the preview shows a shadow under the monkey. 82 monkeys have none. */
s32 monkeyBook_hasShadow(s32 monkey)
{
    for (s32 i = 0; monkeyBook_withoutShadow[i] != 0; i++) {
        if (monkey == monkeyBook_withoutShadow[i])
            return 0;
    }
    return 1;
}

/* Whether the stage is that of a boss: "boss1" to "boss5" or "specter1". */
bool bookStage_isBoss(u32 stage)
{
    if (stage >= BOOK_STAGES)
        return false;
    const char **name = &monkeyBook_stageNames[stage];
    bool result = false;
    if (strncmp(*name, "boss", 4) == 0 || strcmp(*name, "specter1") == 0)
        result = true;
    return result;
}

/* Whether the monkeys of the stage are shown even if they are not caught: those of the bosses (but not of "boss4") in the
 * second round of the story. */
s32 bookStage_isRevealed(u32 stage)
{
    s32 result = 0;
    if (stage < BOOK_STAGES) {
        if (bookStage_isBoss(stage) && strcmp(monkeyBook_stageNames[stage], "boss4")) {
            simd::Octaword progress, key, expected;
            NamedValues *values = getGameValues();
            key = monkeyBook_stageProgressKey;
            Variables_getText(&progress, values, key);

            /* matching device: keep the address apart from the upper half and finish both loads before the copy. */
            u128 low = monkeyBook_secondRound.lo;
            u128 high;
            asm("lq %0,16(%2)" : "=&r"(high), "+r"(low) : "r"(&monkeyBook_secondRound), "m"(monkeyBook_secondRound.hi));
            expected.lo = low;
            expected.hi = high;

            /* matching device: the answer is made in v0 before the comparison. */
            register s32 isSecondRound asm("v0") = 1;
            asm("" : "+r"(isSecondRound));
            result = isSecondRound;
            if (!sameHalves(&progress, &expected))
                result = 0;
        } else {
            result = 0;
        }
    }
    return result;
}

/* Whether the player can choose the stage: it is revealed, or one of its monkeys is caught. */
bool bookStage_isListed(u32 stage)
{
    bool result = false;
    if (stage < BOOK_STAGES) {
        if (bookStage_isRevealed(stage)) {
            result = true;
        } else {
            simd::Octaword name = Octaword_fromText(monkeyBook_stageNames[stage]);
            result = stage_countCaughtMonkeys(&name, 0) != 0;
        }
    }
    return result;
}

/* The next stage in one direction that can be chosen; the same one if there is none. */
u32 bookStage_findNext(u32 stage, u8 upwards)
{
    u32 next = upwards ? stage + 1 : stage - 1;
    while (next < BOOK_STAGES) {
        if (bookStage_isListed(next))
            return next;
        next = upwards ? next + 1 : next - 1;
    }
    return stage;
}

/* Does nothing: BookPlacement_onText calls it with a vector that it has just read. Probably an output for the developers. */
s32 monkeyBook_ignoreValue(const void *)
{
    return 0;
}

/* The caller sets isActive; see the top of this file for who that is. */
MonkeyBook *MonkeyBook_create()
{
    MonkeyBook *book = (MonkeyBook *)_Znwj(sizeof(MonkeyBook));
    MonkeyBook_construct(book);
    return book;
}

/* ---- BookPlacement: the XML text of a monkey ------------------------------------------------------------------------- */

/* Reads up to four numbers with spaces between them. Missing ones are 0. */
s128 BookPlacement_parseVector(BookPlacement *, const char *text)
{
    /* The copy of a number is not used: atoff reads up to the space by itself. */
    char token[64];
    /* matching device: the bits of a number go into the lower half of a vector without a conversion. */
#define MIX(number, vector) __extension__ ({ s128 mixed; asm("pextlw %0,%1,%2" : "=r"(mixed) : "r"(number), "r"(vector)); mixed; })
    s128 pair = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 value = m2c_ee_ppacw(pair, pair);
    s32 lane = 0;
    u32 letter = *(const u8 *)text;
    while (letter) {
        const char *p = text;
        char *out = token;
        s32 current = (s8)letter;
        while (current && current != ' ') {
            *out++ = *p++;
            current = *p;
        }
        *out = 0;
        /* matching device: the number stands in t5 for all four cases. */
        register f32 number asm("t5") = atoff(text);
        switch (lane) {
        case 0:
            value = m2c_ee_pcpyld(m2c_ee_pcpyud(value, value), m2c_ee_prot3w(MIX(number, value)));
            break;
        case 1:
            value = m2c_ee_pcpyld(m2c_ee_pcpyud(value, value), MIX(number, value));
            break;
        case 2:
            value = m2c_ee_pcpyld(m2c_ee_prot3w(MIX(number, m2c_ee_pcpyud(value, value))), value);
            break;
        case 3:
            value = m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(number, value)), value);
            break;
        }
        ++lane;
        while (*p == ' ')
            ++p;
        text = p;
        letter = *(const u8 *)p;
    }
    return value;
#undef MIX
}

/* <name>, <translation>, ... begins. An unknown element changes nothing. */
void BookPlacement_onElementBegin(BookPlacement *self, const char *name)
{
    for (s32 i = 0; i < 5; ++i) {
        if (!strcmp(bookPlacement_elements[i], name)) {
            self->element = i;
            return;
        }
    }
}

void BookPlacement_onElementEnd(BookPlacement *)
{
}

/* The matrix of the game with its constructor, copied row by row. */
struct Matrix {
    Floats row[4];

    Matrix();
    Matrix(const Matrix &from)
    {
        row[0] = from.row[0];
        row[1] = from.row[1];
        row[2] = from.row[2];
        row[3] = from.row[3];
    }
};

static inline Matrix toMatrix(u128 quaternion)
{
    Matrix buffer;
    return Matrix(*Matrix_fromQuaternion(&buffer, quaternion));
}

static inline Floats transform(const Matrix &m, Floats v)
{
    Floats result = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, v);
    result = __builtin_mips5900_vmaddbc(15, result, m.row[1], v, 2, result);
    result = __builtin_mips5900_vmaddbc(15, result, m.row[2], v, 4, result);
    return __builtin_mips5900_vmaddbc(15, result, m.row[3], v, 8, result);
}

/*
 * The text of an element. The name comes first and tells whether the camera ("book_camera") or the monkey ("book_monkey0") is
 * described. The attributes have no names: the second one of the camera is its roll, the third one of the monkey its motion.
 */
void BookPlacement_onText(BookPlacement *self, const char *letters, s32 length)
{
    char text[length + 1];
    strncpy(text, letters, length);
    text[length] = 0;
    char *p = text;
    while (*p == ' ' || *p == '\t' || *p == '\n')
        p++;
    if (!*p)
        return;
    switch ((u32)self->element) {
    case BookPlacement::NAME:
        if (strcmp("book_camera", p) == 0) {
            self->object = BookPlacement::CAMERA;
        } else if (strcmp("book_monkey0", p) == 0) {
            self->object = BookPlacement::MONKEY;
            self->motion = Octaword_fromText(0);
        } else {
            self->object = BookPlacement::NOTHING;
        }
        self->attribute = 0;
        break;
    case BookPlacement::TRANSLATION:
        if (self->object == BookPlacement::CAMERA) {
            self->eye = BookPlacement_parseVector(self, p);
            monkeyBook_ignoreValue(&self->eye);
        } else if (self->object == BookPlacement::MONKEY) {
            self->position = BookPlacement_parseVector(self, p);
        }
        break;
    case BookPlacement::QUATERNION:
        if (self->object == BookPlacement::MONKEY) {
            self->rotation = BookPlacement_parseVector(self, p);
            self->direction = transform(toMatrix(self->rotation), axisZ());
            s128 again = BookPlacement_parseVector(self, p);
            monkeyBook_ignoreValue(&again);
        }
        break;
    case BookPlacement::SCALE:
        if (self->object == BookPlacement::CAMERA)
            self->target = BookPlacement_parseVector(self, p);
        else if (self->object == BookPlacement::MONKEY)
            self->scale = BookPlacement_parseVector(self, p);
        break;
    case BookPlacement::ATTRIBUTE:
        if (self->object == BookPlacement::CAMERA) {
            if (self->attribute == 1)
                self->roll = atoff(p);
        } else if (self->object == BookPlacement::MONKEY) {
            if (self->attribute == 2)
                self->motion = Octaword_fromText(p);
        }
        self->attribute++;
        break;
    }
}

struct CameraUpdate {
    Camera *camera;
    ~CameraUpdate() { SceneCamera_update(camera); }
};

/* Lets the camera of the game look at the monkey. The book does not call it: its preview has a view of its own. */
void BookPlacement_applyToCamera(BookPlacement *self)
{
    Camera *camera = D_0064943C;
    u128 target = self->target;
    SceneCamera_lookAt(camera, self->eye, target, downwards(), self->roll);
    CameraUpdate last = {camera};
}

/* matching device: puts 1 into the last lane. */
static inline u128 withLastLane(u128 v, f32 w)
{
    u128 high = m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v));
    return m2c_ee_pcpyld(high, v);
}

/* The place and rotation of the monkey as a matrix, without its scale. Not used by the book. */
BookMatrix BookPlacement_getMonkeyMatrix(BookPlacement *self)
{
    u128 rotation = self->rotation;
    Matrix buffer;
    BookMatrix matrix = *(BookMatrix *)Matrix_fromQuaternion(&buffer, rotation);
    matrix.position = withLastLane(self->position, 1.0f);
    return matrix;
}

/* The angle around the upright axis, radians. Not used by the book. */
f32 BookPlacement_getMonkeyYaw(BookPlacement *self)
{
    return angleOfDirection(self->direction);
}

/* Made by GCC: fills the variables of this file when the program starts. */
void monkeyBook_initStatics(s32 isStart, s32 priority)
{
    if (((priority ^ 0xFFFF) | (isStart ^ 1)) == 0)      /* isStart == 1 && priority == 0xFFFF */
        makeName(&monkeyBook_worldName, "monkeybook");
}

void monkeyBook_construct_globals()
{
    monkeyBook_initStatics(1, 0xFFFF);
}

struct PlacementCleanup {
    BookPlacement *self;
    ~PlacementCleanup() { XmlReader_destruct_base(self); }
};

void BookPlacement_delete(BookPlacement *self)
{
    self->vtable = BookPlacement_vtable;
    XmlReader_destruct_base(self);
    _ZdlPv(self);
}

void BookPlacement_destruct(BookPlacement *self)
{
    PlacementCleanup base = {self};
    self->vtable = BookPlacement_vtable;
}

/* ---- MonkeyBook: the screen ------------------------------------------------------------------------------------------ */

/* ---- BookPreviewView: what the scene asks when it draws the preview ---------------------------------------------------- */

s32 BookPreviewView_isOn(BookPreviewView *self)
{
    return self->preview->buffer != 0;
}

/* A place 20 in front of the middle and 4 above it. It is the same for all monkeys. */
u128 BookPreviewView_getEye()
{
    Floats height = (Floats)packVector(0, 4, 0, 1);
    Floats distance = (Floats)packVector(0, 0, 20, 1);
    return (u128)__builtin_mips5900_vadd(15, height, distance, height);
}

/* Sets the camera for the preview as the text of the monkey says. */
s32 BookPreviewView_setCamera(BookPreviewView *self, Camera *camera)
{
    s32 result = 0;
    s32 size[2];

    if (self->preview->buffer) {
        TexDb_getSize(getTexDb(), self->preview->texture, &size[0], &size[1]);
        SceneCamera_setSize(camera, size[0], size[1]);
        MonkeyPreview *preview = self->preview;
        SceneCamera_lookAt(camera, preview->eye, preview->target, downwards(), preview->roll);
        SceneCamera_setWide(camera, 0);
        SceneCamera_update(camera);
        result = 1;
    }
    return result;
}

/* What is drawn into. */
struct ViewTarget {
    s32 width, height;
    void *pixels;
};

s32 BookPreviewView_getPicture(BookPreviewView *self, ViewTarget *target)
{
    s32 result = 0;
    if (self->preview->buffer) {
        TextureTable *textures = getTexDb();
        TexDb_getSize(textures, self->preview->texture, &target->width, &target->height);
        target->pixels = TexDb_getPixels(textures, self->preview->texture);
        result = 1;
    }
    return result;
}

/* ---- The empty parts ------------------------------------------------------------------------------------------------- */

void MonkeyPage_construct(MonkeyPage *self, MonkeyPreview *preview)
{
    BookImage *image = self->images;
    NamedLayout_construct(self);
    self->preview = preview;
    s32 left = 1;
    do {
        left -= 1;
        Ipicture_construct(image);
        image++;
    } while (left != -1);
    self->isOpen = false;
    self->nameText = 0;
    self->noteText = 0;
    self->birthdayText = 0;
}

void MonkeyList_construct(MonkeyList *self, MonkeyPage *page, MonkeyPreview *preview)
{
    NamedLayout_construct(self);
    self->page = page;
    *(s32 *)self->cursorImage.pad04 = -1;
    self->preview = preview;
    self->cursorImage.pixels = 0;
    self->stage = 0;
    MonkeyPacks_construct(&self->models);
    self->isOpen = false;
    MonkeyList::Row *row = self->rows;
    s32 left = MonkeyList::ROWS - 1;
    do {
        row->nameText = 0;
        left -= 1;
        row->roleText = 0;
        row++;
    } while (left != -1);
    self->loadedMonkey = left;
    self->figure = 0;
    self->slot = left;
    self->showsAll = false;
    self->skipsUnknown = false;
    self->hidesAttack = false;
}

void StageChooser_construct(StageChooser *self, MonkeyList *list)
{
    s32 left;
    StageMonkeys *file;
    StageChooser *same;
    s32 none = 0;
    file = self->files;
    left = StageChooser::FILES - 1;
    /* matching device: the outer loop runs once; it keeps the order of the first stores. */
    do {
        *(MonkeyList **)((u8 *)self + none) = list;
        same = self;
        do {
            *(s8 *)((u8 *)file + none) = none;
            file->archive = -1;
            left -= 1;
            *(s32 *)&file->list = none;
            file++;
        } while (left != -1);
    } while (none);
    *(s8 *)&self->isOpen = none;
    NamedLayout_construct(&self->title);
    NamedLayout_construct(&self->names);
    NamedLayout_construct(&self->help);
    *(s8 *)&same->isLooking = none;
}

/* ---- MonkeyBook: the end, and every frame ---------------------------------------------------------------------------- */

static inline void destroyLayout(NamedLayout *layout)
{
    NamedLayout_free(layout);
    Layout_clear(layout);
}

/* Destroys the members in the opposite order, as the compiler does it. */
static inline void destroy(MonkeyBook *self) __attribute__((always_inline));
static inline void destroy(MonkeyBook *self)
{
    *(const void ***)self = MonkeyBook_vtable;
    MonkeyBook_close(self);

    StageChooser *stages = &self->stages;
    StageChooser_close(stages);
    NamedLayout_destruct(&self->stages.help);
    NamedLayout_destruct(&self->stages.names);
    NamedLayout_destruct(&self->stages.title);
    if (stages->files != 0) {
        StageMonkeys *file = stages->files + StageChooser::FILES;
    nextFile:
        if (stages->files != file) {
            file--;
            StageMonkeys_update(file, true);
            StageMonkeys_free(file);
            goto nextFile;
        }
    }

    MonkeyList_close(&self->list);
    MonkeyPacks_destruct(&self->list.models);
    bookCursor_free(&self->list.cursorImage);
    destroyLayout(&self->list);

    MonkeyPage *page = &self->page;
    MonkeyPage_close(page);
    if (page->images != 0) {
        BookImage *image = page->images + 2;
    nextImage:
        if (page->images != image) {
            image--;
            Ipicture_destruct(image);
            goto nextImage;
        }
    }
    destroyLayout(page);

    MonkeyPreview_close(&self->preview);
    *(const void ***)self = ModalScreen_vtable;
}

void MonkeyBook_destruct(MonkeyBook *self)
{
    destroy(self);
}

void MonkeyBook_delete(MonkeyBook *self)
{
    destroy(self);
    _ZdlPv(self);
}

static inline void closePage(MonkeyBook *self)
{
    MonkeyPage *page = &self->page;
    if (self->page.isOpen) {
        MonkeyPage_removeTexts(page);
        NamedLayout_free(page);
        Ipicture_close(&self->page.images[0]);
        Ipicture_close(&self->page.images[1]);
        self->page.isOpen = false;
    }
}

/* Frees all that MonkeyBook_open has loaded, and lets the picture fade to black in half a second. */
void MonkeyBook_close(MonkeyBook *self)
{
    if (self->isOpen) {
        StageChooser_close(&self->stages);
        MonkeyList_close(&self->list);
        closePage(self);
        MonkeyPreview_close(&self->preview);
        spriteLayers_delete(LIST_LAYER);
        spriteLayers_delete(TITLE_LAYER);
        FileManager *files = fileReader();
        FileReader_closeChunkFile(files, self->stageArchive);
        FileReader reader;
        PackageReader_construct(&reader, FileReader_load(files, "/etc/monkeybook/viewer/ui.pck.sz", FileReader_getDefaultAllocator(files), 0));
        PackageReader_removeResources(&reader);
        PackageReader_destruct(&reader);
        FileReader_free(files, "/etc/monkeybook/viewer/ui.pck");
        text_removeFile("monkeybook2");
        FileReader_free(files, "/etc/monkeybook/monkeytext.bin");
        MonkeyDB *database = self->database;
        if (database != 0) {
            MonkeyDB_destruct(database);
            _ZdlPv(database);
        }
        SceneManager_remove(getSceneManager(), &monkeyBook_worldName);
        self->isOpen = false;
        screenFade_toBlack(0.5f);
    }
}

/* Every frame, also after the end: then it closes the book. The three steps look the same. */
void MonkeyBook_draw(MonkeyBook *self)
{
    if (self->isActive) {
        MonkeyBook_open(self);
        switch (self->step) {
        case MonkeyBook::CHOOSING_STAGE:
            StageChooser_draw(&self->stages);
            MonkeyList_draw(&self->list);
            MonkeyPage_draw(&self->page);
            break;
        case MonkeyBook::CHOOSING_MONKEY:
            StageChooser_draw(&self->stages);
            MonkeyList_draw(&self->list);
            MonkeyPage_draw(&self->page);
            break;
        case MonkeyBook::LOOKING:
            StageChooser_draw(&self->stages);
            MonkeyList_draw(&self->list);
            MonkeyPage_draw(&self->page);
            break;
        case MonkeyBook::UNUSED_3:
        case MonkeyBook::CLOSING:
            break;
        }
    } else {
        MonkeyBook_close(self);
    }
}

/* matching device: the larger of the value and 0, as one instruction. */
static inline f32 notNegative(f32 value)
{
    asm("max.s %0,%1,%0" : "+f"(value) : "f"(0.0f));
    return value;
}

/* A picture of the stage is on its way. */
static inline bool isUnpacking(const MonkeyPage *page)
{
    return page->images[0].request >= 0 || page->images[1].request >= 0;
}

/* The file of the chosen monkey is not there yet. */
static inline bool isLoadingMonkey(MonkeyList *list)
{
    bool result = false;
    if (list->slot >= 0)
        result = !MonkeyPacks_isLoaded(&list->models, list->slot, 0);
    return result;
}

static inline bool isListBusy(MonkeyList *list)
{
    bool isLoading = isLoadingMonkey(list);
    bool result = false;
    if (isLoading || isUnpacking(list->page))
        result = true;
    return result;
}

static inline StageMonkeys *presentFile(StageChooser *stages)
{
    return &stages->files[stages->current];
}

static inline StageMonkeyList *presentList(const StageChooser *stages)
{
    return stages->files[stages->current].list;
}

static inline bool isLoaded(const StageMonkeys *file)
{
    return file->state != StageMonkeys::LOADING;
}

static inline bool isBusy(MonkeyBook *self)
{
    return self->stages.isLoading || isListBusy(self->stages.list);
}

static inline bool isStageRevealed(MonkeyBook *self)
{
    /* matching device: the offset is added to the address of the book. */
    s32 offset = self->stages.current * sizeof(StageMonkeys);
    return bookStage_isRevealed(((MonkeyBook *)((u32)self + offset))->stages.files[0].stage) & 0xFF;
}

/*
 * One step with the controller:
 *   CHOOSING_STAGE   CROSS (or CIRCLE) goes to the list, TRIANGLE (or SQUARE) leaves the book (not while something is loaded)
 *   CHOOSING_MONKEY  CROSS shows the chosen monkey if it is caught or its stage is revealed, TRIANGLE goes back
 *   LOOKING          TRIANGLE goes back, but not from the large picture; SELECT changes between the page and the large
 *                    picture (MonkeyPage_update)
 * In all three left and right change the stage, in the last two up and down change the monkey.
 */
void MonkeyBook_update(MonkeyBook *self)
{
    simd::Octaword sound;

    if (self->isActive) {
        MonkeyBook_open(self);
        if (self->waitTime != 0.0f)
            self->waitTime = notNegative(self->waitTime - game_pictureTime);
        MenuPad *pad = menuKeys;
        switch ((u32)self->step) {
        case MonkeyBook::CHOOSING_STAGE:
            if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
                sound = monkeyBook_enterListSound;
                sound_play(sound);
                self->stages.color = DARK;
                MonkeyList_makeTexts(&self->list);
                s32 next = MonkeyBook::CHOOSING_MONKEY;
                *(s8 *)&self->list.isVisible = next;
                self->step = next;
            }
            StageChooser_update(&self->stages);
            if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
                if (!isBusy(self)) {
                    sound = monkeyBook_leaveSound;
                    sound_play(sound);
                    MonkeyList_close(&self->list);
                    closePage(self);
                    MonkeyPreview_close(&self->preview);
                    self->step = MonkeyBook::CLOSING;
                }
            }
            break;
        case MonkeyBook::CHOOSING_MONKEY:
            if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
                StageMonkeyList *stage = self->list.stage;
                s32 isKnown = 0;
                if (stage) {
                    s32 canLook = 0;
                    if (self->list.showsAll || playerStatus.caught[stage->monkeys[self->list.index].number])
                        canLook = 1;
                    isKnown = canLook;
                }
                if (!(isKnown & 0xFF)) {
                    if (!isStageRevealed(self)) {
                        sound = monkeyBook_refuseSound;
                        sound_play(sound);
                        break;
                    }
                }
                sound = monkeyBook_lookSound;
                sound_play(sound);
                self->stages.isLooking = true;
                NamedLayout_hidePartsLike(&self->stages.title, "sd_titile");
                self->list.skipsUnknown = true;
                self->step = MonkeyBook::LOOKING;
                self->page.isVisible = true;
                self->list.isVisible = false;
            }
            if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
                sound = monkeyBook_leaveListSound;
                sound_play(sound);
                self->list.isVisible = false;
                self->stages.color = FULL;
                MonkeyPage_makeTexts(&self->page);
                self->step = MonkeyBook::CHOOSING_STAGE;
            }
            StageChooser_update(&self->stages);
            MonkeyList_update(&self->list);
            break;
        case MonkeyBook::LOOKING:
            MenuKeys_get(pad, 0);
            if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
                if (!self->page.isLarge) {
                    sound = monkeyBook_stopLookingSound;
                    sound_play(sound);
                    self->stages.isLooking = false;
                    NamedLayout_showPartsLike(&self->stages.title, "sd_titile");
                    MonkeyList_makeTexts(&self->list);
                    self->list.skipsUnknown = false;
                    s32 next = MonkeyBook::CHOOSING_MONKEY;
                    *(s8 *)&self->list.isVisible = next;
                    self->step = next;
                    self->page.isVisible = false;
                }
            }
            StageChooser_update(&self->stages);
            MonkeyList_update(&self->list);
            MonkeyPage_update(&self->page);
            break;
        case MonkeyBook::UNUSED_3:
            break;
        case MonkeyBook::CLOSING:
            self->isActive = false;
            break;
        }
    }
}

struct LayoutCleanup {
    NamedLayout *layout;
    ~LayoutCleanup() { Layout_clear(layout); }
};

void NamedLayout_destruct(NamedLayout *self)
{
    LayoutCleanup base = {self};
    NamedLayout_free(self);
}

/* Frees the picture of the cursor; called by the destructor of the list. */
void bookCursor_free(BookCursorImage *image)
{
    Tim2_free(image);
}

/* ---- StageMonkeys: the file of a stage ------------------------------------------------------------------------------- */

static inline void deleteList(StageMonkeyList *list)
{
    if (list) {
        if (list->monkeys)
            _ZdaPv(list->monkeys);
        _ZdlPv(list);
    }
}

void StageMonkeys_free(StageMonkeys *self)
{
    if (self->isOpen) {
        StageMonkeys_release(self);
        deleteList(self->list);
        self->list = 0;
        self->isOpen = false;
    }
}

/*
 * Every frame: when the requested file is there, its texture is made and its name, such as "xxxxxwoods.tm2", gives the name of
 * the stage and with it the list of the monkeys. waits: loads everything at once first.
 */
void StageMonkeys_update(StageMonkeys *self, bool waits)
{
    char text[32];
    FileManager *files = fileReader();
    switch (self->state) {
    case StageMonkeys::IDLE:
        break;
    case StageMonkeys::LOADING:
        if (waits)
            FileReader_updateChunkFiles(files, 1);
        if (FileReader_getChunk(files, self->archive, self->stage)) {
            simd::Octaword name;
            FileReader buffer;
            FileReader *reader = &buffer;
            ArchiveReader_construct(reader, FileReader_getChunk(files, self->archive, self->stage));
            ArchiveReader_addResources(reader);
            TextureTable *textures = getTexDb();
            const char *letter = ArchiveReader_getTexture(reader, 0) + 5;
            char *out = text;
            while (*letter != '.' && *letter)
                *out++ = *letter++;
            *out = 0;
            makeName(&name, text);
            self->name = name;
            deleteList(self->list);
            StageMonkeyList *list = (StageMonkeyList *)_Znwj(sizeof(StageMonkeyList));
            StageMonkeyList_construct(list, &self->name);
            self->list = list;
            self->texture = TexDb_find(textures, ArchiveReader_getTexture(reader, 0));
            self->state = StageMonkeys::IDLE;
            ArchiveReader_destruct(reader);
        }
        break;
    }
}

/* ---- MonkeyPreview and MonkeyPage ------------------------------------------------------------------------------------ */

void MonkeyPreview_close(MonkeyPreview *self)
{
    if (self->isOpen && self->buffer) {
        Scene_removeSubScreen(SceneManager_find(getSceneManager(), &monkeyBook_worldName), &self->view);
        TexDb_removeAt(getTexDb(), self->texture, 0);
        self->texture = -1;
        MemoryManager_free(self->buffer);
        self->buffer = 0;
        self->isOpen = false;
    }
}

void MonkeyPage_close(MonkeyPage *self)
{
    if (self->isOpen) {
        MonkeyPage_removeTexts(self);
        NamedLayout_free(self);
        Ipicture_close(&self->images[0]);
        Ipicture_close(&self->images[1]);
        self->isOpen = false;
    }
}

static inline BookImage &image(MonkeyPage *self, s32 index)
{
    return self->images[index];
}

/* matching device: a counter with a constructor sets it to 0 before the low half of the address of the name. */
struct Counter {
    s32 value;
    Counter() : value(0) {}
};

/* Shows `marks` of the five marks of a row, "s_keikai_0" to "s_keikai_4". A macro, because the buffer belongs to the caller. */
#define DRAW_MARKS(self, row, marks)                                                    \
    do {                                                                                \
        const char *prefix = (row);                                                     \
        s32 count = (marks);                                                            \
        Counter mark;                                                                   \
        do {                                                                            \
            snprintf(name, sizeof(name), "%s%d", prefix, mark.value);                   \
            NamedLayout_setPicture(self, name, mark.value < count ? 1.0f : 0.0f);       \
            ++mark.value;                                                               \
        } while (mark.value < 5);                                                       \
    } while (0)

/*
 * Draws the picture of the stage, the monkey in front of it and what is known about it. In the steps before LOOKING it only
 * takes over a new picture of the stage as soon as it is ready.
 */
void MonkeyPage_draw(MonkeyPage *self)
{
    char name[32];
    char path[256];
    showText(self->nameText, self->isVisible);
    showText(self->noteText, self->isVisible);
    showText(self->birthdayText, self->isVisible);
    Ipicture_update(&self->images[0]);
    Ipicture_update(&self->images[1]);
    if (self->shownImage != self->nextImage && image(self, self->nextImage).isReady) {
        self->shownImage = self->nextImage;
        self->preview->isShown = true;
    }
    if (!self->isVisible)
        return;
    if (image(self, self->shownImage).isReady) {
#ifndef VERSION_SCPS_15096
        bool isNtsc = game_tvSystem == 0;
#endif
        if (self->isLarge) {
#ifdef VERSION_SCPS_15096
            MonkeyPreview *p = self->preview;
            p->x = 0x7000;
            p->y = 0x7200;
            p->width = 0x2000;
            p->height = 0x1C00;
#else
            u32 height = isNtsc ? 448 : 512;
            MonkeyPreview *p = self->preview;
            p->x = 0x7000;
            p->y = (2048 - height / 2) << 4;
            p->width = 0x2000;
            p->height = height << 4;
#endif
            hideText(self->nameText);
            hideText(self->noteText);
            hideText(self->birthdayText);
        } else {
#ifdef VERSION_SCPS_15096
            MonkeyPreview *p = self->preview;
            p->x = 0x7A00;
            p->y = 0x78C0;
            p->width = 0xC00;
            p->height = 0xA80;
#else
            u32 height = isNtsc ? 168 : 192;
            MonkeyPreview *p = self->preview;
            p->y = (2048 - height / 2 - (isNtsc ? 32 : 36)) << 4;
            p->x = 0x7A00;
            p->width = 0xC00;
            p->height = height << 4;
#endif
        }
        drawTexture(image(self, self->shownImage).texture, 0x7000, 0x7200, FULL, 0, 1, 0);
        MonkeyPreview *p = self->preview;
        if (p->buffer)
            drawTextureInSize(p->texture, p->x, p->y, p->width, p->height, p->color, -1, 14, 0);
    }
    if (self->info) {
        NamedLayout_setPicturesLike(self, "pants", monkeyPage_pantsPictures[self->info->pants]);
        NamedLayout_movePart(self, "pants", -0.06f, 0.0f);
        NamedLayout_movePart(self, "kougeki_spec", -0.05f, 0.0f);
        s32 attack = MonkeyDescription_getAbilityNumber(self->info);
        if (self->hidesAttack) {
            NamedLayout_hidePart(self, "kougeki_spec");
        } else {
            NamedLayout_showPart(self, "kougeki_spec");
            f32 u = monkeyPage_attackIcons[attack].u;
            f32 v = monkeyPage_attackIcons[attack].v;
            NamedLayout_setTextureRect(self, "kougeki_spec", u, v, u + 0.25f, v + 0.166667f);
        }
        if (self->info->isCharmed)
            NamedLayout_showPart(self, "sayaka");
        else
            NamedLayout_hidePart(self, "sayaka");
        NamedLayout_hidePart(self, "saru");
        DRAW_MARKS(self, "s_keikai_", self->info->alert);
        DRAW_MARKS(self, "s_subayasa_", self->info->speed);
        DRAW_MARKS(self, "s_kougeki_", self->info->aggression);
        DRAW_MARKS(self, "s_tanki_", self->info->temper);
    }

    NamedLayout_draw(self);
    NamedLayout_setPicturesLike(self, "film", self->filmTime);
    NamedLayout_setOpacityTimesLike(self, "arrow", self->arrowTime);
    NamedLayout_setScaleCenter(self, "scroll_anim", 0.5f, 0.0f);
    f32 size = 1.0f;
    f32 position = 0.0f;
    if (self->count) {
        size = 1.0f / self->count;
        position = (f32)self->index / self->count;
    }
    NamedLayout_setScale(self, "scroll_anim", 1.0f, size);
    NamedLayout_movePart(self, "scroll_anim", -0.001f, position * 0.3125f);
    /* For the developers: R3 saves the picture on the screen. */
    if (!game_buildKind && (pads_states[0].pressed & PAD_R3)) {
        sprintf(path, "capture/bookshot/%03d%c", self->monkey, self->isLarge ? 'z' : 'i');
        screenShot_save(path);
    }
}

/* Every frame of the step LOOKING. The preview becomes light within four frames, once isShown is set. */
void MonkeyPage_update(MonkeyPage *self)
{
    if (MenuKeys_get(menuKeys, 0) == MENU_SELECT)
        *(u8 *)&self->isLarge ^= 1;
    NamedLayout_advance(self);
    f32 time = self->filmTime + 1.0f;
    self->filmTime = time;
    if (time >= 241.0f)
        self->filmTime = time - 241.0f;
    f32 arrowTime = self->arrowTime + 1.0f;
    self->arrowTime = arrowTime;
    if (arrowTime >= 61.0f)
        self->arrowTime = arrowTime - 61.0f;
    MonkeyPreview *preview = self->preview;
    if (preview->isShown) {
        u32 color = preview->color + 0x202020;
        preview->color = color;
        if (color > FULL)
            preview->color = FULL;
    }
}

void MonkeyPage_removeTexts(MonkeyPage *self)
{
    removeText(self->nameText);
    removeText(self->noteText);
    removeText(self->birthdayText);
}

/* What the texts of this file have in common. They are invisible at first. */
static inline void prepareText(const s32 &text)
{
    TextLabel_setStays(SHandle_h2p(text), 1);
    TextLabel_setFadesIn(SHandle_h2p(text), 0);
    TextLabel_setInstant(SHandle_h2p(text), 1);
}

/*
 * Makes the texts for the present monkey: its name, the note about it and its birthday. The month and the
 * day stand in the order of the language.
 */
void MonkeyPage_makeTexts(MonkeyPage *self)
{
    char key[32];
    simd::Octaword style;
    s128 place;
    s128 notePlace;
    s128 size;
    s128 birthdayPlace;

    if (self->monkey >= 0) {
        MonkeyPage_removeTexts(self);
        snprintf(key, sizeof(key), "ape_name%d", self->monkey);
        simd::Octaword *nameStyle = &style;
        *nameStyle = monkeyPage_nameStyle;
        s32 text = text_create("monkeybook2", key, style);
        self->nameText = text;
        if (textExists(text)) {
            prepareText(self->nameText);
#ifdef VERSION_SCPS_15096
            TextLabel_setCentred(SHandle_h2p(self->nameText), 1);
            place = packVector(264.0f, 28.0f, 1.0f, 1.0f);
#else
            TextLabel_setCentred(SHandle_h2p(self->nameText), 0);
            place = packVector(176.0f, 28.0f, 1.0f, 1.0f);
#endif
            PLACE_LABEL(SHandle_h2p(self->nameText), place);
            TextLabel_setOpacity(SHandle_h2p(self->nameText), 0.0f);
        }
        snprintf(key, sizeof(key), "ape_note%d", self->monkey);
        style = monkeyPage_noteStyle;
        text = text_create("monkeybook2", key, style);
        self->noteText = text;
        if (textExists(text)) {
            prepareText(self->noteText);
            TextLabel_setCentred(SHandle_h2p(self->noteText), 1);
            notePlace = packVector(256.0f, 312.0f, 1.0f, 1.0f);
            PLACE_LABEL(SHandle_h2p(self->noteText), notePlace);
            TextLabel_setOpacity(SHandle_h2p(self->noteText), 0.0f);
        }
#ifdef VERSION_SCPS_15096
        {
            s32 day = self->info->birthDay;
            s32 month = self->info->birthMonth;
            snprintf(key, sizeof(key), monkeyPage_japaneseDate, month, day);
        }
#else
        switch (language_current) {
        case EDITION_JP: case EDITION_JP_DEMO:
            {
                s32 day = self->info->birthDay;
                s32 month = self->info->birthMonth;
                snprintf(key, sizeof(key), monkeyPage_japaneseDate, month, day);
            }
            break;
        case EDITION_US: case EDITION_US_DEMO:
            {
                s32 day = self->info->birthDay;
                s32 month = self->info->birthMonth;
                snprintf(key, sizeof(key), "%d/%d", month, day);
            }
            break;
        case EDITION_UK: case EDITION_DE: case EDITION_ES: case EDITION_FR: case EDITION_IT:
        case EDITION_UK_DEMO: case EDITION_DE_DEMO: case EDITION_ES_DEMO: case EDITION_FR_DEMO: case EDITION_IT_DEMO:
            {
                s32 month = self->info->birthMonth;
                s32 day = self->info->birthDay;
                snprintf(key, sizeof(key), "%d/%d", day, month);
            }
            break;
        case EDITION_KR:
            {
                s32 day = self->info->birthDay;
                s32 month = self->info->birthMonth;
                snprintf(key, sizeof(key), monkeyPage_koreanDate, month, day);
            }
            break;
        }
#endif
        text = text_createUtf8("monkeybook2", key);
        self->birthdayText = text;
        if (textExists(text)) {
            size = packVector(0.45f, 0.5f, 1.0f, 1.0f);
            TextLabel_setScale(SHandle_h2p(self->birthdayText), size);
            prepareText(self->birthdayText);
            birthdayPlace = packVector(380.0f, 112.0f, 1.0f, 1.0f);
            PLACE_LABEL(SHandle_h2p(self->birthdayText), birthdayPlace);
            TextLabel_setOpacity(SHandle_h2p(self->birthdayText), 0.0f);
        }
    }
}

/* ---- MonkeyList: the monkeys of a stage ------------------------------------------------------------------------------ */

void MonkeyList_close(MonkeyList *self)
{
    if (self->isOpen) {
        MonkeyList_removeTexts(self);
        Tim2_free(&self->cursorImage);
        Model *figure = self->figure;
        if (figure) {
            Puppet_destruct(figure);
            _ZdlPv(figure);
        }
        s32 slot = self->slot;
        self->figure = 0;
        if (slot >= 0) {
            MonkeyModels *models = &self->models;
            MonkeyPacks_isLoaded(models, slot, 1);
            if (MonkeyPacks_getPuppet(models, self->slot))
                MonkeyPacks_deletePuppet(models, self->slot);
            MonkeyPacks_release(models, self->slot);
            self->slot = -1;
        }
        MonkeyPacks_close(&self->models);
        NamedLayout_free(self);
        SceneCamera_centerOnScreen(D_0064943C);
        self->isOpen = false;
    }
}

/* Where the bar behind the chosen row is, in parts of the height of the screen. */
#ifdef VERSION_SCPS_15096
#define ROW_HEIGHT 0.06f
#else
#define ROW_HEIGHT 0.0605f
#endif
#define FIRST_ROW 0.27f

/*
 * Draws both models of the chosen monkey, and in the step CHOOSING_MONKEY the list beside a small preview. The camera of the
 * game is set for the figure beside the list.
 */
void MonkeyList_draw(MonkeyList *self)
{
    MonkeyList_showTexts(self);
    if (self->loadedMonkey >= 0) {
        if (self->figure)
            Puppet_preDraw(self->figure);
        Model *model = MonkeyPacks_getPuppet(&self->models, self->slot);
        if (model) {
            Puppet_preDraw(model);
            if (monkeyBook_hasShadow(self->monkey)) {
                BookMatrix place;
                simd::Octaword joint;
                Puppet_getNodeMatrixByName(&place, model, joint = monkeyList_shadowJoint);
                s128 body = place.position;
                place = *Puppet_getMatrix(model);
                place.position = m2c_ee_vec4_bits(getX(body), getY(place.position) - 0.5f, getZ(body), 1.0f);
                shadow_addAt(&place, 5.0f, 0.8f);
                shadow_setClipFar(1.0e7f);
            }
        }
    }

    Camera *camera = D_0064943C;
    SceneCamera_lookAt(camera, m2c_ee_vec4_bits(0.0f, 6.0f, 60.0f, 1.0f), m2c_ee_vec4_bits(0.0f, 6.0f, 0.0f, 1.0f),
                  downwards(), 0.0f);
    SceneCamera_setPlaceOnScreen(camera, 0x200, -0x40);
    if (self->isVisible) {
        SceneCamera_setPlaceOnScreen(camera, 0xA8, -0x20);
        NamedLayout_draw(self);
        if (self->stage) {
            UiSprite *cursor = self->cursor;
            cursor->flags |= 1;
            Sprite_setPriority(cursor, 0, 1);
            self->cursor->left = 0.1f;
            self->cursor->top = (self->index - self->top) * ROW_HEIGHT + FIRST_ROW;
        }
        MonkeyPreview *preview = self->preview;
        preview->x = 0x9700;
        preview->y = 0x7880;
        preview->width = 0x800;
        preview->height = 0x700;
        if (preview->buffer)
            drawTextureInSize(preview->texture, preview->x, preview->y, preview->width, preview->height,
                          preview->color, -1, 14, 0);
        NamedLayout_setScaleCenter(self, "scroll_anim", 0.5f, 0.0f);
        f32 size = 1.0f;
        f32 position = 0.0f;
        if (self->stage) {
            s32 count = self->stage->count;
            if (count >= MonkeyList::ROWS + 1)
                size = 7.0f / count;
            position = (f32)self->top / count;
        }
        NamedLayout_setScale(self, "scroll_anim", 1.0f, size);
        NamedLayout_movePart(self, "scroll_anim", 0.0f, position * 0.4464f);
    }
}

/* What MonkeyList_update needs for new models. */
struct ModelWork {
    simd::Octaword name, figureMotion, texture, motion;
    BookPlacement placement;
};

/*
 * Every frame of the last two steps: UP and DOWN choose a monkey while nothing is loaded. Then the file of the chosen monkey is
 * loaded, and when it is there, its two models are made: one stands in the picture of the stage, the other beside the list.
 * While the file is on its way the preview is black.
 */
void MonkeyList_update(MonkeyList *self)
{
    ModelWork work;
    NamedLayout_advance(self);
    if (!self->stage)
        return;
    s32 count = self->stage->count;
    if (!count)
        return;

    MenuPad *pad = menuKeys;
    s32 before = self->index;
    bool isLoading = false;
    if (self->slot >= 0)
        isLoading = !MonkeyPacks_isLoaded(&self->models, self->slot, 0);
    /* matching device: make a word of the flag in t4 before both questions for the input. */
    register bool isWaiting asm("t4") = isLoading || isUnpacking(self->page);
    s32 isBusy = isWaiting;
    if (!isBusy && MenuKeys_get(pad, 4) == MENU_UP) {
        if (self->skipsUnknown) {
            for (s32 i = self->index - 1; i >= 0; i--) {
                if (isCaught(self->stage->monkeys[i].number)) {
                    self->index = i;
                    break;
                }
            }
        } else {
            self->index--;
        }
    }
    if (!isBusy && MenuKeys_get(pad, 4) == MENU_DOWN) {
        if (self->skipsUnknown) {
            for (s32 i = self->index + 1; i < count; i++) {
                if (isCaught(self->stage->monkeys[i].number)) {
                    self->index = i;
                    break;
                }
            }
        } else {
            self->index++;
        }
    }
    if (self->index < 0)
        self->index = 0;
    if (self->index >= count)
        self->index = count - 1;

    if (self->loadedMonkey < 0) {
        self->loadedMonkey = self->stage->monkeys[self->index].number;
        self->slot = MonkeyPacks_request(&self->models, self->loadedMonkey);
    } else {
        s32 number = self->stage->monkeys[self->index].number;
        if (MonkeyPacks_isLoaded(&self->models, self->slot, 0)) {
            if (self->loadedMonkey == number) {
                Model *model = MonkeyPacks_getPuppet(&self->models, self->slot);
                if (!model) {
                    if (!self->figure) {
                        makeName(&work.name, "default");
                        Model *figure = MonkeyPacks_makePuppet(&self->models, self->slot, work.name);
                        self->figure = figure;
                        figure->waitsForMotion = false;
                        MonkeyPacks_getMotionName(&work.figureMotion, &self->models, self->slot, 1);
                        if (Puppet_setMotion(figure, work.figureMotion, 0, 0, 0.0f))
                            Puppet_applyMotions(figure);
                        Puppet_getMotionLength(figure, 0, 0);
                        self->figure->unknown_11D = false;
                        work.name = monkeyList_figureNewTexture;
                        /* matching device: __builtin_memcpy orders the two copies. */
                        __builtin_memcpy(&work.texture, &monkeyList_figureOldTexture, sizeof(simd::Octaword));
                        Puppet_replaceTexture(self->figure, work.texture, work.name);
                        Model *target = self->figure;
                        f32 scale = getMonkeyScale();
                        *(s128 *)&target->scale = packVector(scale, scale, scale, 0.0f);
                        Puppet_createSimulations(self->figure);
                        self->figure->unknown_AC = false;
                        if (!self->showsAll && !isCaught(number))
                            Puppet_setFog(self->figure, packVector(0, 0, 0, 1), 1.0f);
                    }
                    model = MonkeyPacks_createPuppet(&self->models, self->slot, &monkeyBook_worldName);
                    model->waitsForMotion = false;
                    MonkeyPacks_getMotionName(&work.motion, &self->models, self->slot, 0);
                    if (Puppet_setMotion(model, work.motion, 0, 0, 0.0f))
                        Puppet_applyMotions(model);
                    Puppet_getMotionLength(model, 0, 0);
                    model->unknown_121 = false;
                    model->unknown_11D = false;
                    /* matching device: keeps the opposite order of the two names. */
                    __builtin_memcpy(&work.texture, &monkeyList_modelNewTexture, sizeof(simd::Octaword));
                    work.name = monkeyList_modelOldTexture;
                    Puppet_replaceTexture(model, work.name, work.texture);
                    f32 scale = getMonkeyScale();
                    *(s128 *)&model->scale = packVector(scale, scale, scale, 0.0f);
                    Puppet_createSimulations(model);
                    model->unknown_AC = false;
                    BookPlacement_construct(&work.placement);
                    void *text = MonkeyPacks_getXmlData(&self->models, 0);
                    s32 size = MonkeyPacks_getXmlSize(&self->models, 0);
                    XmlReader_parse(&work.placement, text, size, 1);
                    BookPlacement_applyToModel(&work.placement, model, 0);
                    MonkeyPreview *preview = self->preview;
                    s128 target = work.placement.target;
                    *(s128 *)&preview->eye = *(s128 *)&work.placement.eye;
                    *(s128 *)&preview->target = target;
                    preview->roll = work.placement.roll;
                    void *picture = MonkeyPacks_getIpcData(&self->models, 0);
                    if (picture)
                        MonkeyPage_loadPicture(self->page, picture);
                    work.placement.vtable = BookPlacement_vtable;
                    XmlReader_destruct_base(&work.placement);
                }
                Puppet_update(model);
                Puppet_updateSimulations(model);
                if (self->figure) {
                    Puppet_update(self->figure);
                    Puppet_updateSimulations(self->figure);
                }
            } else {
#ifdef VERSION_SCPS_15096
                if (MonkeyPacks_getPuppet(&self->models, self->slot)) {
                    Model *figure = self->figure;
                    if (figure) {
                        Puppet_destruct(figure);
                        _ZdlPv(figure);
                    }
                    self->figure = 0;
                    MonkeyPacks_deletePuppet(&self->models, self->slot);
                }
                MonkeyPacks_release(&self->models, self->slot);
                self->loadedMonkey = number;
#else
                MonkeyList_removeModel(self);
                self->loadedMonkey = number;
#endif
                self->slot = MonkeyPacks_request(&self->models, number);
            }
        }
    }

    if (before != self->index) {
        work.texture = monkeyList_moveSound;
        sound_play(work.texture);
        self->monkey = self->stage->monkeys[self->index].number;
        MonkeyPage *page = self->page;
        page->monkey = self->monkey;
        page->info = MonkeyDB_find(page->database, page->monkey);
        MonkeyPage_makeTexts(page);
        s32 total = self->stage->count;
        MonkeyPage *updated = self->page;
        s32 index = self->index;
        updated->count = total;
        updated->index = index;
        updated->hidesAttack = self->hidesAttack;
        self->preview->color = BLACK;
        self->preview->isShown = false;
    }
    s32 oldTop = self->top;
    if (self->index < self->top)
        self->top = self->index;
    if (self->index - MonkeyList::ROWS >= self->top)
        self->top = self->index - (MonkeyList::ROWS - 1);
    if (oldTop != self->top)
        MonkeyList_makeTexts(self);
}

#ifndef VERSION_SCPS_15096
/* Frees both models and the file of the present monkey. In the Japanese version it is a part of MonkeyList_update. */
void MonkeyList_removeModel(MonkeyList *self)
{
    MonkeyModels *models = &self->models;
    s32 slot = self->slot;
    if (slot >= 0) {
        if (MonkeyPacks_getPuppet(models, slot)) {
            Model *figure = self->figure;
            if (figure) {
                Puppet_destruct(figure);
                _ZdlPv(figure);
            }
            self->figure = 0;
            MonkeyPacks_deletePuppet(models, self->slot);
        }
        MonkeyPacks_release(models, self->slot);
        self->slot = -1;
        self->loadedMonkey = -1;
    }
}
#endif

/* The texts are seen while isVisible is set. */
void MonkeyList_showTexts(MonkeyList *self)
{
    for (s32 i = 0; i < MonkeyList::ROWS; i++) {
        showText(self->rows[i].nameText, self->isVisible);
        showText(self->rows[i].roleText, self->isVisible);
    }
}

void MonkeyList_removeTexts(MonkeyList *self)
{
    for (s32 i = 0; i < MonkeyList::ROWS; i++) {
        removeText(self->rows[i].nameText);
        removeText(self->rows[i].roleText);
    }
}

/* The later versions have narrower letters and another place for the names. */
#ifdef VERSION_SCPS_15096
#define LETTER_WIDTH 0.6f
#define LETTER_HEIGHT 0.73f
#define NAME_X 206.0f
#else
#define LETTER_WIDTH 0.35f
#define LETTER_HEIGHT 1.0f
#define NAME_X 196.0f
#endif

/* Makes the texts of the seven rows from `top` on: the role of the monkey on the left, its name on the right. */
void MonkeyList_makeTexts(MonkeyList *self)
{
    char key[32];
    simd::Octaword style, nameStyle;
    s32 i, row;
    if (self->stage) {
        MonkeyList_removeTexts(self);
        for (i = self->top, row = 0; i < self->stage->count && row < MonkeyList::ROWS; i++, row++) {
            s32 number = self->stage->monkeys[i].number;
            MonkeyList::Row *line = &self->rows[row];
            if (self->showsAll || isCaught(number)) {
                sprintf(key, "ape_name%d", number);
                makeName(&nameStyle, "default");
                line->nameText = text_create("monkeybook2", key, nameStyle);
            } else {
                makeName(&style, "default");
                line->nameText = text_create("monitor", "unknown_monkey", style);
            }
            if (textExists(line->nameText)) {
                TextLabel_setScale(SHandle_h2p(line->nameText), m2c_ee_vec4_bits(LETTER_WIDTH, LETTER_HEIGHT, 1.0f, 1.0f));
                prepareText(line->nameText);
                PLACE_LABEL(SHandle_h2p(line->nameText), m2c_ee_vec4_bits(NAME_X, row * 27.0f + 120.0f, 1.0f, 1.0f));
                TextLabel_setOpacity(SHandle_h2p(line->nameText), 0.0f);
            }
            sprintf(key, "ape_role%d", number);
            makeName(&style, "default");
            line->roleText = text_create("monkeybook2", key, style);
            if (textExists(line->roleText)) {
                TextLabel_setScale(SHandle_h2p(line->roleText), m2c_ee_vec4_bits(LETTER_WIDTH, LETTER_HEIGHT, 1.0f, 1.0f));
                prepareText(line->roleText);
                PLACE_LABEL(SHandle_h2p(line->roleText), m2c_ee_vec4_bits(56.0f, row * 27.0f + 120.0f, 1.0f, 1.0f));
                TextLabel_setOpacity(SHandle_h2p(line->roleText), 0.0f);
            }
        }
    }
}

/* ---- StageChooser ---------------------------------------------------------------------------------------------------- */

void StageChooser_close(StageChooser *self)
{
    if (self->isOpen) {
        NamedLayout_free(&self->title);
        NamedLayout_free(&self->names);
        NamedLayout_free(&self->help);
        for (s32 i = 0; i < StageChooser::FILES; i++) {
            StageMonkeys *file = &self->files[i];
            StageMonkeys_update(file, true);
            StageMonkeys_free(file);
        }
        self->isOpen = false;
    }
}

/*
 * Every frame: LEFT and RIGHT (or L1, L2, R1, R2) begin to load the next stage, but not while the file or the picture of a monkey
 * is loaded. A stage that is still loading does not stop them. The list is empty until the file of the stage is there.
 */
void StageChooser_update(StageChooser *self)
{
    s32 stage = presentFile(self)->stage;
    s32 way = 0;
    MenuPad *pad = menuKeys;

    if (!isListBusy(self->list)) {
        if (MenuKeys_get(pad, 4) == MENU_LEFT || MenuKeys_get(pad, 4) == MENU_PAGE_LEFT)
            way = bookStage_findNext(stage, 0) - stage;
        if (MenuKeys_get(pad, 4) == MENU_RIGHT || MenuKeys_get(pad, 4) == MENU_PAGE_RIGHT)
            way = bookStage_findNext(stage, 1) - stage;
    }
    if (way) {
        stage += way;
        simd::Octaword sound;
        sound = stageChooser_moveSound;
        sound_play(sound);
        s32 next = self->current;
        next++;
        if (!(next < StageChooser::FILES))
            next = 0;
        if (StageMonkeys_request(&self->files[next], stage)) {
            self->current = next;
            StageChooser_showNames(self, stage);
            MonkeyList_setStage(self->list, 0, 0);
#ifdef VERSION_SCPS_15096
            MonkeyPreview *preview = self->list->preview;
            preview->isShown = 0;
            preview->color = BLACK;
#else
            MonkeyList *list = self->list;
            MonkeyPreview *preview = list->preview;
            preview->color = BLACK;
            preview->isShown = 0;
            MonkeyList_removeModel(list);
#endif
            self->isLoading = true;
        }
    }
    /* matching device: called as a function that returns a bool. */
    self->list->showsAll = ((bool (*)(u32))bookStage_isRevealed)(presentFile(self)->stage);
    self->list->hidesAttack = bookStage_isBoss(presentFile(self)->stage);
    if (self->isLoading) {
        if (isLoaded(&self->files[self->current])) {
            MonkeyList_setStage(self->list, presentList(self), self->isLooking);
            self->isLoading = false;
        }
    }
    for (s32 i = 0; i < StageChooser::FILES; i++)
        StageMonkeys_update(&self->files[i], false);
    NamedLayout_advance(&self->title);
    NamedLayout_advance(&self->names);
    NamedLayout_advance(&self->help);
}

/* ---- Opening the book -------------------------------------------------------------------------------------------------- */

/*
 * The first draw or update loads everything: the descriptions and the texts of the monkeys, the layouts and the archive with
 * the stages. All parts are opened and the book begins with the choice of the stage. Later calls do nothing.
 */
void MonkeyBook_open(MonkeyBook *self)
{
    FileReader reader __attribute__((aligned(16)));
    FileSet set;
    if (!self->isOpen) {
        self->unknown_08 = 0;
        StageChooser *stages = &self->stages;
        self->step = MonkeyBook::CHOOSING_STAGE;
        Scene_addDefaultLights(SceneManager_create(getSceneManager(), &monkeyBook_worldName));
        Scene_addDefaultLights(SceneManager_getFirst(getSceneManager()));
        FileManager *files = fileReader();
        FileList_construct(&set);
        FileReader_load(files, "/etc/monkeybook/monkeydb.xml.sz", FileReader_getDefaultAllocator(files), 0);
        FileReader_listDirectory(files, &set, "/etc/monkeybook", "xml");
        MonkeyDB *database = (MonkeyDB *)_Znwj(sizeof(MonkeyDB));
        s32 data = FileList_findData(&set, "monkeydb");
        MonkeyDB_construct(database, data, FileList_findSize(&set, "monkeydb"), 1);
        self->database = database;
        FileReader_free(files, "/etc/monkeybook/monkeydb.xml");
        FileReader_load(files, "/etc/monkeybook/monkeytext.bin.sz", FileReader_getDefaultAllocator(files), 0);
        FileReader_listDirectory(files, &set, "/etc/monkeybook", "bin");
        s32 texts = FileList_findData(&set, "monkeytext");
        text_addFile(texts, FileList_findSize(&set, "monkeytext"), "monkeybook2", 2);
        PackageReader_construct(&reader, FileReader_load(files, "/etc/monkeybook/viewer/ui.pck.sz", FileReader_getDefaultAllocator(files), 0));
        PackageReader_addResources(&reader);
        PackageReader_destruct(&reader);
        self->stageArchive = FileReader_openChunkFile(files, "/etc/monkeybook/viewer/stage_tm2.bin", FileReader_getDefaultAllocator(fileReader()), 0x40, -1, -1);
        FileReader_updateChunkFiles(files, 1);
        FileGroup *group = FileReader_getChunkFileHead(files, self->stageArchive);
        FileReader_setChunkSize(files, self->stageArchive, group->first, 2, group->count);
        spriteLayers_create(TITLE_LAYER, 0x40, 0x40);
        spriteLayers_create(LIST_LAYER, 0x40, 0x40);
        StageChooser_open(stages, self->stageArchive, "/etc/monkeybook/viewer", TITLE_LAYER);
        MonkeyList_open(&self->list, "/etc/monkeybook/viewer", LIST_LAYER);
        MonkeyPage_open(&self->page, "/etc/monkeybook/viewer", LIST_LAYER, self->database);
        MonkeyPreview_open(&self->preview, 512, 448);
        StageChooser_showNames(stages, 0);
        self->isOpen = true;
        self->waitTime = 1.0f;
        screenFade_fromBlack(0.5f);
        FileList_destruct(&set);
    }
}

/* Gives the texture and the file of the stage back. */
void StageMonkeys_release(StageMonkeys *self)
{
    if (self->archive >= 0 && self->stage >= 0) {
        FileManager *files = fileReader();
        if (self->texture >= 0) {
            FileReader reader;
            ArchiveReader_construct(&reader, FileReader_getChunk(files, self->archive, self->stage));
            ArchiveReader_removeResources(&reader);
            self->texture = -1;
            ArchiveReader_destruct(&reader);
        }
        FileReader_releaseChunk(files, self->archive, self->stage);
        self->stage = -1;
    }
}

/* Begins to load the file of a stage. Returns 0, and does nothing, while another one is on its way. */
s32 StageMonkeys_request(StageMonkeys *self, s32 stage)
{
    s32 result = 0;
    if (self->state == StageMonkeys::IDLE) {
        if (self->stage != stage) {
            FileManager *files = fileReader();
            StageMonkeys_release(self);
            self->stage = stage;
            FileReader_requestChunk(files, self->archive, stage);
            self->state = StageMonkeys::LOADING;
        }
        result = 1;
    }
    return result;
}

/* Makes the texture and lets the scene "monkeybook" draw into it. width, height: pixels. */
void MonkeyPreview_open(MonkeyPreview *self, s32 width, s32 height)
{
    char name[32];
    if (!self->isOpen && !self->buffer) {
        void *buffer = MemoryManager_allocate(tim2_getSize(width, height), "monkeybook tim2 buffer",
                                     "void <unnamed>::MonkeyScreen::initialize(int, int)");
        self->buffer = buffer;
        tim2_writeHeader(buffer, width, height);
        snprintf_pointer(name, sizeof(name), "tim2_%08x", self->buffer);
        self->texture = TexDb_add(getTexDb(), name, self->buffer, 0);
        Scene_addSubScreen(SceneManager_find(getSceneManager(), &monkeyBook_worldName), &self->view);
        self->isOpen = true;
        self->y = 0;
        self->width = 0;
        self->color = BLACK;
        self->height = 0;
        self->isShown = false;
        self->x = 0;
    }
}

static inline bool isAtEnd(const EntryList &list, s32 count)
{
    return list.index >= count;
}

/* Loads the layout "sd_film" with the frame around the picture and the marks. No monkey is chosen yet. */
void MonkeyPage_open(MonkeyPage *self, const char *folder, s32 layer, MonkeyDB *database)
{
    if (!self->isOpen) {
        FileReader reader;
        EntryList entries;
        FileSet files;
        self->isVisible = false;
        self->isLarge = false;
        NamedLayout_load(self, folder, "sd_film", layer);
        _ZN8Ipicture10initializeEii(&self->images[0], 512, 448);
        _ZN8Ipicture10initializeEii(&self->images[1], 512, 448);
        self->shownImage = 0;
        self->nextImage = 0;
        FileList_construct(&files);
        FileReader_listDirectory(fileReader(), &files, folder, "pck");
        PackageReader_construct(&reader, FileList_findData(&files, "ui"));
        PackageSection_construct(&entries);
        entries.index = 0;
        PackageReader_getSection(&reader, "ipc", &entries);
        /* matching device: a loop, although only the first entry is used. */
        while (!isAtEnd(entries, PackageSection_getCount(&entries))) {
            self->unknown_A0 = PackageSection_getEntry(&entries, entries.index)->value;
            break;
        }
        PackageSection_destruct(&entries);
        self->isPlaying = 1;
        self->stillTracks |= TRACK_OPACITY | TRACK_PICTURE;
        self->end = 91.0f;
        NamedLayout_visitParts(self);
        self->isOpen = true;
        self->database = database;
        self->monkey = -1;
        self->filmTime = 0;
        self->arrowTime = 0;
        self->count = 0;
        self->index = 0;
        self->info = 0;
        PackageReader_destruct(&reader);
        FileList_destruct(&files);
    }
}

enum {
    CURSOR_WIDTH = 0x120,
#ifdef VERSION_SCPS_15096
    CURSOR_HEIGHT = 0x20
#else
    CURSOR_HEIGHT = 0x28
#endif
};

/* Loads the layout "sd_scroll" and makes the bar behind the chosen row, a picture of one color. */
void MonkeyList_open(MonkeyList *self, const char *folder, s32 layer)
{
    if (!self->isOpen) {
        self->isVisible = false;
        NamedLayout_load(self, folder, "sd_scroll", layer);
        MonkeyPacks_open(&self->models, 1, 1);
        _ZN4Tim211initialize2EiiPKc(&self->cursorImage, CURSOR_WIDTH, CURSOR_HEIGHT, "monkeybook_cursor");
        FlushCache(0);
        s32 left = CURSOR_WIDTH * CURSOR_HEIGHT - 1;
        u32 pixel = self->cursorImage.pixels | 0x20000000;      /* past the cache */
        do {
            left -= 1;
            *(u32 *)pixel = 0x8000FFFF;     /* yellow */
            pixel += 4;
        } while (left >= 0);
        s32 none = -1;

        self->isPlaying = 1;
        self->stillTracks |= TRACK_PLACE | TRACK_PICTURE | TRACK_SCALE;
        NamedLayout_visitParts(self);
        UiSprite *created = spriteLayers_newSprite(layer);
        self->cursor = created;
        created->mode = 5;
        created->flags &= ~1;
        UiSprite *cursor = self->cursor;
        cursor->scaleX = 1.0f;
        cursor->scaleZ = 1.0f;
        cursor->scaleY = 0.75f;
        Sprite_setTexture(self->cursor, spriteLayers_addTexture(layer, "monkeybook_cursor"), none, none);
        if (self->stage != 0) {
            UiSprite *shown = self->cursor;
            shown->flags |= 1;
            Sprite_setPriority(shown, 0, 1);
            UiSprite *placed = self->cursor;
            placed->left = 0.1f;
            placed->top = (f32)(self->index - self->top) * ROW_HEIGHT + FIRST_ROW;
        }
        self->isOpen = true;
        self->monkey = none;
        self->index = none;
        self->top = 0;
        self->stage = 0;
        /* matching device: writes these before the last two. */
        asm volatile("" : : "m"(self->stage) : "memory");
        self->slot = none;
        self->loadedMonkey = none;
    }
}

/*
 * The list gets the monkeys of a stage, or null while they are loaded. onlyCaught: it begins at the first caught monkey, as only
 * those can be looked at.
 */
void MonkeyList_setStage(MonkeyList *self, StageMonkeyList *stage, s32 onlyCaught)
{
    self->stage = stage;
    s32 searches = onlyCaught & 0xFF;
    self->top = 1;
    self->index = 0;
    if (stage != 0) {
        if (searches != 0) {
            s32 i = 0;
            if (stage->count > 0) {
            next:
                StageMonkeyList *list = self->stage;
                s32 number = *(s32 *)(i * sizeof(StageMonkey) + (u8 *)list->monkeys);
                if (playerStatus.caught[number]) {
                    self->monkey = number;
                    self->top = i + 1;
                    self->index = i;
                } else {
                    i += 1;
                    if (i < list->count)
                        goto next;
                }
            }
        }
        MonkeyPage *page = self->page;
        s32 chosen = *(s32 *)(self->index * sizeof(StageMonkey) + (u8 *)self->stage->monkeys);
        page->monkey = chosen;
        page->info = MonkeyDB_find(page->database, chosen);
        MonkeyPage_makeTexts(page);
        MonkeyPage *updated = self->page;
        s32 count = self->stage->count;
        s32 index = self->index;
        bool hidesAttack = self->hidesAttack;
        updated->count = count;
        updated->index = index;
        updated->hidesAttack = hidesAttack;
    }
}

/* Loads the layouts with the names and the help, and begins to load the first stage. layer: for all three. */
void StageChooser_open(StageChooser *self, s32 archive, const char *folder, s32 layer)
{
    simd::Octaword none;
    s32 i;
    NamedLayout *help;
    NamedLayout *title;
    StageChooser *moved;
    NamedLayout *names;

    if (!self->isOpen) {
        {
            s32 first = 0;          /* matching device: a variable for the 0 */
            self->current = first;
        }
        i = 0;
        do {
            /* matching device: the address of the chooser, moved by whole files. */
            moved = (StageChooser *)((u8 *)self + i * 0x50);
            i += 1;
            if (!*(u8 *)&moved->files[0].isOpen) {
                moved->files[0].state = StageMonkeys::IDLE;
                moved->files[0].stage = -1;
                moved->files[0].texture = -1;
                moved->files[0].archive = archive;
                makeName(&none, 0);
                moved->files[0].isOpen = true;
                moved->files[0].name.lo = none.lo;
                /* matching device: both halves go through the same register. */
                asm volatile("");
                moved->files[0].name.hi = none.hi;
            }
        } while (i < StageChooser::FILES);
        title = &self->title;
        names = &self->names;
        help = &self->help;
        StageMonkeys_request((StageMonkeys *)((u8 *)self + self->current * 0x50 + 0x10), 0);
        NamedLayout_load(title, folder, "sd_title", layer);
        NamedLayout_load(names, folder, "sd_ch_stage", layer);
        NamedLayout_load(help, folder, "sd_help", layer);
        self->title.isPlaying = 1;
        NamedLayout_visitParts(title);
        self->names.isPlaying = 1;
        self->names.stillTracks |= TRACK_PLACE | TRACK_PICTURE | TRACK_SCALE;
        NamedLayout_visitParts(names);
        self->help.stillTracks |= TRACK_OPACITY | TRACK_PICTURE;
        NamedLayout_hidePartsLike(help, "return");
        NamedLayout_hidePart(help, "buttonSelect");
        NamedLayout_visitParts(help);
        self->help.loops = false;
        self->help.isPlaying = 1;
        NamedLayout_setPicturesLike(help, "decide", 1.0f);
        NamedLayout_setPicturesLike(help, "cancel", 1.0f);
        NamedLayout_setPicturesLike(help, "return", 0.0f);
        self->isLoading = true;
        self->color = FULL;
        StageChooser_showNames(self, 0);
        self->isOpen = true;
    }
}

/* Shows the name of the stage and those of its neighbours with an arrow, if there are any. The pictures follow each other. */
void StageChooser_showNames(StageChooser *self, s32 stage)
{
    f32 picture;
    s32 before;
    const char *arrowRight;
    s32 next;
    NamedLayout *names;
    picture = (f32)stage;
    names = &self->names;
    NamedLayout_setPicturesLike(names, "stage_ch", picture);
    NamedLayout_setPicturesLike(names, "stage_titile", picture);
    before = bookStage_findNext(stage, 0);
    if (stage == before) {
        NamedLayout_hidePartsLike(names, "ch_r");
        NamedLayout_hidePartsLike(names, "arrowLeft");
    } else {
        NamedLayout_showPartsLike(names, "ch_r");
        NamedLayout_showPartsLike(names, "arrowLeft");
        NamedLayout_setPicturesLike(names, "ch_r", (f32)before);
    }
    next = bookStage_findNext(stage, 1);
    if (stage == next) {
        NamedLayout_hidePartsLike(names, "ch_l");
        NamedLayout_hidePartsLike(names, "arrowRight");
    } else {
        arrowRight = "arrowRight";
        NamedLayout_showPartsLike(names, "ch_l");
        NamedLayout_showPartsLike(names, arrowRight);
        NamedLayout_setPicturesLike(names, "ch_l", (f32)next);
    }
}
}
