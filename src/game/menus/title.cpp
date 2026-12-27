/*
 * The title and its menu. The task "GameTitle" (Title_run) is the course of everything; the tasks of the three menus,
 * the backdrop, the logo and the camera follow after it. title.h has the steps, the slots of the pictures and the fields.
 */
#include "game/menus/title.h"
#include "demo_disc.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0, the constant (0, 0, 0, 1) of the vector unit, gives the parts of unit vectors. */
register Vec unit asm("vf0");

/* matching device: plain quadwords. A class with a vector member shares its stack slot with every other type. */
typedef s128 Q;

/* One float of a Vec4, to be read and written. */
struct Vec4Lane {
    /* matching device: a const member keeps each lane in a stack slot of its own. */
    Vec4 *const p;
    s32 index;
    Vec4Lane(Vec4 *p, s32 i) : p(p), index(i) {}
    operator f32() const;
    void operator=(f32) const;
    void set(f32) const;
};
inline Vec4Lane Vec4::operator[](s32 i) { return Vec4Lane(this, i); }

extern "C" {
u128 simd_Vector_with(u128, s32, f32);
f32 simd_Vector_get(u128, s32);
}

inline Vec4Lane::operator f32() const
{
    u128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(p->quad));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void Vec4Lane::operator=(f32 f) const
{
    p->quad = simd_Vector_with(p->quad, index, f);
}

inline void Vec4Lane::set(f32 value) const
{
    u128 old = p->quad;
    Pair mask, word;
    s32 shift = 16 - index * 4;
    /* matching device: build a mask with only its low word set. */
    asm("por %0,$0,$0\n\tlui %0,0xffff\n\tdsrl32 %0,%0,0" : "=r"(mask));
    /* matching device: clear all but the low word before the lane shift. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the value and mask by the same lane count. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    p->quad = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)old, mask), word);
}

struct Matrix {
    Q x, y, z, w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix &operator=(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; return *this; }
};
/* A name: up to 31 letters in two registers. */
/* matching device: the constant names are plain data, so the compiler knows they never change. */
struct NameData { s128 lo, hi; };
/* matching device: the text member makes a Name copy conflict with every other memory access. */
struct Name {
    union {
        char text[32];
        struct { s128 lo, hi; };
    };
    Name() {}
    Name(const NameData &o) : lo(o.lo), hi(o.hi) {}
    Name(const Name &o) : lo(o.lo), hi(o.hi) {}
    Name &operator=(const Name &o) { lo = o.lo; hi = o.hi; return *this; }
};
/* matching device: const members keep this copy in a stack slot of its own. */
struct Key {
    const s128 lo, hi;
    Key(Name o) : lo(o.lo), hi(o.hi) {}
};
struct NameList { const char *name[4]; };
/* What a ray hit. */
struct Hit { Q point, normal; u8 pad20[0xC]; bool hit; };
struct Table;

/* The layers of sprites. */
enum {
    TITLE_LAYER_BACK = 1,          /* the pointers, the picture "pro" */
    TITLE_LAYER_MENU = 3,          /* the logo and the menus */
    TITLE_LAYER_UNUSED = 6,
    TITLE_LAYER_SHADE = 32,
    TITLE_LAYER_PATTERN = 33
};

/* The constructors never throw. */
extern "C" {
void PackDirectory_construct(void *, const char *) throw();
void TextEditor_construct(void *);
void MenuPointer_construct(void *) throw();
void MenuPointer_destruct(void *);
void PackDirectory_destruct(void *);
void Puppet_destruct(void *);
void GameLayoutSet_construct(void *);
void GameLayoutSet_destruct(void *);
void TextMenu_construct(void *);
void TextMenu_destruct(void *);
}

inline Archive::Archive(const char *path) { PackDirectory_construct(this, path); }
inline Archive::~Archive() { PackDirectory_destruct(this); }
inline Puppet::~Puppet() { Puppet_destruct(this); }
inline TitlePointer::TitlePointer() { MenuPointer_construct(this); }
inline TitlePointer::~TitlePointer() { MenuPointer_destruct(this); }
inline TitlePictures::~TitlePictures() { GameLayoutSet_destruct(this); }
inline TitleGrid::~TitleGrid() { TextMenu_destruct(this); }

struct TwoPads { PadState first, second; };

static inline bool isHeld(const PadState &pad, u32 mask) { return (pad.held & mask) != 0; }
static inline bool wasPressed(const PadState &pad, u32 mask) { return (pad.pressed & mask) != 0; }

/* Starts the animation of a slot anew. */
static inline void restart(UiSlots &slots, s32 slot, s32 mode)
{
    slots.time[slot] = 0.0f;
    slots.mode[slot] = mode;
}
static inline s32 getMode(const UiSlots &slots, s32 slot) { return slots.mode[slot]; }

/* matching device: a function of its own keeps the number of the slot apart from the offset of the array. */
static inline void setMode(UiSlots &slots, s32 slot, s32 mode) { slots.mode[slot] = mode; }

static inline void tint(UiSprite *sprite, u32 color)
{
    sprite->colors[0] = color;
    sprite->colors[1] = color;
    sprite->colors[2] = color;
    sprite->colors[3] = color;
}

extern "C" {
extern PadState pads_states[2];        /* the two controllers */
extern MenuPad menuKeys[];          /* the same as buttons of the menus */
extern u8 gameRandom[];             /* the state of the random numbers */
extern void *D_006981A8;            /* the settings (probably); SoundConfig_getMusicVolume gives the volume of the music */
extern s32 language_current;              /* the edition of the game, see demo_disc.h */
extern s32 game_buildKind;              /* 0 allows the hidden buttons; it is 0 in the executable */
extern f32 game_pictureTime;              /* seconds of one frame */
extern const Vec titleMenu_textOffsets[], titleContinue_textOffsets[], titleSurvival_textOffsets[], title_apePlaces[];
extern TextInputEntry title_nameInput[], title_passwords[], title_demoPasswords[], title_survivalNameInput[];
extern const char *title_backdropPaths[];
extern const Name title_groundModels[];
extern const char *title_apeParts[][5][16];

/* Names as constants, each used at one place. Those with "scene" are all the text "default". */
extern const NameData NAME_title_game_initialized, NAME_title_survival_cleared, NAME_title_scene_before,
    NAME_title_scene, NAME_title_scene_boys_net, NAME_title_pl_g_nrm_skirt2, NAME_title_scene_girls_net,
    NAME_title_ape_mark_default, NAME_title_ape_nrm01_red_b_chased, NAME_title_ape_nrm01_b_chased,
    NAME_title_ape_nrm01_red_b_chasing, NAME_title_ape_nrm01_b_chasing, NAME_title_scene_ground,
    NAME_title_fx_ape_LampRed_chased, NAME_title_fx_ape_LampRed_chasing, NAME_title_play_name_demo,
    NAME_title_play_name, NAME_title_play_name_survival, NAME_title_mark_lamp, NAME_title_mark_rhand,
    NAME_title_scene_of_nets, NAME_title_scene_of_ground, NAME_title_scene_to_remove, NAME_title_scene_afterwards,
    NAME_title_show_survival;
extern const NameList title_menuParts;
extern const u128 NAME_title_POS;
extern char D_006E76B0[];           /* the empty text */
extern char title_demoPlayName[];

/* Effects. */
void EffectPlacement_setMatrix(void *, const Matrix &);         /* where the effect is */
s32 EffectHandle_isAlive(EffectHandle *);                  /* does it still run? */
void *EffectHandle_placement(EffectHandle *);
/* matching device: names are passed by value here; the matched functions declare the same
   argument as a pointer or a reference to the 32 bytes. This also holds for every other
   function below that takes a Name. */
EffectHandle effects_playAt(Key, Words);             /* starts one */
void demo_preparePlayer(void);
void Title_beginFadeIn(Title *, f32);
void Title_beginFadeOut(Title *, f32);
u8 Title_isFading(Title *);
f32 Title_updateFade(Title *);
void passwords_applyToGame(void);
s32 Animator_lookUpNode(void *, Name, s32);
/* matching device: the matched definition returns this pointer as an integer. */
Matrix *Animator_getModelMtxArray(void *);

/* Grids of menu entries. */
GridCell *CursorGrid_getPlace(MenuGrid *);                /* the chosen cell */
void CursorGrid_setCell(MenuGrid *, s32, s32, s32);      /* whether a cell can be chosen (GRID_SKIP: no) */
/* matching device: passes a row and a column that the matched definition does not declare. */
void TextMenu_setPlace(MenuGrid *, s32, s32);           /* chooses a cell */
void TextMenu_setSize(MenuGrid *, s32, s32, s32, s32); /* makes a grid of columns and rows */
void TextMenu_clear(MenuGrid *);                     /* frees it */
void TextMenu_setText(MenuGrid *, s32, s32, u128, Words, const char *, const char *, Name);
/* matching device: the colour quadword is declared as four words here. */
void TextMenu_createPointer(MenuGrid *, s32, Words, f32);

/* Tasks and their steps. */
s32 Task_getStep(MenuTask *);                      /* the step */
void Task_pushStep(MenuTask *, s32, s32);           /* calls a step as a subroutine */
void Task_setStep(MenuTask *, s32);                /* goes to a step */
void Task_nextStep(MenuTask *);                     /* goes to the next step */
void Task_popStep(MenuTask *);                     /* returns from the subroutine */
MenuTask *TaskList_find(MenuTaskList *, const char *); /* the task of that name, or 0 */
void TaskList_deleteAll(MenuTaskList *);                 /* deletes all tasks */

/* The picture as a whole, the values of the game. */
void scene_loadFiles(Archive *);
/* matching device: the scene item is kept as an integer handle here; the matched definition uses a pointer. */
s32 Model_setMatrix(s32, const Matrix &);
s32 screenFade_isBusy(void);                            /* does the screen still get darker or lighter? */
void screenFade_toBlack(f32);                            /* darkens the screen in so many seconds */
void screenFade_fromBlack(f32);                            /* lights it again */
void playStatus_resetGame(void);
Table *getGlobalValues(void);
Table *getGameValues(void);

/* Models of persons and monkeys. */
void Puppet_constructInScene(Puppet *, s32, Name, Words, Words, Name, Name);
void Puppet_addShapes(Puppet *, Name);
void *Puppet_getAnimator(Puppet *);
void Puppet_setPosition(Puppet *, Vec4 *);               /* sets the place */
void Puppet_setAngle(Puppet *, f32);                  /* sets the angle */
s32 Puppet_attachModel(Puppet *, Name);
void Puppet_applyMotions(Puppet *);
s32 Puppet_setMotion(Puppet *, const Name &, s32, s32, f32);
/* matching device: passes two names that the matched definition does not declare. */
s32 Puppet_replaceTexture(Puppet *, Name, Name);
void Puppet_createSimulations(Puppet *);
f32 Puppet_getMotionLength(Puppet *, s32, s32);
Matrix Puppet_markMatrixByName(Puppet *, const Name &);
void Puppet_preDraw(Puppet *);
void Puppet_draw(Puppet *);
void Puppet_update(Puppet *);
void Puppet_updateSimulations(Puppet *);
/* matching device: the scene item is kept as an integer handle here; the matched definition uses a pointer. */
s32 Scene_createModel(void *, const Name &, const Matrix &, s32);
void Scene_setEffect(void *, s32);
/* matching device: passes two quadwords that the matched definition does not declare. */
void Scene_setEffectParameter(void *, u128, Words);

/* The scenes of the renderer. */
void *getSceneManager(void);
void *SceneManager_create(void *, Name);                  /* makes a scene */
void *SceneManager_find(void *, Name);                  /* the scene of that name */
void *SceneManager_getFirst(void *);
void SceneManager_remove(void *, Name);                   /* removes a scene */
void shadow_addAt(Matrix *, f32, f32);
s32 shadow_getPlaceBelow(u128, Matrix *, f32 *, f32);

/* Layers of sprites, and the pictures made of them. */
bool spriteLayers_create(s32, s32, s32);                  /* makes a layer */
void spriteLayers_delete(s32);                            /* frees it */
/* matching device: passes a texture name that the matched definition does not declare. */
s32 spriteLayers_addTexture(s32, const char *);
UiSprite *spriteLayers_newSprite(s32);                       /* a new sprite in a layer */
void Sprite_setRect(UiSprite *, f32, f32, f32, f32);
void Sprite_setTexture(UiSprite *, s32, s32, s32);
void Sprite_setPriority(UiSprite *, s32, u8);
void TextEditor_open(TextInput *, s32, s32, const char *, const char *, TextInputEntry *);
s32 TextEditor_update(TextInput *);
const char *TextEditor_getText(TextInput *);
void GameLayoutSet_load(UiAnimator *, s32, s32, const char *, const char *, const char *);
void GameLayoutSet_takePicture(UiAnimator *, s32, s32, const char *);
void GameLayoutSet_clear(UiAnimator *);
UiSprite *GameLayoutSet_getSprite(UiAnimator *, s32, s32);
void GameLayoutSet_setOpacity(f32, UiAnimator *, s32, const char *);
void GameLayoutSet_update(UiAnimator *);
void LineHit_constructAnyRadius(Hit *, u128, u128, s32, f32, s32, s32);

/* The memory card and the options. */
MemoryCardMenu *memoryCard_createForLoading(bool *);

/* Names, music and sounds. */
Name Octaword_fromText(const char *);
s32 SoundStream_open(const char *);                    /* opens a stream */
s32 SoundStream_close(u32);                             /* closes it */
s32 SoundStream_play(u32);                             /* starts it */
s32 SoundStream_isPlaying(s32, u8);                         /* does it still play? */
s32 SoundStream_setLoop(u32, s32);                        /* 1: it repeats, 0: it ends (probably) */
s32 SoundStream_setVolume(u32, s32);                        /* its volume in percent */
s32 sound_play(const Name &);                    /* plays a sound */
f32 SoundConfig_getMusicVolume(void *, f32);
f32 Random_nextFloat(void *);                          /* a number by chance, 0 to 1 */
s32 Variables_getNumber(Table *, Name);
void Variables_setNumber(Table *, const Name &, s32);
void Variables_setText(Table *, Name, Name);
s32 MenuKeys_get(MenuPad *, s32);                  /* which button was pressed, with 4 also when it repeats (probably) */
#ifdef VERSION_SCPS_15096
void MenuPointer_load(Pointer *, s32);
#else
void MenuPointer_load(Pointer *, s32, const char *, const char *);
#endif
void MenuPointer_show(Pointer *, s32);
void MenuPointer_fadeTo(Pointer *, f32, f32);
void MenuPointer_update(Pointer *);
void MenuPointer_draw(Pointer *);
void Matrix_construct(Matrix *);
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
f32 Vector_dot(u128, u128);
/* matching device: typed member pointer in place of the plain pair; the result is not used. */
MenuTask *Title_addTask(Title *, const char *, TitleMethod, s32);
extern f32 game_pictureRate;              /* frames for each second */
extern const s32 title_backdropOfDemo[];
extern const void *Title_vtable[];
void TaskList_construct_base(MenuTaskList *);
#ifdef VERSION_SCPS_15096
extern char D_JP_006C4F40[];        /* the file of the texts */
#endif
void TextMenu_placePointer(MenuGrid *);
s32 TextMenu_update(MenuGrid *, s32 port, s32 repeat, s32 pageButtons);
s32 spriteLayers_findTexture(s32, const char *);
void SoundStream_stop(s32, s32);
/* matching device: Octaword_fromText with the place of its result as a parameter, for a variable that is used again. */
void makeName(Name *result, const char *text) asm("Octaword_fromText");
/* matching device: Variables_getNumber without a copy of the name. */
s32 getFlag(Table *table, const Name &name) asm("Variables_getNumber");
s32 SHandle_isAlive(s32);
s32 SHandle_h2p(s32);
void CTask_kill(void *);
s32 text_create(const char *file, const char *key, const Name &style);
void TextLabel_setScreenPlace(void *, Words);
void TextLabel_setScale(void *, Words);
void TextLabel_setStays(void *, s32);
extern s32 pictureHeight;              /* the height of the screen in pixels */
extern UiSprite *titleLogo_trail[5];
extern f32 titleLogo_trailOpacity[5];
extern s32 titleLogo_frames, titleLogo_elapsed;
extern u8 titleLogo_phase;
extern f32 titleLogo_centerX, titleLogo_drop, titleLogo_tilt, titleLogo_angle, titleLogo_zoom;
extern s32 titleLogo_remaining, titleLogo_duration;
s32 secondsToFrames(f32 seconds);     /* in frames */
f32 fastSin(f32);
f32 fastCos(f32);
extern void *D_0064943C;            /* the camera of the scene */
u128 simd_Vector_make(f32, f32, f32, f32);     /* four numbers as a vector */
void SceneCamera_lookAt(void *camera, u128 place, u128 target, u128 up, f32 roll);
void SceneCamera_setWide(void *camera, s32);
s32 Random_int(void *random, s32 low, s32 high);
void sceneCollision_deleteAll();
void EffectHandle_remove(EffectHandle *);
void Scene_deleteModel(void *scene, s32 object);
void Title_run(Title *, MenuTask *);
}

inline void *operator new[](unsigned int, void *place) { return place; }

/* The members that have constructors of their own. */
static inline __attribute__((always_inline)) void constructMembers(Title *self)
{
    TaskList_construct_base(self);
    *(const void ***)self = Title_vtable;
    GameLayoutSet_construct(&self->pictures);
    TextMenu_construct(&self->continueMenu);
    TextMenu_construct(&self->survivalMenu);
    self->survivalText.value = 0;
    new (self->playerPlaces) Vec4[TITLE_PLAYERS];
    new (self->apePlaces) Vec4[TITLE_APES];
    EffectHandle *lamp = self->lamps;
    s32 left = TITLE_APES - 1;
    do {
        left--;
        lamp->index = -1;
        lamp->serial = -1;
        lamp++;
    } while (left != -1);
    TextMenu_construct(&self->mainMenu);
}

/* What the constructor does after them, except for the task. */
inline __attribute__((always_inline)) void Title::reset()
{
    backdrop = 0;
    textInput = 0;
    options = 0;
    optionsPointer = 0;
    memoryCard = 0;
    for (s32 i = 0; i < TITLE_PLAYERS; i++) {
        players[i] = 0;
        nets[i] = 0;
    }
    for (s32 i = 0; i < TITLE_APES; i++)
        apes[i] = 0;
    for (s32 i = 0; i < TITLE_TILES; i++)
        ground[i] = 0;
    chase = Random_int(gameRandom, 0, 2);
    stage = title_backdropOfDemo[title_demoNumber];
}

static inline MenuTask *addTask(Title *self, const char *name, TitleMethod method, s32 priority)
{
    ADD_TASK_BODY(self, name, method, priority);
}

extern "C" {
/* Makes the title without its pictures; the task "GameTitle" loads them in its first step. The two copies of the constructor
 * differ: only in the first one the compiler has put Title_addTask in place. */
void Title_construct_base(Title *self)
{
    constructMembers(self);
    addTask(self, "GameTitle", &Title::run, 16);
    self->reset();
}

void Title_construct(Title *self)
{
    constructMembers(self);
    Title_addTask(self, "GameTitle", &Title::run, 16);
    self->reset();
}
}

/* Frees everything that still exists. The name for the scene of the backdrop is the same as that of the empty scene that was
 * there before: the empty one is made again. */
Title::~Title()
{
    if (backdrop) {
        sceneCollision_deleteAll();
        delete backdrop;
    }
    SoundStream_close(music);
    delete textInput;
    delete options;
    delete optionsPointer;
    delete memoryCard;
    for (s32 i = 0; i < TITLE_PLAYERS; ++i) {
        delete players[i];
        if (nets[i])
            Scene_deleteModel(SceneManager_find(getSceneManager(), NAME_title_scene_of_nets), nets[i]);
    }
    for (s32 i = 0; i < TITLE_APES; ++i) {
        delete apes[i];
        if (EffectHandle_isAlive(&lamps[i]))
            EffectHandle_remove(&lamps[i]);
    }
    for (s32 i = 0; i < TITLE_TILES; ++i)
        if (groundAt(i))
            Scene_deleteModel(SceneManager_find(getSceneManager(), NAME_title_scene_of_ground), groundAt(i));
    void *scenes = getSceneManager();
    SceneManager_remove(scenes, NAME_title_scene_to_remove);
    scenes = getSceneManager();
    SceneManager_create(scenes, NAME_title_scene_afterwards);
    TextMenu_clear(&mainMenu);
    TextMenu_clear(&continueMenu);
    TextMenu_clear(&survivalMenu);
    GameLayoutSet_clear(&pictures);
    spriteLayers_delete(TITLE_LAYER_SHADE);
    spriteLayers_delete(TITLE_LAYER_UNUSED);
    spriteLayers_delete(TITLE_LAYER_MENU);
    spriteLayers_delete(TITLE_LAYER_BACK);
    spriteLayers_delete(TITLE_LAYER_PATTERN);
}

/* ---- One fade at a time: what fades reads `opacity` in each frame ------------------------------------------------------ */

extern "C" {
void Title_beginFadeIn(Title *self, f32 seconds)
{
    self->opacity = 0.0f;
    self->isFading = true;
    self->fadeSeconds = seconds;
}

void Title_beginFadeOut(Title *self, f32 seconds)
{
    self->opacity = 1.0f;
    self->fadeSeconds = -seconds;
    self->isFading = true;
}

u8 Title_isFading(Title *self)
{
    return self->isFading;
}

/* Moves the opacity by one frame and returns it. */
f32 Title_updateFade(Title *self)
{
    f32 opacity = self->opacity + 1.0f / (game_pictureRate * self->fadeSeconds);
    self->opacity = opacity;
    if (1.0f < opacity) {
        self->opacity = 1.0f;
        self->isFading = false;
    } else if (opacity < 0.0f) {
        self->isFading = false;
        self->opacity = 0.0f;
    }
    return self->opacity;
}
}

/* A number of screen lines as a part of the height, which the later versions fix at 448. */
#ifdef VERSION_SCPS_15096
#define LINE_PLACE(y) ((y) / pictureHeight)
#else
#define LINE_PLACE(y) ((y) / 448.0f)
#endif

/* Vectors from numbers and simple sums. The names with q give or take the whole register as one value. */
static inline Words pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack the two low words of the coordinate pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the last two scalar lanes before interleaving. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((Words)zw, (Words)xy);
}
static inline u128 packq(f32 x, f32 y, f32 z, f32 w) { Words p = pack(x, y, z, w); return (u128)p; }
/* matching device: takes the first operand by reference; loading it early changes the order. */
static inline u128 addr(const Vec4 &a, Vec b)
{
    Vec r;
    r = __builtin_mips5900_vadd(15, (Vec)a.quad, b, r);
    return (u128)r;
}

