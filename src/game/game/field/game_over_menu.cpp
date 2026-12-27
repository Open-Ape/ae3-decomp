/*
 * The screen "game over", the second half of the original file field.cpp. It stays a file of its own because nothing in it needs
 * the scenes. include/game/game/game_over_menu.h explains it.
 */
#include "game/game/game_over_menu.h"
#include "demo_disc.h"
#include "game/game/play_status.h"
#include "game/game/field.h"
#include "game/screen/menu_keys.h"
#include "game/screen/sprite_layer.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Octaword Name;
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long DoubleWords __attribute__((vector_size(16)));

/* matching device: the constant (0, 0, 0, 1) in its register. */
register Vec unit asm("vf0");

/* A name that the program holds ready with all its 32 letters. */
union NameConstant {
    char text[32];
    Name name;
};
#define CONSTANT(text) (*({ static const NameConstant constant = {text}; &constant.name; }))
#define NAME(text) Name(CONSTANT(text))      /* a copy of it */

/* matching device: a name passed by value; the separate type gives it its own place on the stack. */
struct NameArgument { u128 parts[2]; };

struct Matrix { s128 rows[4]; };

struct ActorPart {
    u8 unknown_00[0x30];
    bool hidden;                    /* 0x30 */
};

struct Actor {
    u8 unknown_000[0x40];
    s128 position;                  /* 0x040 */
    u8 unknown_050[0x100 - 0x050];
    f32 frame;                      /* 0x100: of the motion */
    u8 unknown_104[0x72];
    u8 waits;                       /* 0x176: probably: the motion does not go on by itself */
    u8 unknown_177[9];

    ~Actor() throw() { destruct(); }
    void destruct() throw() asm("Puppet_destruct");
};                                  /* 0x180 */

/* The question whether the player wants to save. */
struct SaveDialog {
    bool wasOpen, open;

    virtual ~SaveDialog() throw();
    virtual void update();
    virtual void draw();
};

extern "C" {
extern f32 game_pictureRate;                      /* frames in a second */
extern f32 game_pictureTime;                      /* seconds of this frame */
extern void *D_0064943C;                    /* the camera */
extern u8 gameRandom[];                     /* the random numbers */

Name Octaword_fromText(const char *);
f32 fastSin(f32);
f32 fastCos(f32);
f32 Random_nextFloat(void *random);            /* 0.0 to 1.0 */
s32 Random_int(void *random, s32 from, s32 to);
s32 secondsToFrames(f32 seconds);             /* in frames */

/* effects */
void *EffectHandle_placement(EffectHandle *);
EffectHandle effects_playAt(NameArgument name, s128 position);
void EffectPlacement_setMatrix(void *effect, const Matrix *);

/* the curtain between two pictures */
s32 screenFade_isBusy();                        /* it still moves */
void screenFade_toBlack(f32 seconds);            /* closes it */
void screenFade_fromBlack(f32 seconds);            /* opens it */

/* models with motions */
void Puppet_constructInScene(Actor *self, s32, Name scene, s128 position, s128 forward, Name model, Name name); /* constructor */
void Puppet_addShapes(Actor *self, const Name &motions);
void Puppet_setPosition(Actor *self, const s128 *position);
f32 Puppet_getAngle(Actor *self);             /* the angle in which it looks */
void Puppet_setAngle(Actor *self, f32 angle);
void Puppet_attachModel(Actor *self, const Name &part);  /* puts a part on: a head, trousers, something in the hand */
void Puppet_applyMotions(Actor *self);
s32 Puppet_setMotion(Actor *self, const Name &motion, s32, s32, f32 blend);
void Puppet_replaceTexture(Actor *self, const Name &to, const Name &from);  /* another texture */
void Puppet_createSimulations(Actor *self);
f32 Puppet_getMotionLength(Actor *self, s32, s32);   /* length of the motion in frames */
Matrix Puppet_markMatrixByName(Actor *self, const Name &place);
void Puppet_preDraw(Actor *self);
void Puppet_draw(Actor *self);
void Puppet_update(Actor *self);
void Puppet_updateSimulations(Actor *self);
ActorPart *Scene_findModel(void *model, const Name &part);
void *getSceneManager();                      /* everything that is drawn */
void *SceneManager_find(void *, const Name &);

SaveDialog *memoryCard_createSaveQuery();
void SceneCamera_lookAt(void *camera, u128 position, u128 target, u128 down, f32);

/* sounds */
s32 SHandle_isAlive(s32 sound);               /* it still plays */
void sound_stop(s32 sound, s32);         /* stops it */
s32 sound_play(const Name &sound);       /* plays it */

f32 simd_Vector_get(u128 vector, s32 index);
u128 simd_Vector_with(u128 vector, s32 index, f32 value);
}