static inline u128 add(Vec a, Vec b)
{
    Vec r;
    r = __builtin_mips5900_vadd(15, a, b, r);
    return (u128)r;
}

static inline u128 sub(Vec a, Vec b)
{
    Vec r;
    r = __builtin_mips5900_vsub(15, a, b, r);
    return (u128)r;
}

/* The place of one line of the main menu; the later versions move it by a table for the edition. */
static inline u128 mainMenuLine(u128 pos, s32 edition, s32 line)
{
#ifdef VERSION_SCPS_15096
    return pos;
#else
    return add((Vec)pos, titleMenu_textOffsets[edition * 4 + line]);
#endif
}

/* The vector with another w. */
static inline Words withW(Words v, f32 w)
{
    Words tmp;
    /* matching device: insert W using the packed high pair. */
    asm("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (Words)__builtin_mips5900_pcpyld((Pair)tmp, (Pair)v);
}

static inline u128 withWq(Words v, f32 w)
{
    Words p = withW(v, w);
    return (u128)p;
}

/* The vector (0, 0, 1, 0), "forward". */
static inline Words axisZ()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    return (Words)v;
}

/* Both build the matrix in a scratch matrix and copy it out. */
static inline Matrix identity()
{
    Matrix m;
    Matrix_construct(&m);
    Pair zero = (Pair)(u128)0;
    Pair w = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair y = __builtin_mips5900_pcpyud(w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    u128 z = (u128)__builtin_mips5900_prot3w((Words)x);
    m.y = (Q)y;
    m.w = (Q)w;
    m.x = x;
    m.z = z;
    return Matrix(m);
}

static inline Matrix translate(Words t)
{
    Matrix m;
    Matrix_construct(&m);
    Pair zero = (Pair)(u128)0;
    u128 r0;
    u128 r1;
    u128 r2;
    r0 = (u128)__builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    r0 = (u128)__builtin_mips5900_pcpyud((Pair)r0, zero);
    r1 = (u128)__builtin_mips5900_prot3w((Words)r0);
    r2 = (u128)__builtin_mips5900_prot3w((Words)r1);
    m.y = r0;
    Vec v;
    v = __builtin_mips5900_vmove(7, (Vec)t, v);
    v = __builtin_mips5900_vmove(8, unit, v);
    m.w = (Q)v;
    m.x = r1;
    m.z = r2;
    return Matrix(m);
}

/* Puts one square of the ground into the scene. */
static inline void layTile(Title *self, s32 tile, const Matrix &start)
{
    void *set = getSceneManager();
    self->groundAt(tile) = Scene_createModel(SceneManager_find(set, NAME_title_scene_ground), title_groundModels[self->stage], start, 0);
}

static inline void sound(const char *key)
{
    Name name = Octaword_fromText(key);
    sound_play(name);
}

/* The same steps as leave, with the store kept first. */
static inline void leaveForDemo(Title *self, MenuTask *task)
{
    self->result = TITLE_DEMO;
    /* matching device: an empty statement that keeps the store before the calls. */
    while (0) {}
    Task_setStep(task, TITLE_END);
    Task_pushStep(task, TITLE_DARKEN_SCREEN, 0);
}

static inline void startMusic(Title *self)
{
    self->music = SoundStream_open("thema30s");
    SoundStream_play(self->music);
}

static inline void setMusicVolume(Title *self)
{
    SoundStream_setVolume(self->music, (s32)(SoundConfig_getMusicVolume(D_006981A8, 1.0f) * 100.0f));
}

/* Ends the title with this result. First the screen gets dark, then the task goes on with TITLE_END. */
static inline void leave(Title *self, MenuTask *task, s32 result)
{
    self->result = result;
    Task_setStep(task, TITLE_END);
    Task_pushStep(task, TITLE_DARKEN_SCREEN, 0);
}

/* Lets a figure play a motion again and again (probably); the result is its length. */
static inline f32 startMotion(Puppet *puppet, const Name &name)
{
    if (Puppet_setMotion(puppet, name, 1, 0, 0.0f))
        Puppet_applyMotions(puppet);
    return Puppet_getMotionLength(puppet, 0, 0);
}

/* matching device: a macro, because an inline helper materializes the result.
   Count idle time; past the limit, fade the music out and report when it is silent. */
#define IS_IDLE(self) \
    ((self)->idleSeconds += game_pictureTime, \
     (self)->idleSeconds > (self)->idleLimit \
         && (SoundStream_setLoop((self)->music, 0), !SoundStream_isPlaying((self)->music, 0)))

/* matching device: the dialog constructor is another file's; its call is written out. */
static inline TextInput *newTextInput()
{
    TextInput *dialog = (TextInput *)::operator new(sizeof(TextInput));
    TextEditor_construct(dialog);
    return dialog;
}

enum CameraStep { CAMERA_STANDS = 0, CAMERA_CIRCLES = 1, CAMERA_END = 2 };

enum ModeSelectStep {
    MODE_OPEN = 0,
    MODE_FADE_IN = 1,
    MODE_WAIT = 2,
    MODE_CLOSE = -1,                /* Title_run goes here when nobody presses a button, or for a password */
    MODE_FADE_OUT = -2
};

/*
 * The course of the title, one call in each frame:
 *
 *   - make everything, light the lamps, wait until the logo has ended or START is pressed
 *   - "press start"; START goes on to the title menu
 *   - the task of the menu ends when an entry is accepted; its row decides what comes next: the input of a name, the menu
 *     "continue", the options or the survival mode. All of them come back to the title menu when the player leaves them
 *   - `result` is set, the screen gets dark, all tasks are deleted
 *
 * After the step, in every frame, everybody runs on. The ground does not move: when the boy has left the square in the middle,
 * all are put back by the length of one square, and nobody can see that because the squares are alike.
 */
void Title_run(Title *self, MenuTask *task)
{
    PadState input = pads_states[0];
    MenuPad *pad = menuKeys;

    switch (Task_getStep(task)) {
    case TITLE_CREATE: {
        Table *table = getGlobalValues();
        self->canPlayOn = Variables_getNumber(table, NAME_title_game_initialized);
        spriteLayers_create(TITLE_LAYER_BACK, 16, 0);
        spriteLayers_create(TITLE_LAYER_MENU, 64, 8);
        spriteLayers_create(TITLE_LAYER_UNUSED, 32, 0);
        spriteLayers_create(TITLE_LAYER_SHADE, 8, 8);

        /* The logo and the pictures around it. */
        self->logoOpacity = 1.0f;
        Title_addTask(self, "TitleLogo", &Title::runLogo, 16);
        GameLayoutSet_load(&self->pictures, TITLE_CREDIT, TITLE_LAYER_MENU, "/etc/title", "ui_title", "ui_title_credit");
        self->pictures.slots.mode[TITLE_CREDIT] = UI_REMOVE;
        GameLayoutSet_load(&self->pictures, TITLE_START, TITLE_LAYER_MENU, "/etc/title", "ui_title", "ui_title_start");
        self->pictures.slots.mode[TITLE_START] = UI_REMOVE;
        self->pictures.slots.tracks[TITLE_START] = 8;
        table = getGlobalValues();
        if ((u8)Variables_getNumber(table, NAME_title_survival_cleared)) {
            GameLayoutSet_load(&self->pictures, TITLE_PRO, TITLE_LAYER_BACK, "/etc/title", "ui_title", "ui_title_pro");
            self->pictures.slots.mode[TITLE_PRO] = UI_REMOVE;
        }

        /* The title menu. The demo disc has no "continue", so the rows around it move together. */
        NameList names = title_menuParts;
        s32 edition = language_current;
        TextMenu_setSize(&self->mainMenu, 1, MENU_ROWS, 0, 0);
        GameLayoutSet_load(&self->pictures, TITLE_MENU, TITLE_LAYER_MENU, "/etc/title", "ui_title", "ui_title_menu");
        self->pictures.slots.mode[TITLE_MENU] = UI_REMOVE;
        for (s32 i = 0; i < MENU_ROWS; i++) {
            if (isDemo()) {
                GameLayoutSet_takePicture(&self->pictures, i + TITLE_MENU_ENTRY, TITLE_MENU, names.name[i]);
                setMode(self->pictures.slots, i + TITLE_MENU_ENTRY, UI_REMOVE);
                UiSprite *item = GameLayoutSet_getSprite(&self->pictures, i + TITLE_MENU_ENTRY, 0);
                u128 pos = add((Vec)pack(item->left, item->top, 0, 0), (Vec)pack(0.140625f, LINE_PLACE(4.0f), 0, 0));
                if (i == ROW_NEW_GAME) {
                    self->pictures.slots.x[TITLE_MENU_ENTRY] = 0.0f;
                    self->pictures.slots.y[TITLE_MENU_ENTRY] = LINE_PLACE(12.0f);
                    pos = add((Vec)pos, (Vec)pack(0, LINE_PLACE(12.0f), 0, 0));
                }
                if (i == ROW_OPTIONS) {
                    self->pictures.slots.x[TITLE_MENU_ENTRY + ROW_OPTIONS] = 0.0f;
                    self->pictures.slots.y[TITLE_MENU_ENTRY + ROW_OPTIONS] = LINE_PLACE(-12.0f);
                    pos = add((Vec)pos, (Vec)pack(0, LINE_PLACE(-12.0f), 0, 0));
                }
                pos = mainMenuLine(pos, edition, i);
                Words scale = pack(0.8f, 0.8f, 1, 1);
                TextMenu_setText(&self->mainMenu, 0, i, pos, scale, 0, 0, Octaword_fromText("default"));
            } else {
                GameLayoutSet_takePicture(&self->pictures, i + TITLE_MENU_ENTRY, TITLE_MENU, names.name[i]);
                setMode(self->pictures.slots, i + TITLE_MENU_ENTRY, UI_REMOVE);
                UiSprite *item = GameLayoutSet_getSprite(&self->pictures, i + TITLE_MENU_ENTRY, 0);
                u128 pos = add((Vec)pack(item->left, item->top, 0, 0), (Vec)pack(0.140625f, LINE_PLACE(4.0f), 0, 0));
                pos = mainMenuLine(pos, edition, i);
                Words scale = pack(0.8f, 0.8f, 1, 1);
                TextMenu_setText(&self->mainMenu, 0, i, pos, scale, 0, 0, Octaword_fromText("default"));
            }
        }
        TextMenu_createPointer(&self->mainMenu, 1, pack(0, 0, 0, 0), 0.5f);

        /* The menu "continue". */
        MenuGrid *continued = &self->continueMenu;
        TextMenu_setSize(continued, 1, CONTINUE_ROWS, 0, 0);
        GameLayoutSet_load(&self->pictures, TITLE_CONTINUE_MENU, TITLE_LAYER_MENU, "/etc/title", "ui_title", "ui_title_continue");
        self->pictures.slots.mode[TITLE_CONTINUE_MENU] = UI_REMOVE;
        for (s32 i = 0; i < CONTINUE_ROWS; i++) {
            GameLayoutSet_takePicture(&self->pictures, i + TITLE_CONTINUE_ENTRY, TITLE_CONTINUE_MENU, names.name[i]);
            setMode(self->pictures.slots, i + TITLE_CONTINUE_ENTRY, UI_REMOVE);
            UiSprite *item = GameLayoutSet_getSprite(&self->pictures, i + TITLE_CONTINUE_ENTRY, 0);
            u128 pos = add((Vec)pack(item->left, item->top, 0, 0), (Vec)pack(0.15625f, LINE_PLACE(4.0f), 0, 0));
#ifdef VERSION_SCPS_15096
            if (i == 1)
                pos = sub((Vec)pos, (Vec)pack(0.03125f, 0, 0, 0));
#else
            pos = add((Vec)pos, titleContinue_textOffsets[edition * 3 + i]);
#endif
            Words scale = pack(0.8f, 0.8f, 1, 1);
            TextMenu_setText(continued, 0, i, pos, scale, 0, 0, Octaword_fromText("default"));
        }
        TextMenu_createPointer(continued, 1, pack(0, 0, 0, 0), 0.5f);
        GameLayoutSet_load(&self->pictures, TITLE_CONTINUE_HELP, TITLE_LAYER_MENU, "/etc/title", "ui_title", "ui_title_continue_help");
        self->pictures.slots.mode[TITLE_CONTINUE_HELP] = UI_REMOVE;

        /* The menu of the survival mode. */
        MenuGrid *survival = &self->survivalMenu;
        TextMenu_setSize(survival, 1, SURVIVAL_ROWS, 0, 0);
        GameLayoutSet_load(&self->pictures, TITLE_SURVIVAL_MENU, TITLE_LAYER_MENU, "/etc/title", "ui_title", "ui_title_survival");
        self->pictures.slots.mode[TITLE_SURVIVAL_MENU] = UI_REMOVE;
        for (s32 i = 0; i < 2; i++) {
            GameLayoutSet_takePicture(&self->pictures, i + TITLE_SURVIVAL_ENTRY, TITLE_SURVIVAL_MENU, names.name[i]);
            setMode(self->pictures.slots, i + TITLE_SURVIVAL_ENTRY, UI_REMOVE);
            UiSprite *item = GameLayoutSet_getSprite(&self->pictures, i + TITLE_SURVIVAL_ENTRY, 0);
            u128 pos = add((Vec)pack(item->left, item->top, 0, 0), (Vec)pack(0.13671875f, LINE_PLACE(4.0f), 0, 0));
#ifdef VERSION_SCPS_15096
            if (i == 1)
                pos = add((Vec)pos, (Vec)pack(0.0390625f, 0, 0, 0));
#else
            pos = add((Vec)pos, titleSurvival_textOffsets[edition * 2 + i]);
#endif
            Words scale = pack(0.8f, 0.8f, 1, 1);
            TextMenu_setText(survival, 0, i, pos, scale, 0, 0, Octaword_fromText("default"));
        }
        TextMenu_createPointer(survival, 1, pack(0, 0, 0, 0), 0.5f);
        GameLayoutSet_takePicture(&self->pictures, TITLE_SURVIVAL_WINDOW, TITLE_SURVIVAL_MENU, "wondow");
        self->pictures.slots.mode[TITLE_SURVIVAL_WINDOW] = UI_OFF;

        /* The black over the scene. */
        s32 texture = spriteLayers_addTexture(TITLE_LAYER_SHADE, "ui_title_bg");
        UiSprite *sprite = spriteLayers_newSprite(TITLE_LAYER_SHADE);
        self->shade = sprite;
        sprite->x = 0.0f;
        sprite->y = 0.0f;
        Sprite_setTexture(sprite, texture, -1, -1);
        Sprite_setRect(self->shade, 0, 0, 1, 1);
        self->shadeStrength = 128.0f;
        self->shade->flags &= ~2;
        tint(self->shade, 0);
        Sprite_setPriority(self->shade, 0, 1);

        /* Buttons that are held choose the backdrop. */
        if (!game_buildKind) {
            if (isHeld(pads_states[0], PAD_L1) && isHeld(pads_states[0], PAD_L2))
                self->stage = 4;
            else if (isHeld(pads_states[0], PAD_R1) && isHeld(pads_states[0], PAD_R2))
                self->stage = BACKDROP_PATTERN;
            else if (isHeld(pads_states[0], PAD_L1))
                self->stage = 0;
            else if (isHeld(pads_states[0], PAD_L2))
                self->stage = 1;
            else if (isHeld(pads_states[0], PAD_R1))
                self->stage = 2;
            else if (isHeld(pads_states[0], PAD_R2))
                self->stage = 3;
        }

        if (title_backdropPaths[self->stage]) {
            SceneManager_remove(getSceneManager(), NAME_title_scene_before);
            SceneManager_create(getSceneManager(), NAME_title_scene);
            self->backdrop = new Archive(title_backdropPaths[self->stage]);
            scene_loadFiles(self->backdrop);
            if (self->stage == 1) {
                Scene_setEffect(SceneManager_getFirst(getSceneManager()), 2);
                Words value = pack(0, 925, 8150, 0);
                Scene_setEffectParameter(SceneManager_getFirst(getSceneManager()), NAME_title_POS, value);
            }
            self->cameraTurn = 0.0f;
            self->cameraDistance = 75.0f;
            self->cameraLook.quad = packq(0.14757299f, 0, 0, 0);
            Title_addTask(self, "Camera", &Title::runCamera, 16);

            /* The boy with the net and the girl with the club. Each motion starts at a time by chance. */
            Puppet *puppet = new Puppet;
            Puppet_constructInScene(puppet, 0, Octaword_fromText("default"), pack(0, 0, 0, 0), pack(0, 0, 0, 0),
                          Octaword_fromText("pl_b_nrm"), Octaword_fromText(D_006E76B0));
            self->players[0] = puppet;
            f32 length = startMotion(self->players[0], Octaword_fromText("pl_b_nrm_run_title"));
            self->players[0]->time = length * Random_nextFloat(gameRandom);
            self->players[0]->flagAC = false;
            {
                const Matrix &start = identity();
                self->nets[0] = Scene_createModel(SceneManager_find(getSceneManager(), NAME_title_scene_boys_net),
                    Octaword_fromText("gm_b_net"), start, 0);
            }
            self->playerPlaces[0].quad = packq(-7, 0, 0, 0);
            self->playerAngles[0] = 0.0f;

            puppet = new Puppet;
            Puppet_constructInScene(puppet, 0, Octaword_fromText("default"), pack(0, 0, 0, 0), pack(0, 0, 0, 0),
                          Octaword_fromText("pl_g_nrm"), Octaword_fromText(D_006E76B0));
            self->players[1] = puppet;
            Puppet_attachModel(puppet, NAME_title_pl_g_nrm_skirt2);
            puppet = self->players[1];
            if (Puppet_setMotion(puppet, Octaword_fromText("pl_g_nrm_run_title"), 1, 0, 0.0f))
                Puppet_applyMotions(puppet);
            bool placed = true;
            length = Puppet_getMotionLength(puppet, 0, 0);
            self->players[1]->time = length * Random_nextFloat(gameRandom);
            self->players[1]->flagAC = false;
            {
                const Matrix &start = identity();
                self->nets[1] = Scene_createModel(SceneManager_find(getSceneManager(), NAME_title_scene_girls_net),
                    Octaword_fromText("gm_g_clb"), start, 0);
            }
            self->playerPlaces[1].quad = packq(7, 0, 0, 0);
            self->playerAngles[1] = 0.0f;

            Vec4 spot[5];
            /* Places for the monkeys by chance, at least 12 apart. If 16 tries for one of them fail, all get fixed places. */
            for (s32 i = 0; i < TITLE_APES; i++) {
                Vec4 p;
                for (s32 tries = 0; tries < 16; tries++) {
                    f32 y = 0.0f;
                    bool apart = true;
                    f32 x = Random_nextFloat(gameRandom) * 36.0f + -18.0f;
                    f32 z = Random_nextFloat(gameRandom) * 24.0f + -12.0f;
                    p.quad = packq(x, y, z, y);
                    if (i < 2)
                        p[2].set(12.0f);
                    for (s32 j = 0; j < i; j++) {
                        u128 d = sub((Vec)spot[j].quad, (Vec)p.quad);
                        if (__builtin_sqrtf(Vector_dot(d, d)) < 12.0f) {
                            apart = false;
                            break;
                        }
                    }
                    if (apart)
                        goto found;
                }
                placed = false;
            found:
                if (!placed)
                    break;
                spot[i] = p;
            }

            /* The monkeys run before the players or behind them. */
            Words centre;
            if (self->chase == PLAYERS_CHASE_MONKEYS)
                centre = pack(0, 0, 35, 0);
            else
                centre = pack(0, 0, -35, 0);
            for (s32 i = 0; i < TITLE_APES; i++) {
                if (!title_apeParts[self->stage][i][0])
                    break;
                Puppet *ape = new Puppet;
                Words forward = (Words)axisZ();
                Words foot = pack(0, 0, 0, 1);
                Puppet_constructInScene(ape, 0, Octaword_fromText("default"), foot, forward,
                              Octaword_fromText(title_apeParts[self->stage][i][0]), Octaword_fromText(D_006E76B0));
                self->apeAt(i) = ape;
                bool second = false;
                for (s32 j = 1; j < 16; j++) {
                    const char *part = title_apeParts[self->stage][i][j];
                    if (!part) {
                        if (second)
                            break;
                        if (self->chase == MONKEYS_CHASE_PLAYERS)
                            break;
                        second = true;
                    } else {
                        Puppet_attachModel(self->apeAt(i), Octaword_fromText(part));
                    }
                }
                Puppet_addShapes(self->apeAt(i), NAME_title_ape_mark_default);
                Puppet_createSimulations(self->apeAt(i));
                self->apeAt(i)->flagAC = false;
                if (placed)
                    self->apePlaces[i].quad = add((Vec)spot[i].quad, (Vec)centre);
                else
                    self->apePlaces[i].quad = add(title_apePlaces[i], (Vec)centre);
                self->apeAngles[i] = 0.0f;
                if (self->chase == PLAYERS_CHASE_MONKEYS) {
                    length = startMotion(self->apeAt(i), Octaword_fromText("ape_nrm_run_b"));
                    self->apes[i]->time = length * Random_nextFloat(gameRandom);
                    Puppet_replaceTexture(self->apeAt(i), NAME_title_ape_nrm01_b_chased, NAME_title_ape_nrm01_red_b_chased);
                } else {
                    if (i < 2) {
                        length = startMotion(self->apeAt(i), Octaword_fromText("ape_nrm_gmrun_b"));
                    } else {
                        length = startMotion(self->apeAt(i), Octaword_fromText("ape_nrm_run_b"));
                    }
                    self->apes[i]->time = length * Random_nextFloat(gameRandom);
                    Puppet_replaceTexture(self->apeAt(i), NAME_title_ape_nrm01_b_chasing, NAME_title_ape_nrm01_red_b_chasing);
                }
            }

            s32 tile = 0;
            for (s32 row = 0; row < 5; row++) {
                for (s32 column = 0; column < 5; column++) {
                    /* The square in the middle stays empty. */
                    if (!((column ^ 2) | (row ^ 2)))
                        continue;
                    layTile(self, tile, identity());
                    Model_setMatrix(self->groundAt(tile),
                                  translate(pack(column * 512.0f + -1024.0f, 0, row * 512.0f + -1024.0f, 0)));
                    tile++;
                }
            }
        } else {
            Title_addTask(self, "BackGround", &Title::runBackGround, 16);
        }
        self->idleSeconds = 0.0f;
        self->idleLimit = 30.0f;
        startMusic(self);
        setMusicVolume(self);
#ifdef VERSION_SCPS_15096
        /* The Japanese version lights the screen here, the later ones at the end of the next step. */
        screenFade_fromBlack(0.25f);
#endif
        Task_nextStep(task);
        break;
    }
    case TITLE_LIGHT_LAMPS: {
        /* The lamps on the heads, one in each frame. */
        bool ready = true;
        for (s32 i = 0; i < TITLE_APES; i++) {
            if (self->chase == PLAYERS_CHASE_MONKEYS) {
                if (!EffectHandle_isAlive(&self->lamps[i]) && self->apeAt(i)) {
                    self->lamps[i] = effects_playAt(Name(NAME_title_fx_ape_LampRed_chased), pack(0, 0, 0, 1));
                    ready = false;
                    break;
                }
            } else {
                if (!EffectHandle_isAlive(&self->lamps[i]) && self->apeAt(i)) {
                    self->lamps[i] = effects_playAt(Name(NAME_title_fx_ape_LampRed_chasing), pack(0, 0, 0, 1));
                    ready = false;
                    break;
                }
            }
        }
        if (ready) {
#ifndef VERSION_SCPS_15096
            screenFade_fromBlack(0.25f);
#endif
            Task_nextStep(task);
        }
        break;
    }
    case TITLE_WAIT_LOGO:
        if (MenuKeys_get(pad, 0) == MENU_START) {
            sound("COM3_NSYS_OK");
            self->logoIsDone = true;
            if (title_backdropPaths[self->stage])
                Task_setStep(TaskList_find(self, "Camera"), CAMERA_CIRCLES);
            Task_setStep(task, TITLE_START_PRESSED);
        } else if (self->logoIsDone) {
            if (title_backdropPaths[self->stage])
                Task_setStep(TaskList_find(self, "Camera"), CAMERA_CIRCLES);
            Task_nextStep(task);
        } else if (IS_IDLE(self)) {
            leaveForDemo(self, task);
        }
        break;
    case TITLE_START_SHOW: {
        f32 zero = 0.0f;
        self->pictures.slots.time[TITLE_START] = zero;
        self->pictures.slots.end[TITLE_START] = self->pictures.slots.layout[TITLE_START]->data->length - 1.0f;
        self->pictures.slots.mode[TITLE_PRO] = UI_ONCE;
        self->pictures.slots.mode[TITLE_CREDIT] = UI_ONCE;
        self->pictures.slots.mode[TITLE_START] = UI_LOOP;
        self->pictures.slots.tracks[TITLE_START] = 8;
        self->idleSeconds = zero;
        Title_beginFadeIn(self, 0.5f);
        SoundStream_setLoop(self->music, 1);
        Task_nextStep(task);
        /* fall through */
    }
    case TITLE_START_FADE_IN: {
        UiAnimator *menu = &self->pictures;
        Title_updateFade(self);
        GameLayoutSet_setOpacity(self->opacity, menu, TITLE_CREDIT, 0);
        GameLayoutSet_setOpacity(self->opacity, menu, TITLE_START, 0);
        GameLayoutSet_setOpacity(self->opacity, menu, TITLE_PRO, 0);
        if (!Title_isFading(self))
            Task_nextStep(task);
        break;
    }
    case TITLE_WAIT_START:
        if (IS_IDLE(self)) {
            leave(self, task, TITLE_DEMO);
        } else if (MenuKeys_get(pad, 0) == MENU_START) {
            sound("COM3_NSYS_OK");
            Task_nextStep(task);
        } else if (!game_buildKind && MenuKeys_get(pad + 1, 0) == MENU_CANCEL) {
            sound("COM3_NSYS_Cansel");
            leaveForDemo(self, task);
        }
        break;
    case TITLE_START_PRESSED:
        self->pictures.slots.time[TITLE_START] = 0.0f;
        self->pictures.slots.end[TITLE_START] = 10.0f;
        self->pictures.slots.mode[TITLE_PRO] = UI_ONCE;
        self->pictures.slots.mode[TITLE_CREDIT] = UI_ONCE;
        self->pictures.slots.mode[TITLE_START] = UI_ONCE;
        self->pictures.slots.tracks[TITLE_START] = 4;
        if (title_backdropPaths[self->stage]) {
            self->shadeStrength = 104.0f;
            tint(self->shade, 0);
            Title_beginFadeOut(self, 0.14f);
            Task_nextStep(task);
        } else {
            tint(self->shade, 0);
            Title_beginFadeOut(self, 0.14f);
            Task_nextStep(task);
        }
        /* fall through */
    case TITLE_START_FADE_OUT:
        Title_updateFade(self);
        if (self->pictures.slots.mode[TITLE_START] == UI_HOLD) {
            self->pictures.slots.mode[TITLE_START] = UI_REMOVE;
            Task_nextStep(task);
        }
        break;
    case TITLE_MENU_OPEN:
        self->idleSeconds = 0.0f;
        SoundStream_setLoop(self->music, 1);
        Title_addTask(self, "ModeSelect", &Title::runModeSelect, 16);
        Task_nextStep(task);
        break;
    case TITLE_MENU_WAIT: {
        /* matching device: this case loads the controller address again. */
        MenuPad *pads = menuKeys;
        MenuTask *select = TaskList_find(self, "ModeSelect");
        if (select) {
            if (Task_getStep(select) < 0)
                break;
            if (IS_IDLE(self)) {
                self->result = TITLE_DEMO;
                Task_setStep(select, MODE_CLOSE);
                Task_setStep(task, TITLE_END);
                Task_pushStep(task, TITLE_DARKEN_SCREEN, 0);
            } else if (!game_buildKind && MenuKeys_get(pads + 1, 0) == MENU_CANCEL) {
                sound("COM3_NSYS_Cansel");
                self->result = TITLE_DEMO;
                Task_setStep(select, MODE_CLOSE);
                Task_setStep(task, TITLE_END);
                Task_pushStep(task, TITLE_DARKEN_SCREEN, 0);
            }
#ifdef VERSION_SCPS_15096
            else if (isHeld(input, PAD_L1) && isHeld(input, PAD_L2) && isHeld(input, PAD_R1) && isHeld(input, PAD_R2)
                     && isHeld(input, PAD_START)) {
                sound("COM2_SYS_StageClear_Peace");
                Task_setStep(select, MODE_CLOSE);
                Task_setStep(task, TITLE_PASSWORD_OPEN);
            }
#else
            else if (!isDemo() && isHeld(input, PAD_L1) && isHeld(input, PAD_L2) && isHeld(input, PAD_R1) && isHeld(input, PAD_R2)
                     && isHeld(input, PAD_START)) {
                sound("COM2_SYS_StageClear_Peace");
                Task_setStep(select, MODE_CLOSE);
                Task_setStep(task, TITLE_PASSWORD_OPEN);
            }
#endif
        } else {
            GridCell chosen = *CursorGrid_getPlace(&self->mainMenu);
            if (chosen.row == ROW_NEW_GAME) {
                if (isDemo()) {
                    playStatus_resetGame();
                    Table *table = getGameValues();
                    Variables_setText(table, NAME_title_play_name_demo, Octaword_fromText(title_demoPlayName));
                    demo_preparePlayer();
                    leave(self, task, TITLE_NEW_GAME);
                } else {
                    Task_setStep(task, TITLE_NAME_OPEN);
                }
            } else if (chosen.row == ROW_CONTINUE) {
                if (self->canPlayOn) {
                    CursorGrid_setCell(&self->continueMenu, 0, ROW_PLAY_ON, 0);
                    TextMenu_setPlace(&self->continueMenu, 0, ROW_PLAY_ON);
                } else {
                    CursorGrid_setCell(&self->continueMenu, 0, ROW_PLAY_ON, GRID_SKIP);
                    TextMenu_setPlace(&self->continueMenu, 0, ROW_LOAD);
                }
                Task_setStep(task, TITLE_CONTINUE_OPEN);
            } else if (chosen.row == ROW_OPTIONS) {
                Task_setStep(task, TITLE_OPTIONS_OPEN);
            } else {
                TextMenu_setPlace(&self->survivalMenu, 0, ROW_NO);
                Task_setStep(task, TITLE_SURVIVAL_OPEN);
            }
        }
        break;
    }
    case TITLE_NAME_OPEN:
        self->textInput = newTextInput();
        TextEditor_open(self->textInput, 0, 1, "/etc/ime", "ui_ime", title_nameInput);
        Task_nextStep(task);
        break;
    case TITLE_NAME_WAIT:
        if (!TextEditor_update(self->textInput)) {
            if (self->textInput->choice) {
                playStatus_resetGame();
                passwords_applyToGame();
                Table *table = getGameValues();
                Variables_setText(table, NAME_title_play_name, Octaword_fromText(TextEditor_getText(self->textInput)));
                leave(self, task, TITLE_NEW_GAME);
            } else {
                Task_pushStep(task, TITLE_MENU_OPEN, 0);
            }
            delete self->textInput;
            self->textInput = 0;
        }
        break;
    case TITLE_CONTINUE_OPEN:
        Title_addTask(self, "ContinueSelect", &Title::runContinueSelect, 16);
        Task_nextStep(task);
        break;
    case TITLE_CONTINUE_WAIT:
        if (!TaskList_find(self, "ContinueSelect")) {
            if (self->result) {
                GridCell chosen = *CursorGrid_getPlace(&self->continueMenu);
                if (chosen.row == ROW_PLAY_ON) {
                    leave(self, task, TITLE_CONTINUE);
                } else if (chosen.row == ROW_LOAD) {
                    Task_setStep(task, TITLE_CARD_OPEN);
                    break;
                } else {
                    Task_setStep(task, TITLE_MENU_OPEN);
                }
            } else {
                Task_setStep(task, TITLE_MENU_OPEN);
            }
            SoundStream_close(self->music);
            startMusic(self);
            setMusicVolume(self);
        }
        break;
    case TITLE_OPTIONS_OPEN:
        self->idleSeconds = 0.0f;
        self->options = new OptionsMenu;
        self->optionsPointer = new TitlePointer;
#ifdef VERSION_SCPS_15096
        MenuPointer_load(self->optionsPointer, 1);
#else
        MenuPointer_load(self->optionsPointer, 1, "/static", "ui_static");
#endif
        MenuPointer_fadeTo(self->optionsPointer, 1.0f, 0.0f);
        MenuPointer_show(self->optionsPointer, 1);
        self->options->pointer = self->optionsPointer;
        OptionsMenu_showHelp(self->options, 0);
        Task_nextStep(task);
        break;
    case TITLE_OPTIONS_WAIT: {
        MenuPad *p = menuKeys;
        PadState *in = &pads_states[0];
        if (isDemo()) {
            self->idleSeconds += game_pictureTime;
            if (MenuKeys_get(p, 0) == MENU_ACCEPT || MenuKeys_get(p, 0) == MENU_CANCEL || wasPressed(*in, PAD_L1) || wasPressed(*in, PAD_R1)
                || MenuKeys_get(p, 4) == MENU_UP || MenuKeys_get(p, 4) == MENU_DOWN || MenuKeys_get(p, 4) == MENU_LEFT
                || MenuKeys_get(p, 4) == MENU_RIGHT) {
                self->idleSeconds = 0.0f;
                SoundStream_setLoop(self->music, 1);
            }
            if (self->idleSeconds > self->idleLimit * 2.0f * 3.0f) {
                SoundStream_setLoop(self->music, 0);
                if (!SoundStream_isPlaying(self->music, 0)) {
                    delete self->optionsPointer;
                    self->optionsPointer = 0;
                    delete self->options;
                    self->options = 0;
                    leaveForDemo(self, task);
                    break;
                }
            }
        }
        OptionsMenu_draw(self->options);
        OptionsMenu_update(self->options);
        if (MenuKeys_get(p, 0) == MENU_ACCEPT) {
            if (OptionsMenu_accept(self->options))
                OptionsMenu_close(self->options);
        } else if (wasPressed(*in, PAD_SELECT)) {
            OptionsMenu_centerPicture(self->options);
        } else if (MenuKeys_get(p, 0) == MENU_CANCEL) {
            if (OptionsMenu_cancel(self->options))
                OptionsMenu_close(self->options);
        } else if (wasPressed(*in, PAD_L1) | wasPressed(*in, PAD_L2)) {
            OptionsMenu_previousPage(self->options);
        } else if (wasPressed(*in, PAD_R1) | wasPressed(*in, PAD_R2)) {
            OptionsMenu_nextPage(self->options);
        } else if (MenuKeys_get(p, 4) == MENU_UP) {
            OptionsMenu_moveUp(self->options);
        } else if (MenuKeys_get(p, 4) == MENU_DOWN) {
            OptionsMenu_moveDown(self->options);
        } else if (MenuKeys_get(p, 4) == MENU_LEFT) {
            OptionsMenu_chooseLeft(self->options);
        } else if (MenuKeys_get(p, 4) == MENU_RIGHT) {
            OptionsMenu_chooseRight(self->options);
        }
        MenuPointer_update(self->optionsPointer);
        MenuPointer_draw(self->optionsPointer);
        setMusicVolume(self);
        if (OptionsMenu_isClosed(self->options)) {
            delete self->optionsPointer;
            self->optionsPointer = 0;
            delete self->options;
            self->options = 0;
            Task_setStep(task, TITLE_MENU_OPEN);
        }
        break;
    }
    case TITLE_SURVIVAL_OPEN:
        Title_addTask(self, "SurvivalSelect", &Title::runSurvivalSelect, 16);
        Task_nextStep(task);
        break;
    case TITLE_SURVIVAL_WAIT:
        if (!TaskList_find(self, "SurvivalSelect")) {
            if (self->result) {
#ifdef VERSION_SCPS_15096
                Task_nextStep(task);
#else
                if (isDemo())
                    leave(self, task, TITLE_SURVIVAL);
                else
                    Task_nextStep(task);
#endif
            } else {
                Task_setStep(task, TITLE_MENU_OPEN);
            }
        }
        break;
    case TITLE_SURVIVAL_NAME_OPEN:
        self->textInput = newTextInput();
        TextEditor_open(self->textInput, 0, 1, "/etc/ime", "ui_ime", title_survivalNameInput);
        Task_nextStep(task);
        break;
    case TITLE_SURVIVAL_NAME_WAIT:
        if (!TextEditor_update(self->textInput)) {
            if (self->textInput->choice) {
                playStatus_resetGame();
                passwords_applyToGame();
                Table *table = getGameValues();
                Variables_setText(table, NAME_title_play_name_survival, Octaword_fromText(TextEditor_getText(self->textInput)));
                leave(self, task, TITLE_SURVIVAL);
            } else {
                Task_pushStep(task, TITLE_SURVIVAL_OPEN, 0);
            }
            delete self->textInput;
            self->textInput = 0;
        }
        break;
    case TITLE_CARD_OPEN:
        self->memoryCard = memoryCard_createForLoading(&self->isLoaded);
        self->memoryCard->isActive = true;
        Task_nextStep(task);
        break;
    case TITLE_CARD_WAIT:
        self->memoryCard->wasActive = self->memoryCard->isActive;
        self->memoryCard->draw();
        if (self->memoryCard->isActive)
            self->memoryCard->update();
        if (!self->memoryCard->isActive) {
            delete self->memoryCard;
            self->memoryCard = 0;
            if (self->isLoaded)
                leave(self, task, TITLE_CONTINUE);
            else
                Task_setStep(task, TITLE_CONTINUE_OPEN);
        }
        break;
    case TITLE_PASSWORD_OPEN:
        if (!TaskList_find(self, "ModeSelect")) {
            self->textInput = newTextInput();
            if (isDemo())
                TextEditor_open(self->textInput, 1, 1, "/etc/ime", "ui_ime", title_demoPasswords);
            else
                TextEditor_open(self->textInput, 1, 1, "/etc/ime", "ui_ime", title_passwords);
            Task_nextStep(task);
        }
        break;
    case TITLE_PASSWORD_WAIT:
        if (isDemo()) {
            self->idleSeconds += game_pictureTime;
            if (MenuKeys_get(pad, 0) == MENU_ACCEPT || MenuKeys_get(pad, 0) == MENU_CANCEL || wasPressed(input, PAD_L1)
                || wasPressed(input, PAD_R1) || wasPressed(input, PAD_L2) || wasPressed(input, PAD_R2)
                || wasPressed(input, PAD_L3) || wasPressed(input, PAD_START) || wasPressed(input, PAD_SELECT)
                || MenuKeys_get(pad, 4) == MENU_UP || MenuKeys_get(pad, 4) == MENU_DOWN || MenuKeys_get(pad, 4) == MENU_LEFT
                || MenuKeys_get(pad, 4) == MENU_RIGHT) {
                self->idleSeconds = 0.0f;
                SoundStream_setLoop(self->music, 1);
            }
            if (self->idleSeconds > self->idleLimit * 2.0f * 3.0f) {
                SoundStream_setLoop(self->music, 0);
                if (!SoundStream_isPlaying(self->music, 0)) {
                    delete self->textInput;
                    self->textInput = 0;
                    leaveForDemo(self, task);
                    break;
                }
            }
        }
        if (!TextEditor_update(self->textInput)) {
            s32 choice = self->textInput->choice;
            if (choice) {
                /* The accepted password is itself the name of a value of the game, which is set. */
                Name key;
                if (isDemo())
                    key = Octaword_fromText(title_demoPasswords[choice].answer);
                else
                    key = Octaword_fromText(title_passwords[choice].answer);
                Variables_setNumber(getGlobalValues(), key, 1);
            }
            Task_pushStep(task, TITLE_MENU_OPEN, 0);
            delete self->textInput;
            self->textInput = 0;
        }
        break;
    case TITLE_LIGHT_SCREEN:
        screenFade_fromBlack(0.25f);
        Task_setStep(task, TITLE_WAIT_SCREEN);
        break;
    case TITLE_DARKEN_SCREEN:
        screenFade_toBlack(0.25f);
        Task_setStep(task, TITLE_WAIT_SCREEN);
        break;
    case TITLE_WAIT_SCREEN:
        if (!screenFade_isBusy())
            Task_popStep(task);
        break;
    case TITLE_END:
        TextMenu_clear(&self->mainMenu);
        TextMenu_clear(&self->continueMenu);
        TextMenu_clear(&self->survivalMenu);
        GameLayoutSet_clear(&self->pictures);
        spriteLayers_delete(TITLE_LAYER_SHADE);
        spriteLayers_delete(TITLE_LAYER_UNUSED);
        spriteLayers_delete(TITLE_LAYER_BACK);
        spriteLayers_delete(TITLE_LAYER_PATTERN);
        TaskList_deleteAll(self);
        break;
    }
    GameLayoutSet_update(&self->pictures);

    /* Everybody runs on. `p` is the same place inside the square in the middle; the height of the ground and the light of the
     * figure are taken from there. */
    Vec4 p;
    for (s32 i = 0; i < 2; i++) {
        if (self->players[i]) {
            p.quad = self->playerPlaces[i].quad = addr(self->playerPlaces[i], (Vec)pack(0, 0, 1.3f, 0));
            for (s32 axis = 0; axis < 3; axis += 2) {
                if (p[axis] < -256.0f)
                    p[axis] = p[axis] + 512.0f;
                else if (p[axis] > 256.0f)
                    p[axis] = p[axis] - 512.0f;
            }
            Hit hit;
            LineHit_constructAnyRadius(&hit, add((Vec)p.quad, (Vec)pack(0, 1000, 0, 0)), add((Vec)p.quad, (Vec)pack(0, -1000, 0, 0)),
                          0, 0.0f, 0, 0);
            if (hit.hit) {
                p.quad = (u128)hit.point;
                Vec4Lane to = self->playerPlaces[i][1];
                Vec4Lane from = p[1];
                to = simd_Vector_get(from.p->quad, from.index);
            }
            Puppet_setPosition(self->players[i], &self->playerPlaces[i]);
            Puppet_setAngle(self->players[i], self->playerAngles[i]);
            Matrix world;
            Matrix_construct(&world);
            f32 alpha;
            shadow_getPlaceBelow(add((Vec)p.quad, (Vec)pack(0, 1, 0, 0)), &world, &alpha, 100.0f);
            world.w = withWq((Words)self->playerPlaces[i].quad, 1.0f);
            shadow_addAt(&world, 5.0f, 0.8f);
            Puppet_preDraw(self->players[i]);
            Puppet_draw(self->players[i]);
            Puppet_update(self->players[i]);
            Puppet_updateSimulations(self->players[i]);
        }
    }
    for (s32 i = 0; i < TITLE_APES; i++) {
        if (self->apeAt(i)) {
            p.quad = self->apePlaces[i].quad = addr(self->apePlaces[i], (Vec)pack(0, 0, 1.3f, 0));
            for (s32 axis = 0; axis < 3; axis += 2) {
                if (p[axis] < -256.0f)
                    p[axis] = p[axis] + 512.0f;
                else if (p[axis] > 256.0f)
                    p[axis] = p[axis] - 512.0f;
            }
            Hit hit;
            LineHit_constructAnyRadius(&hit, add((Vec)p.quad, (Vec)pack(0, 1000, 0, 0)), add((Vec)p.quad, (Vec)pack(0, -1000, 0, 0)),
                          0, 0.0f, 0, 0);
            if (hit.hit) {
                p.quad = (u128)hit.point;
                Vec4Lane to = self->apePlaces[i][1];
                Vec4Lane from = p[1];
                to = simd_Vector_get(from.p->quad, from.index);
            }
            Puppet_setPosition(self->apeAt(i), &self->apePlaces[i]);
            Puppet_setAngle(self->apeAt(i), self->apeAngles[i]);
            Matrix world;
            Matrix_construct(&world);
            f32 alpha;
            shadow_getPlaceBelow(add((Vec)p.quad, (Vec)pack(0, 1, 0, 0)), &world, &alpha, 100.0f);
            world.w = withWq((Words)self->apePlaces[i].quad, 1.0f);
            shadow_addAt(&world, 5.0f, 0.8f);
            Puppet_preDraw(self->apeAt(i));
            Puppet_draw(self->apeAt(i));
            Puppet_update(self->apeAt(i));
            Puppet_updateSimulations(self->apeAt(i));
            const Matrix &hand = Puppet_markMatrixByName(self->apeAt(i), Name(NAME_title_mark_lamp));
            EffectPlacement_setMatrix(EffectHandle_placement(&self->lamps[i]), hand);
        }
    }

    /* The net and the club are in the right hands of the players, or of the first two monkeys. */
    for (s32 i = 0; i < 2; i++) {
        if (self->nets[i]) {
            Matrix world;
            Matrix_construct(&world);
            if (self->chase == PLAYERS_CHASE_MONKEYS) {
                Matrix *joints = Animator_getModelMtxArray(Puppet_getAnimator(self->players[i]));
                void *skeleton = Puppet_getAnimator(self->players[i]);
                s32 hand = Animator_lookUpNode(skeleton, Octaword_fromText("loc_handR"), 0);
                Matrix local;
                Matrix base(translate((Words)self->players[i]->position.quad));
                Matrix_construct(&local);
                Matrix_multiply(&local, &base, &joints[hand]);
                world.x = local.x;
                world.y = local.y;
                world.z = local.z;
                world.w = local.w;
            } else {
                Matrix joint(Puppet_markMatrixByName(self->apeAt(i), Name(NAME_title_mark_rhand)));
                world = joint;
            }
            Model_setMatrix(self->nets[i], world);
        }
    }

    /* If the boy gets over the edge, all go back together. */
    Vec4 shift;
    p.quad = addr(self->playerPlaces[0], (Vec)pack(0, 0, 1.3f, 0));
    shift.quad = packq(0, 0, 0, 0);
    for (s32 axis = 0; axis < 3; axis += 2) {
        if (p[axis] < -256.0f)
            shift[axis] = 512.0f;
        else if (p[axis] > 256.0f)
            shift[axis] = -512.0f;
    }
    for (s32 i = 0; i < 2; i++)
        if (self->players[i])
            self->playerPlaces[i].quad = add((Vec)self->playerPlaces[i].quad, (Vec)shift.quad);
    for (s32 i = 0; i < TITLE_APES; i++)
        if (self->apeAt(i))
            self->apePlaces[i].quad = add((Vec)self->apePlaces[i].quad, (Vec)shift.quad);
}

/* ---- The three menus. Each opens (fade in), waits for the player, and closes (fade out) -------------------------------- */

/* The animation of the chosen entry runs once, the others stand still at their start. */
#define SHOW_CHOICE(self, first, rows, chosen) \
    for (s32 i = 0; i < (rows); ++i) { \
        if (i == (chosen).row) \
            restart((self)->pictures.slots, i + (first), UI_ONCE); \
        else \
            restart((self)->pictures.slots, i + (first), UI_HOLD); \
    }

/* The less of the title menu can be seen, the darker the scene: when the menu fades out, black comes over all of it, or below a
 * gradient for the pattern, whose own brightness goes down with it. */
#define DARKEN_SCENE(self, patternBrightness) \
    if (title_backdropPaths[(self)->stage]) { \
        u32 black = (u32)((self)->shadeStrength - (self)->shadeStrength * (self)->opacity) << 24; \
        tint((self)->shade, black); \
    } else { \
        f32 opacity = (self)->opacity; \
        u32 black = (u32)(64.0f - opacity * 64.0f) << 24; \
        { \
            UiSprite *shade = (self)->shade; \
            shade->colors[2] = black; \
            shade->colors[0] = 0; \
            shade->colors[1] = 0; \
            shade->colors[3] = black; \
        } \
        u32 value = (u32)(opacity * (patternBrightness)); \
        tint((self)->pattern, 0x80800000U | value | (value << 8)); \
    }

extern "C" {
/* The title menu: "new game", "continue", "options", "survival". A demo disc has no "continue" (the Japanese one no "survival"
 * either), and "survival" is only there when the value "show_survival" is set. The task ends when an entry is accepted; Title_run
 * looks at the chosen row then. */
void Title_runModeSelect(Title *self, MenuTask *task)
{
    MenuPad *pad = menuKeys;
    GridCell chosen;
    Name name;
    switch (Task_getStep(task)) {
    case MODE_OPEN:
        chosen = *CursorGrid_getPlace(&self->mainMenu);
        SHOW_CHOICE(self, TITLE_MENU_ENTRY, MENU_ROWS, chosen)
        if (isDemo()) {
            CursorGrid_setCell(&self->mainMenu, 0, ROW_CONTINUE, GRID_SKIP);
            self->pictures.slots.mode[TITLE_MENU_ENTRY + ROW_CONTINUE] = UI_REMOVE;
#ifdef VERSION_SCPS_15096
            CursorGrid_setCell(&self->mainMenu, 0, ROW_SURVIVAL, GRID_SKIP);
            self->pictures.slots.mode[TITLE_MENU_ENTRY + ROW_SURVIVAL] = UI_REMOVE;
#endif
        } else {
            Table *table = getGlobalValues();
            name.lo = NAME_title_show_survival.lo;
            name.hi = NAME_title_show_survival.hi;
            if ((u8)getFlag(table, name))
                CursorGrid_setCell(&self->mainMenu, 0, ROW_SURVIVAL, 0);
            else {
                CursorGrid_setCell(&self->mainMenu, 0, ROW_SURVIVAL, GRID_SKIP);
                self->pictures.slots.mode[TITLE_MENU_ENTRY + ROW_SURVIVAL] = UI_REMOVE;
            }
        }
        TextMenu_placePointer(&self->mainMenu);
        Title_beginFadeIn(self, 0.3f);
        Task_nextStep(task);
        /* fall through */
    case MODE_FADE_IN:
        self->idleSeconds = 0;
        SoundStream_setLoop(self->music, 1);
        Title_updateFade(self);
        if (self->logoOpacity < 1) {
            self->logoOpacity = self->opacity;
            GameLayoutSet_setOpacity(self->opacity, &self->pictures, TITLE_CREDIT, 0);
            GameLayoutSet_setOpacity(self->opacity, &self->pictures, TITLE_PRO, 0);
            DARKEN_SCENE(self, 128.0f)
        }
        GameLayoutSet_setOpacity(self->opacity, &self->pictures, TITLE_MENU, 0);
        if (!Title_isFading(self))
            Task_nextStep(task);
        break;
    case MODE_FADE_OUT:
        self->idleSeconds = 0;
        SoundStream_setLoop(self->music, 1);
        Title_updateFade(self);
        self->logoOpacity = self->opacity;
        GameLayoutSet_setOpacity(self->opacity, &self->pictures, TITLE_CREDIT, 0);
        GameLayoutSet_setOpacity(self->opacity, &self->pictures, TITLE_PRO, 0);
        GameLayoutSet_setOpacity(self->opacity, &self->pictures, TITLE_MENU, 0);
        DARKEN_SCENE(self, 64.0f)
        if (!Title_isFading(self))
            delete task;
        break;
    case MODE_CLOSE:
        self->idleSeconds = 0;
        SoundStream_setLoop(self->music, 1);
        Title_beginFadeOut(self, 0.14f);
        Task_setStep(task, MODE_FADE_OUT);
        break;
    case MODE_WAIT:
        if (TextMenu_update(&self->mainMenu, 0, 0, 0)) {
            self->idleSeconds = 0;
            SoundStream_setLoop(self->music, 1);
            makeName(&name, "COM3_NSYS_Cursor");
            sound_play(name);
            chosen = *CursorGrid_getPlace(&self->mainMenu);
            for (s32 i = 0; i < MENU_ROWS; i++) {
                if (i == chosen.row)
                    restart(self->pictures.slots, i + TITLE_MENU_ENTRY, UI_ONCE);
                else if (getMode(self->pictures.slots, i + TITLE_MENU_ENTRY) != UI_REMOVE)
                    restart(self->pictures.slots, i + TITLE_MENU_ENTRY, UI_HOLD);
            }
        } else if (MenuKeys_get(pad, 0) == MENU_ACCEPT || MenuKeys_get(pad, 0) == MENU_START) {
            self->idleSeconds = 0;
            SoundStream_setLoop(self->music, 1);
            makeName(&name, "COM3_NSYS_OK");
            sound_play(name);
            self->result = true;
            chosen = *CursorGrid_getPlace(&self->mainMenu);
            restart(self->pictures.slots, chosen.row + TITLE_MENU_ENTRY, UI_ONCE);
            Title_beginFadeOut(self, 0.14f);
            Task_setStep(task, MODE_FADE_OUT);
        }
        break;
    }
}

enum SmallMenuStep { SMALL_OPEN = 0, SMALL_FADE_IN = 1, SMALL_WAIT = 2, SMALL_FADE_OUT = 3 };

/* The menu "continue": play on, load from the memory card, back. While it opens, the music fades out and stops. Afterwards
 * `result` says whether an entry was accepted. "Play on" is half as bright if there is no game to play on (Title_run lets the
 * cursor skip it). */
void Title_runContinueSelect(Title *self, MenuTask *task)
{
    MenuPad *pad = menuKeys;
    GridCell chosen;
    Name name;
    switch (Task_getStep(task)) {
    case SMALL_OPEN:
        self->pictures.slots.mode[TITLE_CONTINUE_MENU] = UI_ONCE;
        chosen = *CursorGrid_getPlace(&self->continueMenu);
        SHOW_CHOICE(self, TITLE_CONTINUE_ENTRY, CONTINUE_ROWS, chosen)
        self->pictures.slots.mode[TITLE_CONTINUE_HELP] = UI_ONCE;
        Title_beginFadeIn(self, 0.3f);
        Task_nextStep(task);
        /* fall through */
    case SMALL_FADE_IN: {
        Title_updateFade(self);
        GameLayoutSet_setOpacity(self->opacity, &self->pictures, TITLE_CONTINUE_MENU, 0);
        if (!self->canPlayOn)
            GameLayoutSet_setOpacity(self->opacity * 0.5f, &self->pictures, TITLE_CONTINUE_ENTRY + ROW_PLAY_ON, 0);
        f32 full = 1.0f;
        SoundStream_setVolume(self->music, (s32)(SoundConfig_getMusicVolume(D_006981A8, full) * (full - self->opacity) * 100.0f));
        if (!Title_isFading(self)) {
            SoundStream_stop(self->music, 1);
            Task_nextStep(task);
        }
        break;
    }
    case SMALL_WAIT:
        if (TextMenu_update(&self->continueMenu, 0, 0, 0)) {
            makeName(&name, "COM3_NSYS_Cursor");
            sound_play(name);
            chosen = *CursorGrid_getPlace(&self->continueMenu);
            SHOW_CHOICE(self, TITLE_CONTINUE_ENTRY, CONTINUE_ROWS, chosen)
        } else if (MenuKeys_get(pad, 0) == MENU_ACCEPT || MenuKeys_get(pad, 0) == MENU_START
                   || MenuKeys_get(pad, 0) == MENU_CANCEL) {
            if (MenuKeys_get(pad, 0) == MENU_ACCEPT || MenuKeys_get(pad, 0) == MENU_START) {
                makeName(&name, "COM3_NSYS_OK");
                sound_play(name);
                chosen = *CursorGrid_getPlace(&self->continueMenu);
                restart(self->pictures.slots, chosen.row + TITLE_CONTINUE_ENTRY, UI_ONCE);
                self->result = true;
            } else if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
                makeName(&name, "COM3_NSYS_Cansel");
                sound_play(name);
                self->result = false;
            }
            self->pictures.slots.mode[TITLE_CONTINUE_HELP] = UI_REWIND;
            Title_beginFadeOut(self, 0.14f);
            Task_nextStep(task);
        }
        break;
    case SMALL_FADE_OUT:
        Title_updateFade(self);
        GameLayoutSet_setOpacity(self->opacity, &self->pictures, TITLE_CONTINUE_MENU, 0);
        if (!self->canPlayOn)
            GameLayoutSet_setOpacity(self->opacity * 0.5f, &self->pictures, TITLE_CONTINUE_ENTRY + ROW_PLAY_ON, 0);
        if (!Title_isFading(self))
            delete task;
        break;
    }
}

static inline bool hasText(const TextHandle &text) { return (u8)SHandle_isAlive(text.value); }
static inline void *getText(const TextHandle &text) { return (void *)SHandle_h2p(text.value); }

/* Asks whether to start the survival mode; on a demo disc whether to quit. Afterwards `result` is true for "yes". */
void Title_runSurvivalSelect(Title *self, MenuTask *task)
{
    MenuPad *pad = menuKeys;
    GridCell chosen;
    Name otherStyle, name;
    switch (Task_getStep(task)) {
    case SMALL_OPEN:
        self->pictures.slots.mode[TITLE_SURVIVAL_MENU] = UI_ONCE;
        chosen = *CursorGrid_getPlace(&self->survivalMenu);
        SHOW_CHOICE(self, TITLE_SURVIVAL_ENTRY, SURVIVAL_ROWS, chosen)
        self->pictures.slots.mode[TITLE_CONTINUE_HELP] = UI_ONCE;
        Title_beginFadeIn(self, 0.3f);
        if (hasText(self->survivalText))
            CTask_kill(getText(self->survivalText));
        Task_nextStep(task);
        /* fall through */
    case SMALL_FADE_IN:
        Title_updateFade(self);
        GameLayoutSet_setOpacity(self->opacity, &self->pictures, TITLE_SURVIVAL_MENU, 0);
        if (self->opacity > 0.1f && !hasText(self->survivalText)) {
#ifdef VERSION_SCPS_15096
            makeName(&name, "default");
            self->survivalText.value = text_create(D_JP_006C4F40, "survival_select", name);
#else
            if (isDemo()) {
                makeName(&name, "default");
                self->survivalText.value = text_create("monitor", "quit_demo", name);
            } else {
                makeName(&otherStyle, "default");
                self->survivalText.value = text_create("monitor", "survival_select", otherStyle);
            }
#endif
#ifdef VERSION_SCPS_15096
            Vec offset = (Vec)pack(0.125f, 32.0f / pictureHeight, 0, 0);
#else
            Vec offset = (Vec)pack(0.03125f, 0.071428567f, 0, 0);
#endif
            UiSprite *window = GameLayoutSet_getSprite(&self->pictures, TITLE_SURVIVAL_WINDOW, 0);
            Vec place = (Vec)pack(window->left, window->top, 0, 0);
            place = __builtin_mips5900_vadd(15, place, offset, place);
            TextLabel_setScreenPlace(getText(self->survivalText), (Words)place);
#ifdef VERSION_SCPS_15096
            TextLabel_setScale(getText(self->survivalText), pack(0.73f, 0.82f, 1, 1));
#else
            TextLabel_setScale(getText(self->survivalText), pack(0.5f, 0.8f, 1, 1));
#endif
            TextLabel_setStays(getText(self->survivalText), 1);
        }
        if (!Title_isFading(self))
            Task_nextStep(task);
        break;
    case SMALL_WAIT:
        if (TextMenu_update(&self->survivalMenu, 0, 0, 0)) {
            makeName(&name, "COM3_NSYS_Cursor");
            sound_play(name);
            chosen = *CursorGrid_getPlace(&self->survivalMenu);
            SHOW_CHOICE(self, TITLE_SURVIVAL_ENTRY, SURVIVAL_ROWS, chosen)
        } else if (MenuKeys_get(pad, 0) == MENU_ACCEPT || MenuKeys_get(pad, 0) == MENU_START
                   || MenuKeys_get(pad, 0) == MENU_CANCEL) {
            self->pictures.slots.mode[TITLE_CONTINUE_HELP] = UI_REWIND;
            UiSlots *slots = &self->pictures.slots;
            Title_beginFadeOut(self, 0.14f);
            if (MenuKeys_get(pad, 0) == MENU_ACCEPT || MenuKeys_get(pad, 0) == MENU_START) {
                makeName(&name, "COM3_NSYS_OK");
                sound_play(name);
                chosen = *CursorGrid_getPlace(&self->survivalMenu);
                restart(*slots, chosen.row + TITLE_SURVIVAL_ENTRY, UI_ONCE);
                self->result = chosen.row == ROW_YES;
                Task_nextStep(task);
            } else if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
                makeName(&name, "COM3_NSYS_Cansel");
                sound_play(name);
                self->result = false;
                Task_nextStep(task);
            }
        }
        break;
    case SMALL_FADE_OUT:
        Title_updateFade(self);
        GameLayoutSet_setOpacity(self->opacity, &self->pictures, TITLE_SURVIVAL_MENU, 0);
        if (self->opacity < 0.1f && hasText(self->survivalText))
            CTask_kill(getText(self->survivalText));
        if (!Title_isFading(self))
            delete task;
        break;
    }
}

/* ---- What is behind the menus ------------------------------------------------------------------------------------------ */

/* The backdrop without models: the picture "ui_title_bg", repeated, moves one pixel up and to the left in each frame. It
 * repeats every 128 pixels. */
void Title_runBackGround(Title *self, MenuTask *task)
{
    s32 step = Task_getStep(task);
    f32 one = 1.0f;

    switch (step) {
    case 0: {
        f32 zero = 0;
        spriteLayers_create(TITLE_LAYER_PATTERN, 8, 8);
        UiSprite *sprite = spriteLayers_newSprite(TITLE_LAYER_PATTERN);
        self->pattern = sprite;
        sprite->x = zero;
        sprite->y = zero;
        spriteLayers_addTexture(TITLE_LAYER_PATTERN, "ui_title_bg");
        Sprite_setTexture(self->pattern, spriteLayers_findTexture(TITLE_LAYER_PATTERN, "ui_title_bg"), -1, -1);
        self->pattern->mode = 4;
        Sprite_setRect(self->pattern, zero, zero, 1.6f, 1.6f);
        {
            UiSprite *pattern = self->pattern;
            pattern->textureWidth = pattern->width;
            pattern->textureHeight = pattern->height;
            pattern->flags = (pattern->flags | 0x40000) & ~2;
            Sprite_setPriority(pattern, 0, 1);
        }
        Task_nextStep(task);
        return;
    }
    case 1: {
        UiSprite *pattern = self->pattern;
        pattern->x = pattern->x - one;
        pattern->y = pattern->y - one;
        if (pattern->x < -128.0f) {
            pattern->x = pattern->x + 128.0f;
            pattern->y = pattern->y + 128.0f;
        }
        return;
    }
    case 2:
        return;
    }
}
}