/* matching device: single instructions that have no form in C: two numbers side by side, and the parts of a vector. */
static inline s128 packPair(f32 high, f32 low)
{
    s128 pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}

static inline s128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = packPair(y, x);
    s128 zw = packPair(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 getX(s128 vector)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(vector));
    return x;
}

static inline f32 getZ(s128 vector) { return getX((s128)__builtin_mips5900_pcpyud((DoubleWords)vector, (DoubleWords)(s128)0)); }

/* (0, 0, 1, 0) */
static inline s128 forward()
{
    Vec v;
    /* matching device: the two halves are written one after the other, together all four numbers. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    return (s128)v;
}

static inline s128 scale(s128 a, f32 factor) { return (s128)__builtin_mips5900_vmulf(15, (Vec)a, factor, (Vec)a); }
static inline Vec scaleFloats(Vec v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }
static inline void *findStageModel(const Name &name) { return SceneManager_find(getSceneManager(), name); }

/* matching device: the name is copied one half at a time and then handed on by value. */
static inline EffectHandle makeLamp(const Name &source, s128 position)
{
    s128 low = *(const s128 *)&source.lo;
    s128 high = *(const s128 *)&source.hi;
    Name name;
    *(s128 *)&name.lo = low;
    *(s128 *)&name.hi = high;
    return effects_playAt(*(const NameArgument *)&name, position);
}

/* matching device: the same pointer without the bytes, for reads that need no order. */
static inline Actor *&monkeyAt(GameOverMenu *menu, s32 i) { return *(Actor **)&menu->monkeys[i]; }

static inline f32 random() { return Random_nextFloat(gameRandom); }

static inline void setColor(Sprite *sprite, u32 color)
{
    sprite->colors[0] = color;
    sprite->colors[1] = color;
    sprite->colors[2] = color;
    sprite->colors[3] = color;
}

/* A step that does nothing, for a time. */
static inline void wait(Task *task, f32 seconds) { Task_pushStep(task, 0x80000000, secondsToFrames(seconds)); }

/* The steps of the screen. The last four are pushed or set by others. */
enum GameOverStep {
    STEP_LOAD,
    STEP_START_CAMERA,
    STEP_SPEAK,
    STEP_WAIT_CAMERA,
    STEP_SHOW_WORDS,
    STEP_WAIT_BUTTON,
    STEP_BEGIN_FADE,
    STEP_FADE,
    STEP_OPEN_DIALOG,
    STEP_DIALOG,
    STEP_LIGHTEN,                   /* 10 */
    STEP_DARKEN,
    STEP_WAIT_CURTAIN,
    STEP_END                        /* 13 */
};

/* Its two layers of sprites. */
enum {
    LAYER_WORDS = LAYER_00,
    LAYER_SHADE = LAYER_00 + 29     /* LAYER_29, behind the words */
};

enum CameraStep {
    CAMERA_RESTS,
    CAMERA_BEGIN,
    CAMERA_MOVES,
    CAMERA_END
};

extern "C" {
Task *GameOverMenu_addTask(GameOverMenu *self, const char *name, void (GameOverMenu::*method)(Task *), s32 group);
f32 GameOverMenu_fade(GameOverMenu *self);
void GameOverMenu_moveMonkeys(GameOverMenu *self);
f32 GameOverMenu_turnTowards(GameOverMenu *, s128 from, s128 to, f32 angle, f32 step);
}

GameOverMenu::GameOverMenu()
{
    voice = 0;
    for (s32 i = 0; i < GAME_OVER_MONKEYS; i++)
        monkeys[i].actor = 0;
    dialog = 0;
    GameOverMenu_addTask(this, "TitleScreen", &GameOverMenu::run, 0x10);
}

/* Each of the three monkeys gets a body, something in its hand and sometimes a hat by chance: 8 of 10 are ordinary monkeys, 9 of 10
 * carry camera, microphone or board, 1 of 10 has a hat. */
void GameOverMenu::run(Task *task)
{
    const char *bodies[4] = {"ape_taz_body_b", "ape_bik1_body_b", "ape_bik2_body_b", "ape_hunr_body_b"};
    const char *extras[4] = {"ape_dir_r_megaphone_b", "ape_nab_r_otama_b", "ape_ext_r_popcorn_c", "ape_akz_r_flowerb_b"};
    const char *hats[2] = {"ape_prg_pir_b_piranha_b", "ape_prg_usap_h_ear_b"};
    const char *hands[3] = {"ape_ext_r_camera_b", "ape_ext_r_bigmike_b", "ape_ext_r_board_b"};
    MenuKeys *keys = menuKeys;

    switch (Task_getStep(task)) {
    case STEP_LOAD: {
        running = 0;
        for (s32 i = 0; i < 3; i++) {
            /* matching device: one variable holds all three random numbers. */
            f32 chance;
            chance = random();
            if (chance < 0.8f) {
                Actor *actor = new Actor;
                Puppet_constructInScene(actor, 0, Octaword_fromText("default"), makeVector(0.0f, 0.0f, 0.0f, 1.0f), forward(), Octaword_fromText("ape_nrm_body_b"), Octaword_fromText(""));
                monkeyAt(this, i) = actor;
                Puppet_attachModel(monkeys[i].actor, NAME("ape_nrmy_pants_b"));
            } else {
                s32 which = Random_int(gameRandom, 0, 4);
                Actor *actor = new Actor;
                Puppet_constructInScene(actor, 0, Octaword_fromText("default"), makeVector(0.0f, 0.0f, 0.0f, 1.0f), forward(), Octaword_fromText(bodies[which]), Octaword_fromText(""));
                monkeyAt(this, i) = actor;
            }
            Puppet_attachModel(monkeys[i].actor, NAME("ape_nrm_head_b"));
            Puppet_attachModel(monkeys[i].actor, NAME("ape_nrm_heru_b"));
            Puppet_attachModel(monkeys[i].actor, NAME("ape_nrmy_eye_b"));
            chance = random();
            if (chance < 0.9f)
                Puppet_attachModel(monkeys[i].actor, Octaword_fromText(hands[i]));
            else
                Puppet_attachModel(monkeys[i].actor, Octaword_fromText(extras[Random_int(gameRandom, 0, 4)]));
            chance = random();
            if (chance < 0.1f)
                Puppet_attachModel(monkeys[i].actor, Octaword_fromText(hats[Random_int(gameRandom, 0, 2)]));
            Puppet_addShapes(monkeys[i].actor, NAME("ape_mark_default"));
            Puppet_createSimulations(monkeyAt(this, i));
            Actor *ape = monkeyAt(this, i);
            ape->waits = false;
            if (Puppet_setMotion(ape, Octaword_fromText("ape_nrm_run_b"), 1, 0, 0.0f))
                Puppet_applyMotions(ape);
            f32 length = Puppet_getMotionLength(ape, 0, 0);
            monkeyAt(this, i)->frame = length * random();
            Puppet_setAngle(monkeyAt(this, i), -1.5707964f);
            angles[i] = i * 1.5707964f + 1.5707964f;
            f32 x = fastSin(angles[i]);
            f32 z = fastCos(angles[i]) * 0.5f;
            *(s128 *)&points[i] = scale(makeVector(x, 0.0f, z, 0.0f), 18.0f);
            s128 start = makeVector(i * 18.0f + 28.0f, 0.0f, 8.0f, 0.0f);
            Puppet_setPosition(monkeyAt(this, i), &start);
            {
                Name to = NAME("ape_nrm01_blue_b");
                Name from = NAME("ape_nrm01_b");
                Puppet_replaceTexture(monkeys[i].actor, from, to);
            }
            lamps[i] = makeLamp(CONSTANT("fx_ape_LampBlue"), *(s128 *)&points[i]);
        }
        /* matching device: the constant is kept in a variable across the menu setup. */
        bool visible = true;
        screenFade_toBlack(0.0f);
        cameraPosition.quad = makeVector(0.0f, 7.8f, 8.0f, 0.0f);
        cameraTarget = makeVector(0.0f, 7.8f, -50.0f, 0.0f);
        GameOverMenu_addTask(this, "Camera", &GameOverMenu::moveCamera, 0x10);
        const char *group = "gameover";
        spriteLayers_create(LAYER_WORDS, 64, 0);
        spriteLayers_create(LAYER_SHADE, 8, 8);
        GameLayoutSet_load(&layouts, 0, LAYER_WORDS, "/etc/gameover", "ui_gameover", group);
        layouts.slots.modes[0] = LAYOUT_STILL;
        GameLayoutSet_takePicture(&layouts, 1, 0, group);
        layouts.slots.modes[1] = LAYOUT_HIDDEN;
        GameLayoutSet_takePicture(&layouts, 2, 0, "push_stt");
        layouts.slots.modes[2] = LAYOUT_HIDDEN;
        GameLayoutSet_takePicture(&layouts, 3, 0, "ui_gameover_bg");
        layouts.slots.modes[3] = LAYOUT_HIDDEN;
        s32 image = spriteLayers_addTexture(LAYER_SHADE, "ui_gameover_bg");
        shade = spriteLayers_newSprite(LAYER_SHADE);
        shade->x = 0.0f;
        shade->y = 0.0f;
        Sprite_setTexture(shade, image, -1, -1);
        Sprite_setRect(shade, 0.0f, 0.0f, 1.0f, 1.0f);
        shadeOpacity = 128.0f;
        setColor(shade, 0);
        shade->flags &= ~SPRITE_ONE_FRAME;
        Sprite_setPriority(shade, 0, 1);
        void *stage = findStageModel(NAME("default"));
        if (playerStatus.character == 0) {
            Scene_findModel(stage, Octaword_fromText("gov_tv_boy"))->hidden = visible;
            Scene_findModel(stage, Octaword_fromText("gov_tv_girl"))->hidden = 0;
        } else {
            Scene_findModel(stage, Octaword_fromText("gov_tv_boy"))->hidden = 0;
            Scene_findModel(stage, Octaword_fromText("gov_tv_girl"))->hidden = visible;
        }
        Task_nextStep(task);
        wait(task, 1.0f);
        Task_pushStep(task, STEP_LIGHTEN, 0);
        break;
    }
    case STEP_START_CAMERA:
        cameraTime = 3.0f;
        running = 1;
        cameraPosition.quad = makeVector(0.0f, 7.8f, 8.0f, 0.0f);
        cameraTarget = makeVector(0.0f, 7.8f, -50.0f, 0.0f);
        cameraGoal.quad = makeVector(0.0f, 10.0f, 40.0f, 0.0f);
        cameraTargetGoal = makeVector(0.0f, -10.0f, -50.0f, 0.0f);
        Task_setStep(TaskList_find(this, "Camera"), CAMERA_BEGIN);
        Task_nextStep(task);
        wait(task, 1.0f);
        break;
    case STEP_SPEAK: {
        /* matching device: an unused local keeps the retail stack offset of the name. */
        Name spare;
        Name name = Octaword_fromText("SaruV0007");
        voice = sound_play(name);
        Task_nextStep(task);
        break;
    }
    case STEP_WAIT_CAMERA:
        if (Task_getStep(TaskList_find(this, "Camera")) == CAMERA_RESTS) {
            Task_setStep(task, STEP_SHOW_WORDS);
            wait(task, 1.0f);
        }
        break;
    case STEP_SHOW_WORDS:
        layouts.slots.modes[1] = LAYOUT_ONCE;
        layouts.slots.modes[2] = LAYOUT_LOOP;
        timeLeft = 180.0f;
        Task_nextStep(task);
        break;
    case STEP_WAIT_BUTTON:
        if (isDemo())
            timeLeft -= game_pictureTime;
        if (MenuKeys_get(keys, KEY_REPEAT_NONE) == MENU_KEY_ACCEPT || MenuKeys_get(keys, KEY_REPEAT_NONE) == MENU_KEY_START || timeLeft < 0.0f) {
            if (timeLeft >= 0.0f)
                sound_play(Octaword_fromText("COM3_NSYS_OK"));
            if ((u8)SHandle_isAlive(voice))
                sound_stop(voice, 1);
            if (isDemo()) {
                Task_setStep(task, STEP_END);
                Task_pushStep(task, STEP_DARKEN, 0);
            } else {
                Task_nextStep(task);
            }
        }
        break;
    case STEP_BEGIN_FADE:
        setColor(shade, 0);
        layouts.slots.modes[2] = LAYOUT_HIDDEN;
        shadeOpacity = 104.0f;
        fade = 1.0f;
        fading = 1;
        fadeTime = -0.14f;
        Task_nextStep(task);
        break;
    case STEP_FADE: {
        LayoutSet *set = &layouts;
        GameOverMenu_fade(this);
        GameLayoutSet_setOpacity(set, 0, 0, fade);
        GameLayoutSet_setOpacity(set, 2, 0, fade);
        u32 color = (u32)(shadeOpacity - shadeOpacity * fade) << 24;
        setColor(shade, color);
        if (!fading)
            Task_nextStep(task);
        break;
    }
    case STEP_OPEN_DIALOG:
        dialog = memoryCard_createSaveQuery();
        dialog->open = 1;
        Task_nextStep(task);
        break;
    case STEP_DIALOG:
        dialog->wasOpen = dialog->open;
        dialog->update();
        if (dialog->open)
            dialog->draw();
        if (!dialog->open) {
            delete dialog;
            dialog = 0;
            Task_setStep(task, STEP_END);
            Task_pushStep(task, STEP_DARKEN, 0);
        }
        break;
    case STEP_LIGHTEN:
        screenFade_fromBlack(0.25f);
        Task_setStep(task, STEP_WAIT_CURTAIN);
        break;
    case STEP_DARKEN:
        screenFade_toBlack(0.25f);
        Task_setStep(task, STEP_WAIT_CURTAIN);
        break;
    case STEP_WAIT_CURTAIN:
        if (!screenFade_isBusy())
            Task_popStep(task);
        break;
    case STEP_END:
        GameLayoutSet_clear(&layouts);
        spriteLayers_delete(LAYER_SHADE);
        spriteLayers_delete(LAYER_WORDS);
        TaskList_deleteAll(this);
        return;
    }

    GameLayoutSet_update(&layouts);
    GameOverMenu_moveMonkeys(this);
    for (s32 i = 0; i < GAME_OVER_MONKEYS; i++) {
        if (monkeyAt(this, i)) {
            Puppet_preDraw(monkeyAt(this, i));
            Puppet_draw(monkeyAt(this, i));
            Puppet_update(monkeyAt(this, i));
            Puppet_updateSimulations(monkeyAt(this, i));
            Matrix lamp = Puppet_markMatrixByName(monkeyAt(this, i), NAME("mark_lamp"));
            EffectPlacement_setMatrix(EffectHandle_placement(&lamps[i]), &lamp);
        }
    }
}

/* One number of a vector. matching device: reading shifts it down with the instructions of the processor, writing goes through a function
 * of the game. */
struct VectorPart {
    IndexedVector *const vector;
    const s32 index;

    VectorPart(IndexedVector *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
    void operator=(f32 number) const;
};

inline VectorPart IndexedVector::operator[](s32 index) { return VectorPart(this, index); }

inline VectorPart::operator f32() const
{
    u128 shifted;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(vector->quad));
    f32 number;
    asm("sll %0,%1,0" : "=r"(number) : "r"(shifted));
    return number;
}

inline void VectorPart::operator=(f32 number) const
{
    vector->quad = simd_Vector_with(vector->quad, index, number);
}

/* Whether the camera has gone past its goal in x, y or z (i). */
inline bool GameOverMenu::hasPassedGoal(s32 i)
{
    return (cameraStep[i] > 0.0f && cameraPosition[i] > cameraGoal[i]) || (cameraStep[i] < 0.0f && cameraPosition[i] < cameraGoal[i]);
}

/* (0, -1, 0, 0) */
static inline Vec down()
{
    Vec up, v;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    v = __builtin_mips5900_vsub(15, unit, unit, up);
    return __builtin_mips5900_vsub(15, v, up, v);
}

/* Moves the camera in a straight line from cameraPosition to cameraGoal within cameraTime. */
void GameOverMenu::moveCamera(Task *task)
{
    switch (Task_getStep(task)) {
    case CAMERA_RESTS:
        break;
    case CAMERA_BEGIN:
        if (cameraTime == 0.0f) {
            cameraPosition.quad = cameraGoal.quad;
            Task_setStep(task, CAMERA_RESTS);
        } else {
            Vec way = __builtin_mips5900_vsub(15, (Vec)cameraGoal.quad, (Vec)cameraPosition.quad, unit);
            way = scaleFloats(way, 1.0f);
            way = scaleFloats(way, 1.0f / (game_pictureRate * cameraTime));
            cameraStep.quad = (u128)way;
            Task_nextStep(task);
        }
        break;
    case CAMERA_MOVES:
        cameraPosition.quad = (u128)__builtin_mips5900_vadd(15, (Vec)cameraPosition.quad, (Vec)cameraStep.quad, unit);
        for (s32 i = 0; i < 3; i++) {
            if (hasPassedGoal(i)) {
                const VectorPart &place = cameraPosition[i];
                const VectorPart &goal = cameraGoal[i];
                place = simd_Vector_get(goal.vector->quad, goal.index);
            }
        }
        if (sameName(cameraPosition.quad, cameraGoal.quad))
            Task_setStep(task, CAMERA_RESTS);
        break;
    case CAMERA_END:
        delete task;
        break;
    }
    Vec below = down();
    u128 target = cameraTarget;
    u128 position = cameraPosition.quad;
    SceneCamera_lookAt(D_0064943C, position, target, (u128)below, 0.0f);
}

extern "C" Task *GameOverMenu_addTask(GameOverMenu *self, const char *name, void (GameOverMenu::*method)(Task *), s32 group)
{
    return createTask(self, name, method, group);
}

GameOverMenu::~GameOverMenu()
{
    delete dialog;
    /* matching device: the register of the original; without it the deleting destructor uses another one. */
    register MonkeySlot *slot asm("s1") = monkeys;
    for (s32 i = 0; i < GAME_OVER_MONKEYS; i++)
        delete (slot++)->actor;
    if ((u8)SHandle_isAlive(voice))
        sound_stop(voice, 1);
    GameLayoutSet_clear(&layouts);
    spriteLayers_delete(LAYER_SHADE);
    spriteLayers_delete(LAYER_WORDS);
}

extern "C" {

f32 GameOverMenu_fade(GameOverMenu *self)
{
    f32 fade = self->fade + 1.0f / (game_pictureRate * self->fadeTime);
    self->fade = fade;
    if (1.0f < fade) {
        self->fade = 1.0f;
        self->fading = false;
    } else if (fade < 0.0f) {
        self->fading = false;
        self->fade = 0.0f;
    }
    return self->fade;
}

}

/* matching device: written as numbers of their own, so that x and z are read from their registers. */
static inline Vec direction(f32 x, f32 z)
{
    Words xy, zw;
    f32 zero = 0.0f;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(zero), "r"(x));
    asm("ppacw %0,%1,%2" : "=&r"(zw) : "r"(zero), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

extern "C" {

/* For each monkey a point goes round a flat circle in four seconds, 18 units wide and 9 deep. The monkey runs behind it: it turns
 * towards the point, one full turn in half a second at most, and goes 0.35 units forward in each frame. */
void GameOverMenu_moveMonkeys(GameOverMenu *self)
{
    if (!self->running)
        return;
    for (s32 i = 0; i < GAME_OVER_MONKEYS; i++) {
        if (!monkeyAt(self, i))
            continue;
        f32 &angle = self->angles[i];
        angle -= 6.2831855f / (game_pictureRate * 4.0f);
        if (angle >= 3.1415927f)
            angle -= 6.2831855f;
        if (angle <= -3.1415927f)
            angle += 6.2831855f;
        f32 pointX = fastSin(angle);
        f32 pointZ = fastCos(angle) * 0.5f;
        Vec point = direction(pointX, pointZ);
        Actor *monkey = monkeyAt(self, i);
        self->points[i].floats = __builtin_mips5900_vmulf(15, point, 18.0f, point);
        f32 heading = Puppet_getAngle(monkey);
        heading = GameOverMenu_turnTowards(self, monkeyAt(self, i)->position, (s128)self->points[i].floats, heading,
                                           6.2831855f / (game_pictureRate * 0.5f));
        Puppet_setAngle(monkeyAt(self, i), heading);
        s128 start = monkeyAt(self, i)->position;
        /* matching device: the place is written to the stack before the two calls. */
        s128 place = start;
        f32 forwardX = fastSin(heading);
        f32 forwardZ = fastCos(heading);
        Vec step = direction(forwardX, forwardZ);
        step = __builtin_mips5900_vmulf(15, step, 0.35f, step);
        place = (s128)__builtin_mips5900_vadd(15, (Vec)start, step, step);
        Puppet_setPosition(monkeyAt(self, i), &place);
    }
}

}