/* ---- The logo ---------------------------------------------------------------------------------------------------------- */

static inline f32 wrapAngle(f32 value)
{
    f32 turns = value / 6.2831855f;
    /* matching device: both conversions are written out, so that the number stays in a float register. */
    asm("cvt.w.s %0,%1" : "=f"(turns) : "f"(turns));
    asm("cvt.s.w %0,%1" : "=f"(turns) : "f"(turns));
    return value - turns * 6.2831855f;
}

/* From 0 to 1 and back to 0 during a phase. */
static inline f32 wave()
{
    return fastSin(titleLogo_remaining * 3.1415927f / titleLogo_duration);
}

/* What the logo does. Only the Japanese version has the part with the swings; the others go from the bounce to rest. */
enum LogoPhase {
    LOGO_BEGIN = 0,
    LOGO_FALL = 1,                  /* from above to its place */
    LOGO_LAND = 2,                  /* it is pressed flat for a moment */
    LOGO_BOUNCE = 3,
    LOGO_SWING_1 = 10, LOGO_HOLD_1 = 11,    /* from side to side, each time larger */
    LOGO_SWING_2 = 12, LOGO_HOLD_2 = 13,
    LOGO_SWING_3 = 14, LOGO_HOLD_3 = 15,
    LOGO_SWING_4 = 16,
    LOGO_PRESS_FLAT = 20,           /* wider and flatter until it is three times as wide; START goes here at once */
    LOGO_WOBBLE = 30,               /* begins at its normal size again */
    LOGO_REST = 99                  /* after every 300 frames it wobbles with a probability of 40 % */
};

extern "C" {
/* The logo "ui_title_logo". Its animation begins when the music is heard, and a moment later. The logo is drawn five times: the
 * sprites of the last frames stay as a trail, which can only be seen from the second swing to the end of LOGO_WOBBLE (in the later
 * versions, which have no swings, in LOGO_PRESS_FLAT and LOGO_WOBBLE). */
void Title_runLogo(Title *self, MenuTask *task)
{
    switch (Task_getStep(task)) {
    case 0:
        titleLogo_frames = 0;
        titleLogo_elapsed = 0;
        self->logoRise = 1.0f;
        self->logoIsDone = 0;
        spriteLayers_addTexture(TITLE_LAYER_MENU, "ui_title_logo");
        for (s32 i = 0; i < 5; ++i)
            titleLogo_trail[i] = NULL;
        Task_nextStep(task);
        break;
    case 1:
        if (!SoundStream_isPlaying(self->music, 1))
            return;
        Task_nextStep(task);
        /* fall through */
    case 2:
        if (SoundStream_isPlaying(self->music, 0)) {
            ++titleLogo_frames;
            ++titleLogo_elapsed;
        }
        break;
    }

#ifdef VERSION_SCPS_15096
    s32 start = secondsToFrames(0.33333331f);
#else
    s32 start = secondsToFrames(0.6666666f);
#endif
    if (titleLogo_elapsed < start)
        return;
    if (titleLogo_elapsed == start)
        titleLogo_phase = LOGO_BEGIN;
    if (self->logoIsDone && titleLogo_elapsed < secondsToFrames(3.333333f)) {
        titleLogo_elapsed = secondsToFrames(3.333333f);
        titleLogo_zoom = 1.0f;
        titleLogo_duration = titleLogo_remaining = secondsToFrames(0.16666666f);
        titleLogo_phase = LOGO_PRESS_FLAT;
        return;
    }

    f32 width = 1.0f, height = 1.0f;
    titleLogo_centerX = 0.5f;
    switch (titleLogo_phase) {
    case LOGO_BEGIN:
        titleLogo_drop = 0.0f;
        titleLogo_tilt = 0.0f;
        titleLogo_zoom = 0.0f;
        titleLogo_phase = LOGO_FALL;
        break;
    case LOGO_FALL:
        titleLogo_drop += 0.2f;
        if (titleLogo_drop >= 1.0f) {
            titleLogo_drop = 1.0f;
            titleLogo_angle = 0.0f;
            ++titleLogo_phase;
        }
        break;
    case LOGO_LAND: {
        f32 t = fastSin(titleLogo_angle);
        width += t * 0.02f;
        height = 0.9f - t * 0.4f;
        titleLogo_angle += 0.52359873f;
        if (titleLogo_angle > 3.141592f) {
            height = 1.0f;
            titleLogo_duration = titleLogo_remaining = secondsToFrames(0.49999997f);
            titleLogo_angle = 0.0f;
            ++titleLogo_phase;
        }
        break;
    }
    case LOGO_BOUNCE:
        if (--titleLogo_remaining <= 0) {
            titleLogo_duration = titleLogo_remaining = secondsToFrames(0.41666663f);
#ifdef VERSION_SCPS_15096
            titleLogo_phase = LOGO_SWING_1;
#else
            titleLogo_phase = LOGO_REST;
#endif
        } else {
            f32 t = fastSin(titleLogo_angle) * ((f32)titleLogo_remaining / titleLogo_duration);
            width += t * 0.03f;
            height -= t * 0.05f;
            titleLogo_angle = wrapAngle(titleLogo_angle + 0.52359873f);
        }
        break;
    case LOGO_SWING_1:
        titleLogo_tilt = wave() * -0.34906581f;
        titleLogo_centerX += titleLogo_tilt * 0.06f;
        if (--titleLogo_remaining <= 0) {
            titleLogo_remaining = secondsToFrames(0.33333331f);
            ++titleLogo_phase;
        }
        break;
    case LOGO_HOLD_1:
        titleLogo_tilt += 0.008726645f;
        if (--titleLogo_remaining <= 0) {
            titleLogo_duration = titleLogo_remaining = secondsToFrames(0.249999985f);
            ++titleLogo_phase;
        }
        break;
    case LOGO_SWING_2:
        titleLogo_tilt = wave() * 0.34906581f + 0.139626324f;
        titleLogo_centerX += titleLogo_tilt * 0.05f;
        titleLogo_drop += 0.01f;
        titleLogo_zoom += 0.03f;
        if (--titleLogo_remaining <= 0) {
            titleLogo_remaining = secondsToFrames(0.16666666f);
            ++titleLogo_phase;
        }
        break;
    case LOGO_HOLD_2:
        titleLogo_tilt += -0.008726645f;
        if (--titleLogo_remaining <= 0) {
            titleLogo_duration = titleLogo_remaining = secondsToFrames(0.249999985f);
            ++titleLogo_phase;
        }
        break;
    case LOGO_SWING_3:
        titleLogo_tilt = wave() * -0.34906581f + -0.034906581f;
        titleLogo_centerX += titleLogo_tilt * 0.05f;
        titleLogo_drop += 0.02f;
        titleLogo_zoom += 0.06f;
        if (--titleLogo_remaining <= 0) {
            titleLogo_remaining = secondsToFrames(0.16666666f);
            ++titleLogo_phase;
        }
        break;
    case LOGO_HOLD_3:
        titleLogo_tilt += 0.008726645f;
        if (--titleLogo_remaining <= 0) {
            titleLogo_duration = titleLogo_remaining = secondsToFrames(0.383333296f);
            ++titleLogo_phase;
        }
        break;
    case LOGO_SWING_4:
        titleLogo_tilt = wave() * 0.52359873f + 0.139626324f;
        titleLogo_centerX += titleLogo_tilt * 0.05f;
        titleLogo_drop += 0.04f;
        titleLogo_zoom += 0.15f;
        if (--titleLogo_remaining <= 0) {
            titleLogo_duration = titleLogo_remaining = secondsToFrames(0.33333331f);
            titleLogo_phase = LOGO_PRESS_FLAT;
        }
        break;
    case LOGO_PRESS_FLAT: {
        f32 t = (f32)titleLogo_remaining / titleLogo_duration;
        titleLogo_tilt *= 0.9f;
        titleLogo_zoom *= 0.8f;
        titleLogo_drop = 1.0f;
        height = t * 0.6f + 0.1f;
        width = 3.0f - 2.0f * t;
        if (--titleLogo_remaining <= 0) {
            titleLogo_duration = titleLogo_remaining = secondsToFrames(0.49999997f);
            titleLogo_phase = LOGO_WOBBLE;
        }
        break;
    }
    case LOGO_WOBBLE:
        if (--titleLogo_remaining <= 0) {
            titleLogo_phase = LOGO_REST;
        } else {
            f32 t = (f32)titleLogo_remaining / titleLogo_duration;
            f32 a = fastSin(titleLogo_angle) * t;
            f32 b = fastSin(titleLogo_angle * 0.5f) * t;
            width += a * 0.09f;
            height -= a * 0.04f;
            titleLogo_centerX = 0.5f;
            titleLogo_drop = 1.0f;
            titleLogo_tilt = b * -0.08726645f;
            titleLogo_zoom = 0.0f;
            titleLogo_angle = wrapAngle(titleLogo_angle + 0.52359873f);
        }
        break;
    case LOGO_REST:
        width = height = 1.0f;
        titleLogo_centerX = 0.5f;
        titleLogo_drop = 1.0f;
        titleLogo_tilt = 0.0f;
        titleLogo_zoom = 0.0f;
        self->logoIsDone = 1;
        titleLogo_elapsed = secondsToFrames(3.333333f);
        if (titleLogo_frames % 300 == 0 && Random_nextFloat(gameRandom) < 0.4f) {
            titleLogo_duration = titleLogo_remaining = secondsToFrames(0.49999997f);
            titleLogo_phase = LOGO_WOBBLE;
        }
        break;
    }

    f32 opacity = self->logoOpacity;
    if (titleLogo_trail[4])
        Sprite_setPriority(titleLogo_trail[4], 9, 1);
    for (s32 i = 4; i > 0; --i)
        titleLogo_trail[i] = titleLogo_trail[i - 1];
    for (s32 i = 0; i < 5; ++i) {
        f32 alpha;
        if (titleLogo_phase >= LOGO_SWING_2 && titleLogo_phase <= LOGO_WOBBLE)
            alpha = titleLogo_trailOpacity[i];
        else
            alpha = i == 0 ? 128.0f : 0.0f;
        UiSprite *old = titleLogo_trail[i];
        if (old)
            tint(old, ((u32)(alpha * opacity) << 24) | 0x808080);
    }
    titleLogo_trail[0] = spriteLayers_newSprite(TITLE_LAYER_MENU);
    Sprite_setTexture(titleLogo_trail[0], spriteLayers_findTexture(TITLE_LAYER_MENU, "ui_title_logo"), -1, -1);
    UiSprite *logo = titleLogo_trail[0];
    f32 zero = 0.0f;
    logo->u0 = zero;
    logo->v0 = zero;
    logo->u1 = 0.995f;
    logo->v1 = 0.995f;
    logo->scaleCenterX = 0.5f;
    logo->scaleCenterY = 0.6f;
    logo->turnCenterX = 0.5f;
    logo->turnCenterY = 0.6f;
    logo->scaleX = width + titleLogo_zoom;
#ifdef VERSION_SCPS_15096
    logo->scaleY = height + titleLogo_zoom;
#else
    logo->scaleY = (height + titleLogo_zoom) * pictureHeight * 0.002232142724f;
#endif
    logo->scaleZ = 1.0f;
    f32 x = titleLogo_centerX - 0.5f;
#ifdef VERSION_SCPS_15096
    f32 y = 160.0f / pictureHeight + 0.5f - (1.0f - titleLogo_drop) * 0.5f - self->logoRise * 0.8f;
#else
    f32 y = pictureHeight * 0.00079719373f + 0.5f - (1.0f - titleLogo_drop) * 0.5f - self->logoRise * 0.8f;
#endif
    logo->left = x;
    logo->top = y;
    logo->angleX = zero;
    logo->angleY = zero;
    logo->angleZ = titleLogo_tilt * 1.57079637f;
    tint(logo, ((u32)(opacity * 128.0f) << 24) | 0x808080);
    logo->flags &= ~2;
    Sprite_setPriority(logo, 0, 0);
}
}

/* ---- The camera -------------------------------------------------------------------------------------------------------- */

#define PI 3.1415927f
#define TAU 6.2831855f

static inline f32 absolute(f32 v)
{
    f32 r;
    /* matching device: the instruction, because the function of the compiler gives another order. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}

static inline Vec addVec(Vec a, Vec b)
{
    Vec t = __builtin_mips5900_vadd(15, a, b, t);
    return t;
}

/* The point y above another one. */
static inline u128 above(const Vec4 &v, f32 y)
{
    Vec t = __builtin_mips5900_vadd(15, (Vec)v.quad, (Vec)packq(0.0f, y, 0.0f, 0.0f), t);
    return (u128)t;
}

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, (Vec)m.x, v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.y, v, 2, v);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.z, v, 4, v);
    return __builtin_mips5900_vmaddbc(15, a, (Vec)m.w, v, 8, v);
}

/* A matrix that is the identity at first. */
struct Rotation : Matrix {
    Rotation() { Matrix_construct(this); }
};

static inline Rotation rotationY(f32 a)
{
    Rotation m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 x = packq(c, 0.0f, -s, 0.0f), y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         z = simd_Vector_make(s, 0.0f, c, 0.0f), w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Rotation(m);
}

static inline Rotation rotationX(f32 a)
{
    Rotation m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 x = packq(1.0f, 0.0f, 0.0f, 0.0f), y = simd_Vector_make(0.0f, c, s, 0.0f),
         z = simd_Vector_make(0.0f, -s, c, 0.0f), w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Rotation(m);
}

static inline Rotation operator*(const Rotation &a, const Rotation &b)
{
    Rotation r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

inline void Title::turnLook(s32 axis, f32 by)
{
    cameraLook[axis] = cameraLook[axis] + by;
    if (cameraLook[axis] >= PI) cameraLook[axis] = cameraLook[axis] - TAU;
    if (cameraLook[axis] <= -PI) cameraLook[axis] = cameraLook[axis] + TAU;
}

extern "C" {
/*
 * Looks at the middle of the two players and all monkeys. It stands while the logo falls down; then Title_run sends it to
 * CAMERA_CIRCLES. On its way around it comes nearer and goes away, is higher from the side, and stays above the ground.
 *
 * The second controller can move it (left over from the development): the left stick changes the distance and turns it, the right
 * one turns it and changes the height.
 */
void Title_runCamera(Title *self, MenuTask *task)
{
    if (game_buildKind == 0) {
        TwoPads *pads = (TwoPads *)pads_states;
        self->cameraDistance += pads->second.leftY;
        self->turnLook(1, pads->second.leftX * 0.013089969f);
        self->turnLook(0, pads->second.rightY * 0.013089969f);
        self->turnLook(1, pads->second.rightX * 0.013089969f);
        /* A copy that nothing reads; retail makes it as well. */
        PadState last = pads->second;
    }

    switch (Task_getStep(task)) {
    case CAMERA_STANDS:
        break;
    case CAMERA_CIRCLES:
        self->cameraTurn += TAU / (f32)secondsToFrames(30.0f);
        if (self->cameraTurn >= PI) self->cameraTurn -= TAU;
        if (self->cameraTurn <= -PI) self->cameraTurn += TAU;
        break;
    case CAMERA_END:
        delete task;
        return;
    }

    Vec4 middle;
    middle.quad = packq(0.0f, 0.0f, 0.0f, 0.0f);
    for (s32 i = 0; i < TITLE_PLAYERS; i++) {
        Vec sum = addVec((Vec)middle.quad, (Vec)self->playerPlaces[i].quad);
        middle.quad = (u128)sum;
    }
    Vec total = (Vec)middle.quad;
    f32 figures = 2.0f;
    for (s32 i = 0; i < TITLE_APES; i++) {
        if (self->apes[i]) {
            total = addVec(total, (Vec)self->apePlaces[i].quad);
            figures += 1.0f;
        }
    }
    Vec average = __builtin_mips5900_vmulf(15, total, 1.0f / figures, average);
    middle.quad = (u128)average;

    Rotation turn;
    turn = rotationY(self->cameraLook[1] + self->cameraTurn + fastSin(self->cameraTurn + PI) * 0.7853982f);
    f32 tilt = absolute(fastSin(self->cameraTurn)) * -0.3926991f;
    turn = turn * rotationX(self->cameraLook[0] + tilt);

    f32 height = absolute(fastSin(self->cameraTurn)) * 10.0f + 20.0f;
    Vec target = (Vec)middle.quad;
    target = addVec(target, (Vec)packq(0.0f, height, 0.0f, 0.0f));
    self->cameraTarget.quad = (u128)target;
    f32 distance = self->cameraDistance + absolute(fastSin(self->cameraTurn)) * 40.0f;
    Vec place = addVec(target, transform(turn, (Vec)packq(0.0f, 0.0f, distance, 0.0f)));
    self->cameraPlace.quad = (u128)place;

    /* The ground repeats every 512 units along x and z. */
    Vec4 eye;
    eye.quad = (u128)place;
    for (s32 i = 0; i < 3; i += 2) {
        if (eye[i] < -256.0f) eye[i] = eye[i] + 512.0f;
        else if (eye[i] > 256.0f) eye[i] = eye[i] - 512.0f;
    }

    /* No ground below: the camera is inside of a hill, so it goes one unit above it. */
    Hit below;
    LineHit_constructAnyRadius(&below, above(eye, -1.0f), above(eye, -1000.0f), 0, 0.0f, 0, 0);
    if (!below.hit) {
        Hit ground;
        LineHit_constructAnyRadius(&ground, above(eye, 1000.0f), above(eye, -1000.0f), 0, 0.0f, 0, 0);
        if (ground.hit) {
            eye.quad = (u128)ground.point;
            self->cameraPlace[1] = eye[1] + 1.0f;
        }
    }

    void *camera = D_0064943C;
    Vec y = __builtin_mips5900_vsub(13, unit, unit, y);
    y = __builtin_mips5900_vaddbc(2, unit, unit, 8, y);
    Vec up = __builtin_mips5900_vsub(15, unit, unit, up);
    up = __builtin_mips5900_vsub(15, up, y, up);
    SceneCamera_lookAt(camera, self->cameraPlace.quad, self->cameraTarget.quad, (u128)up, 0.0f);
    SceneCamera_setWide(camera, 1);
}
}

/* ---- Tables ------------------------------------------------------------------------------------------------------------- */

inline void *operator new(unsigned int, void *place) { return place; }

struct Offset {
    s128 v;

    Offset(f32 x, f32 y, f32 z, f32 w) { v = packed(x, y, z, w); }

    static s128 packed(f32 x, f32 y, f32 z, f32 w)
    {
        s128 r = (s128)__builtin_mips5900_ppacw((m2c_ee_v4si)m2c_ee_ppacw_bits(w, z), (m2c_ee_v4si)m2c_ee_ppacw_bits(y, x));
        return r;
    }
};

struct TableName {
    s128 words[2];

    TableName(const char *text) { makeName((Name *)this, text); }
};

/* The offsets are pixels of a 512-pixel line. */
#define PUT(px) new (p++) Offset((px) / 512.0f, 0, 0, 0);

/* matching device: expand each row in place and keep its start and cursor apart, as a compiler-generated array
 * initialisation does. The number of instructions decides where the compiler starts a new base address. */
#define ROW2(a, b) { Offset *first = *row; Offset *p = first; PUT(a) PUT(b) ++row; }
#define ROW3(a, b, c) { Offset *first = *row; Offset *p = first; PUT(a) PUT(b) PUT(c) ++row; }
#define ROW4(a, b, c, d) { Offset *first = *row; Offset *p = first; PUT(a) PUT(b) PUT(c) PUT(d) ++row; }

/*
 * What the compiler makes from the tables of this file, before the program begins: how far each entry of a menu is moved to the right, in
 * a row for each edition (language_current), then the grounds and the places of the monkeys for the case that no random ones are found. The
 * Japanese version has no tables for editions.
 */
extern "C" {
void title_constructTables(s32 isStart, s32 priority)
{
#ifndef VERSION_SCPS_15096
    if (((priority ^ 65535) | (isStart ^ 1)) == 0) {
        Offset (*table)[4] = (Offset (*)[4])titleMenu_textOffsets;
        Offset (*row)[4] = table;
        ROW4(0, 0, 0, 0)
        ROW4(0, 0, 0, 0)
        ROW4(22, 0, 12, 4)
        ROW4(22, 0, 12, -10)
        ROW4(28, 6, 20, 12)
        ROW4(32, 2, 20, -2)
        ROW4(18, 4, 2, -20)
        ROW4(6, 4, 20, 20)
        ROW4(20, 8, 16, -22)
        ROW4(28, 0, 20, 0)
        ROW4(32, 0, 20, -33)
        ROW4(18, 0, 2, -20)
        ROW4(6, 4, 20, -14)
        ROW4(20, 0, 16, -30)
        ROW4(8, -8, 28, 8)
    }
    if (((priority ^ 65535) | (isStart ^ 1)) == 0) {
        Offset (*table)[3] = (Offset (*)[3])titleContinue_textOffsets;
        Offset (*row)[3] = table;
        ROW3(0, -8, 8)
        ROW3(0, 0, 0)
        ROW3(-8, 16, 2)
        ROW3(0, 0, 0)
        ROW3(-4, 16, 16)
        ROW3(-8, 12, 8)
        ROW3(-4, 12, 18)
        ROW3(-6, 4, 10)
        ROW3(-2, 12, 6)
        ROW3(0, 0, 0)
        ROW3(0, 0, 0)
        ROW3(0, 0, 0)
        ROW3(0, 0, 0)
        ROW3(0, 0, 0)
        ROW3(0, 0, 0)
    }
    if (((priority ^ 65535) | (isStart ^ 1)) == 0) {
        Offset (*table)[2] = (Offset (*)[2])titleSurvival_textOffsets;
        Offset (*row)[2] = table;
        ROW2(0, 16)
        ROW2(0, 0)
        ROW2(-4, 12)
        ROW2(30, 36)
        ROW2(0, 26)
        ROW2(-20, 20)
        ROW2(16, 26)
        ROW2(34, 20)
        ROW2(30, 16)
        ROW2(32, 38)
        ROW2(42, 30)
        ROW2(44, 38)
        ROW2(36, 32)
        ROW2(45, 40)
        ROW2(16, 8)
    }
#endif
    if (((priority ^ 65535) | (isStart ^ 1)) == 0) {
        TableName *table = (TableName *)title_groundModels;
        TableName *p = table;
        new (p) TableName("roop_cas_jimen01");
        ++p;
        new (p) TableName("roop_wes_jimen01");
        ++p;
        new (p) TableName("roop_edo_jimen01");
        ++p;
        new (p) TableName("roop_ara_jimen01");
        ++p;
        new (p) TableName("roop_hon_jimen01");
        ++p;
    }
    if (((priority ^ 65535) | (isStart ^ 1)) == 0) {
        Offset *table = (Offset *)title_apePlaces;
        Offset *p = table;
        new (p) Offset(9.771832f, 0, 12, 0);
        ++p;
        new (p) Offset(-5.831096f, 0, 12, 0);
        ++p;
        new (p) Offset(16.4581f, 0, -3.355274f, 0);
        ++p;
        new (p) Offset(-17.858366f, 0, 5.031433f, 0);
        ++p;
        new (p) Offset(0.385928f, 0, -6.866293f, 0);
        ++p;
    }
}

void title_initializeFile()
{
    title_constructTables(1, 0xFFFF);
}
}

/* Makes a task that calls a method of the title in every frame. All tasks here have priority 16; 0 to 32 are possible. */
extern "C" MenuTask *Title_addTask(Title *self, const char *name, TitleMethod method, s32 priority)
{
    ADD_TASK_BODY(self, name, method, priority);
}
