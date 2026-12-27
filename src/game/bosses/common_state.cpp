/*
 * What all bosses share, part 5: cut-ins, the energy of a boss, its reaction to hits, glowing textures, the lamp on the
 * helmet, dizzy stars, sound streams and enemies that are thrown into the fight.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/boss_common.h"
#include "game/bosses/boss_vu.h"
#include "m2c_ee_packed.h"

/* The part "player" of the player. */
struct PlayerControl {
    virtual s32 getState();                             /* 0x00 */
    virtual void unknown_04();
    virtual void place(s32 hold, const WorldMatrix *place); /* 0x08: hold 1 stops the player, 0 lets it go */
};

struct Player {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual PlayerControl *query(u128 part);            /* 0x08 */
};

/* What is known about an animation on the screen. */
struct SpriteAnimation {
    void *layer;
    u8 pad04[8];
    f32 length;                             /* 0x0C: in frames */
    u8 pad10[4];
};

struct ClutBlender {
    s32 unknown_00;
    struct { s32 id; void *data; } palette[2];
    s32 current;
    s32 texture;

    void initialize(const char *texture, bool other);
};

/* The part "enemy" of an enemy. */
struct EnemyControl {
    virtual void unknown_00() throw();
    virtual void unknown_04() throw();
    virtual void unknown_08() throw();
    virtual void unknown_0C() throw();
    virtual void unknown_10() throw();
    virtual void unknown_14() throw();
    virtual void unknown_18() throw();
    virtual void start() throw();                       /* 0x1C */
    virtual void unknown_20() throw();
    virtual void setMovedByOthers(s32 moved) throw();   /* 0x24 (probably) */
    virtual void unknown_28() throw();
    virtual PuppetModel *getModel() throw();            /* 0x2C */
    virtual void unknown_30() throw();
    virtual void unknown_34() throw();
    virtual void unknown_38() throw();
    virtual void unknown_3C() throw();
    virtual s32 land() throw();                         /* 0x40 (probably) */
};

struct Enemy {
    virtual void unknown_00() throw();
    virtual void unknown_04() throw();
    virtual EnemyControl *query(u128 part) throw();     /* 0x08 */
};

/* A named point of the stage. */
struct StagePoint {
    u8 pad00[0x20];
    u128 position;                          /* 0x20 */
};

extern "C" {
extern f32 game_pictureTime;                      /* seconds per frame */
extern f32 D_00649918;                      /* the energy of the player */
extern s32 D_006496FC;                      /* the buttons pressed in this frame */
extern void *stagePlaceholders;                    /* the points of the stage */
extern void *D_006A3318;                    /* the display of the energy */
extern void *gadgetButtons_instance;                    /* the display of the gadget buttons */
extern void *D_006981A8;                    /* the volumes */
extern void *boss_cutinLoader;
extern u8 boss_cutinShown;
extern u8 boss_enemiesAllowed;
extern f32 boss_flinchTime, boss_addUpTime, boss_addUpLimit; /* 0.5 s, 0.5 s, 10 */
extern const void *Entity_vtable[], *ModelEvent_vtable[], *boss_Part_vtable[], *boss_Cutin_vtable[], *boss_Energy_vtable[];
extern const void *boss_HitReaction_vtable[], *EnemyJumpMoveEntity_vtable[];
extern const u128 D_006B9850;               /* "player" */
extern const u128 D_006B9BF0;               /* "enemy" */
extern const simd::Octaword D_006B9AE0, D_006B9B00; /* "pipo_blue", "pipo" */
extern const simd::Octaword D_006B9B20, D_006B9B40; /* "pipo_yellow", "pipo" */
extern const simd::Octaword D_006B9B60, D_006B9B80; /* "pipo_red", "pipo" */

simd::Octaword Octaword_fromText(const char *text) throw();
/* matching device: the same function with the place of its result spelled out. */
void Octaword_fromText__into(simd::Octaword *out, const char *text) asm("Octaword_fromText");
void *memset(void *, int, u32);
s32 sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
f64 sin(f64);
void _ZdlPv(void *);
void *_Znwj(u32);

Player *getPlayer(void);
void Entity_construct_base(void *self, const char *className, s32 size, const simd::Octaword *name, s32 kind) throw();
void Entity_kill(void *entity);
void *entities_find(const simd::Octaword *name); /* any entity by its name, or 0 */
void entities_setRunningKinds(s32 mask);
void entities_clearRunsAlways(void);
void EntityKinds_constructFromFour(s32 *mask, s32 a, s32 b, s32 c, s32 d); /* a mask of kinds of objects */
void stageCommand_beginModelEvent(void *event);            /* the request beginModelEvent */
const char *stage_getAreaName(void);            /* the name of the stage */
void StatusEnergy_fadeTo(void *display, f32 value, f32 rate); /* shows (1) or hides (0) the energy display */
void GadgetButtons_fadeTo(void *display, f32 value, f32 rate); /* the same for the gadget buttons, at most 0.4 with a costume */
void screenDarkness_start(f32 seconds, f32 strength); /* two effects of the picture behind a cut-in */
void screenGhost_start(f32 seconds, f32 strength); /* a second effect */

/* layers of sprites, and an animation in one */
u8 spriteLayers_create(s32 layer, s32 textures, s32 sprites); /* false if there is one already */
void spriteLayers_delete(s32 layer); /* removes the layer */
void LayoutPlayer_construct(SpriteAnimation *self);  /* the constructor */
void LayoutPlayer_destruct(SpriteAnimation *self);  /* the destructor */
void LayoutPlayer_load(SpriteAnimation *self, void *file, s32 layer); /* the picture and the layer */
void LayoutPlayer_unload(SpriteAnimation *self);  /* gives the file free */
void LayoutPlayer_play(SpriteAnimation *self, s32 mode, f32 frame); /* begins; mode 0 plays once */
void LayoutPlayer_draw(SpriteAnimation *self);  /* draws */
f32 LayoutPlayer_advance(SpriteAnimation *self);   /* moves on by one frame */
u8 LayoutPlayer_hasEnded(SpriteAnimation *self);    /* whether it is over */
void *LayoutFinder_find(void *loader, const char *name, const char *folder, const char *type); /* finds the file of a picture */

/* values that the game keeps by name while a stage runs */
void *getAreaValues(void); /* the store of these values */
s32 Variables_getNumber(void *values, const simd::Octaword *name); /* or 0 */
void Variables_setNumber(void *values, const simd::Octaword *name, s32 value); /* writes one */

void ClutBlender_construct(void *blender);          /* the constructor of ClutBlender */
/* matching device: the names of the palettes are passed as plain addresses. */
void ClutBlender_blendNames(ClutBlender *blender, const char *from, const char *to, f32 share); /* mixes two palettes */
void ClutBlender_flip(ClutBlender *blender);   /* makes the result the current palette */
s32 Model_replaceTextureNumber(void *model, s32 texture, void *palette); /* gives a texture a palette */
s32 Puppet_replaceTexture(PuppetModel *model, const simd::Octaword *from, const simd::Octaword *to); /* shows another texture */

/* effects (file "lists") */
void boss_Effect_construct(boss_Effect *self);      /* the constructor */
void boss_Effect_init(boss_Effect *self, void *owner, const char *effect, s32 unknown, s32 count); /* names the effect and its owner */
void boss_Attachment_setNode(boss_Effect *self, const char *point); /* the point of the model at which it is */
void boss_Attachment_setStopsWithIt(boss_Effect *self, s32 value); /* endsWithObject */
void boss_Attachment_start(boss_Effect *self);      /* starts it now */
void boss_Attachment_stop(boss_Effect *self);      /* stops it */
void boss_Effect_kill(boss_Effect *self);      /* removes what it shows */

/* tables */
void *configPool_findTable(const char *file, void *type); /* opens a file; type makes the table */
void *Exdbboss_float_tbl_getTypeName(void); /* the type of tables of numbers */
boss_FloatRow *Exdbboss_float_tbl_getRow(void *table, s32 row);
boss_FloatRow *Exdbboss_float_tbl_findRow(void *table, const simd::Octaword *name);

s32 gameProgress_isSurvival(void);                    /* flags and modes of the game: survival */
s32 gameProgress_isSecondRound(void);                    /* round2 */
s32 gameMode_isTimeAttack(void);                    /* game_mode is 3 */
void chipItems_placeGenerated(void *points);           /* creates the items at all points with the key "after_generate" */

/* sound streams, two at a time */
s32 SoundStream_open(const char *file);        /* opens one; -1 if both are used */
s32 SoundStream_close(s32 stream);              /* closes it */
s32 SoundStream_play(s32 stream);              /* plays */
s32 SoundStream_isPlaying(s32 stream, s32 strict);  /* whether it plays now */
s32 SoundStream_pause(s32 stream);              /* pauses */
s32 SoundStream_stop(s32 stream, s32 now);     /* stops */
s32 SoundStream_setVolume(s32 stream, s32 volume);  /* percent */
f32 SoundConfig_scaleDemoStreamD(void *volumes, f32 volume); /* times one of the volumes of the options */

void EntityHandle_constructOrEmpty(void *self, void *entity) throw();
s32 EntityHandle_isValid(const void *self) throw();
Enemy *EntityHandle_get(const void *self);     /* the entity of a handle */
u128 simd_Vector_with(u128 v, s32 lane, f32 value) throw(); /* the vector with another x, y, z or w */
s32 Puppet_setMotion(PuppetModel *model, const simd::Octaword &motion, s32 a, s32 b, f32 c) throw(); /* sets a motion */
void Puppet_applyMotions(PuppetModel *model) throw(); /* applies it */
f32 Puppet_getMotionLength(PuppetModel *model, s32 a, s32 b) throw(); /* begins the motion at once (probably) */
void Puppet_setPosition(PuppetModel *model, const simd::Vector *position); /* puts the model somewhere */
StagePoint *PlaceholderTable_find(void *points, const simd::Octaword *name); /* a point by its name */
/* matching device: the third argument is an address and the vectors are quadwords. */
Enemy *EnemyEntity_create(const simd::Octaword *name, const char *kind, const char *, u128 position, u128 direction, u128 scale);
void EnemyJumpMoveEntity_construct(EnemyJumpMoveEntity *self, Enemy *enemy, u128 position, u128 velocity, boss_Throw curve);
s32 isPlayer(void *entity);
f32 fastAtan(f32 x);                   /* arc tangent */
}

/* matching device: maximum and minimum as single instructions. */
static inline f32 larger(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 smaller(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

extern "C" {

/* The picture and the stage's own version of it are looked up by name; it stays invisible until the delay is over. If the
 * layer of the last cut-in is still in use the new one removes itself. */
static inline __attribute__((always_inline)) void constructCutin(boss_Cutin *self, const char *picture, u8 releasesPlayer, f32 delay)
{
    /* The name and later the path use the same place. */
    union { simd::Octaword name; char path[32]; } text;

    Octaword_fromText__into(&text.name, "Cutin");
    Entity_construct_base(self, "boss::Cutin", 0x70, &text.name, ENTITY_SYSTEM);
    self->delay = delay;
    (u8 &)self->releasesPlayer = releasesPlayer;
    *(const void ***)self = boss_Cutin_vtable;
    self->eventVtable = boss_Cutin_vtable + 15;
    self->runs = false;
    self->started = false;
    if (!spriteLayers_create(19, 24, 24)) {
        self->delay = 2000.0f;
        Entity_kill(self);
        self->animation = 0;
    } else {
        __builtin_memcpy(text.path, "stage/", 7);
        memset(text.path + 7, 0, 25);
        strcat(text.path, stage_getAreaName());
        SpriteAnimation *animation = (SpriteAnimation *)_Znwj(20);
        LayoutPlayer_construct(animation);
        self->animation = animation;
        if (!boss_cutinLoader)
            boss_cutinLoader = _Znwj(1);
        LayoutPlayer_load(self->animation, LayoutFinder_find(boss_cutinLoader, picture, text.path, "character"), 19);
    }
}

void boss_Cutin_construct_base(boss_Cutin *self, const char *picture, u8 releasesPlayer, f32 delay)
{
    constructCutin(self, picture, releasesPlayer, delay);
}

void boss_Cutin_construct(boss_Cutin *self, const char *picture, u8 releasesPlayer, f32 delay)
{
    constructCutin(self, picture, releasesPlayer, delay);
}

/* matching device: the result stays in f1 for the store. */
static inline f32 largerInF1(f32 a, f32 b)
{
    register f32 r asm("$f1");
    asm("max.s %0,%1,%2" : "=&f"(r) : "f"(a), "f"(b));
    return r;
}

/* Waits, stops the game, plays the animation once and removes itself. */
void boss_Cutin_update(boss_Cutin *self)
{
    if (self->animation != 0) {
        f32 delay = self->delay;
        if (!(delay == 0.0f)) {
            self->delay = largerInF1(0.0f, delay - game_pictureTime);
        } else {
            if (!(u8 &)self->started) {
                if ((u8 &)self->releasesPlayer)
                    boss_releasePlayer();
                LayoutPlayer_play(self->animation, 0, 0.0f);
                stageCommand_beginModelEvent(&self->eventVtable);
                (u8 &)self->started = 1;
            }
            LayoutPlayer_advance(self->animation);
            if (LayoutPlayer_hasEnded(self->animation) != 0) {
                LayoutPlayer_unload(self->animation);
                SpriteAnimation *animation = self->animation;
                if (animation != 0) {
                    LayoutPlayer_destruct(animation);
                    _ZdlPv(animation);
                }
                self->animation = 0;
                (u8 &)self->runs = 0;
                Entity_kill(self);
            }
        }
    }
}

void boss_Cutin_draw(boss_Cutin *self)
{
    if (self->delay == 0.0f && (u8 &)self->started == 1)
        LayoutPlayer_draw(self->animation);
}

static inline void destroyCutin(boss_Cutin *self)
{
    *(const void ***)self = boss_Cutin_vtable;
    self->eventVtable = boss_Cutin_vtable + 15;
    if (self->animation) {
        LayoutPlayer_unload(self->animation);
        SpriteAnimation *animation = self->animation;
        if (animation) {
            LayoutPlayer_destruct(animation);
            _ZdlPv(animation);
        }
    }
    spriteLayers_delete(19);
    self->eventVtable = ModelEvent_vtable;
    *(const void ***)self = Entity_vtable;
}

void boss_Cutin_destruct_base(boss_Cutin *self)
{
    destroyCutin(self);
}

void boss_Cutin_destruct(boss_Cutin *self)
{
    destroyCutin(self);
}

void boss_Cutin_delete(boss_Cutin *self)
{
    destroyCutin(self);
    _ZdlPv(self);
}

/* The game is stopped now, except for cameras and the cut-in: hides the displays and blurs the picture as long as the
 * animation takes. */
void boss_Cutin_begin(boss_Cutin *self)
{
    s32 mask[4];
    f32 zero, rate, seconds;
    self->runs = true;
    EntityKinds_constructFromFour(mask, ENTITY_SYSTEM, 0, 0, 0);
    entities_setRunningKinds(mask[0]);
    rate = 0.08f;
    zero = 0.0f;
    StatusEnergy_fadeTo(D_006A3318, zero, rate);
    GadgetButtons_fadeTo(gadgetButtons_instance, zero, rate);
    seconds = self->animation->length * game_pictureTime + 0.2f;
    screenDarkness_start(seconds, 0.7f);
    screenGhost_start(seconds, 0.5f);
}

/* At the end everything runs again. While the player rides a vehicle the gadget buttons stay half visible. */
u8 boss_Cutin_isRunning(boss_Cutin *self)
{
    if (!(u8 &)self->runs) {
        entities_setRunningKinds(-1);
        entities_clearRunsAlways();
        if (getPlayer()->query(D_006B9850)->getState() != PLAYER_RIDING) {
            StatusEnergy_fadeTo(D_006A3318, 1.0f, 0.08f);
            GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, 0.08f);
        } else {
            StatusEnergy_fadeTo(D_006A3318, 1.0f, 0.08f);
            GadgetButtons_fadeTo(gadgetButtons_instance, 0.5f, 0.08f);
        }
    }
    return self->runs;
}

/* Shows a picture before a strong attack: once in a fight, and every time while the player has at most 20 energy. */
s32 boss_Cutin_create(const char *picture, u8 releasesPlayer, f32 delay)
{
    if (boss_cutinShown == 0 || D_00649918 <= 20.0f) {
        boss_Cutin_construct((boss_Cutin *)_Znwj(0x70), picture, releasesPlayer, delay);
        boss_cutinShown = 1;
        return 1;
    }
    return 0;
}

/* The boss was hit before its attack began: the cut-in does not come, unless it is on the screen already. */
void boss_Cutin_cancel(void)
{
    simd::Octaword name = Octaword_fromText("Cutin");
    boss_Cutin *cutin = (boss_Cutin *)entities_find(&name);
    if (cutin) {
        if ((u8 &)cutin->started != 1)
            Entity_kill(cutin);
    }
}

/* Takes the energy that was kept under the name, or the full one. If less than 30 % are left it begins with 30 %, unless
 * exact is set. */
void boss_Energy_init(boss_Energy *self, const char *name, u8 exact, f32 full)
{
    union { s32 word; f32 value; } kept;
    self->isKept = true;
    self->full = full;
    self->name = name;
    void *values = getAreaValues();
    simd::Octaword key = Octaword_fromText(name);
    kept.word = Variables_getNumber(values, &key);
    *(s32 *)&self->energy = kept.word;
    {
        f32 energy = kept.value;
        if (energy == 0.0f)
            self->energy = full;
    }
    if (self->energy / self->full < 0.3f && !exact)
        self->energy = full * 0.3f;
    self->before = self->energy;
}

static inline void destroyEnergy(boss_Energy *self)
{
    self->vtable = boss_Energy_vtable;
    boss_Energy_save(self);
    self->vtable = boss_Part_vtable;
}

void boss_Energy_destruct_base(boss_Energy *self)
{
    destroyEnergy(self);
}

void boss_Energy_destruct(boss_Energy *self)
{
    destroyEnergy(self);
}

void boss_Energy_delete(boss_Energy *self)
{
    destroyEnergy(self);
    _ZdlPv(self);
}

/* When the stage ends or begins again, so that the next boss object starts with this energy. */
void boss_Energy_save(boss_Energy *self)
{
    if ((u8 &)self->isKept == 1) {
        void *values = getAreaValues();
        simd::Octaword key = Octaword_fromText(self->name);
        Variables_setNumber(values, &key, *(s32 *)&self->energy);
    }
}

/* Ends the series of hits when no hit came for boss_addUpTime. */
void boss_HitReaction_update(boss_HitReaction *self)
{
    f32 left = self->seriesTime - game_pictureTime;
    self->seriesTime = left;
    if (left <= 0.0f) {
        self->seriesTime = 0.0f;
        self->sum = 0.0f;
    }
    boss_HitReaction_clearReports(self);
}

/* Called once in each frame by doUpdate: tells the boss what the hits of the frame did. */
void boss_HitReaction_report(boss_HitReaction *self, boss_HitListener *listener)
{
    f32 left = self->seriesTime - game_pictureTime;
    self->seriesTime = left;
    if (left <= 0.0f) {
        self->seriesTime = 0.0f;
        self->sum = 0.0f;
    }
    if ((u8 &)self->damage)
        listener->onDamage(self->power);
    if ((u8 &)self->hitEffect)
        listener->onHitEffect();
    if ((u8 &)self->smallFlinch)
        listener->onSmallFlinch();
    if ((u8 &)self->interrupt)
        listener->onInterrupt();
    if ((u8 &)self->strongHit)
        listener->onStrongHit();
    if ((u8 &)self->flinch)
        listener->onFlinch();
    if ((u8 &)self->knockDown)
        listener->onKnockDown();
    boss_HitReaction_clearReports(self);
}

/*
 * What a hit does, by its power:
 *   flinches off          only effect and damage
 *   below 5               also interrupts
 *   5 to 14               also a flinch
 *   14 and more           knocks down
 *   addsUp, in a series   effect and damage; when the sum of the series reaches boss_addUpLimit it knocks down
 */
void boss_HitReaction_hit(boss_HitReaction *self, f32 power)
{
    self->power = power;
    if (self->addsUp && self->seriesTime != 0.0f) {
        self->sum += power;
        self->seriesTime = boss_addUpTime;
        self->damage = true;
        self->hitEffect = true;
        if (self->sum >= boss_addUpLimit) {
            self->flinch = false;
            self->knockDown = true;
            self->interrupt = true;
            self->strongHit = true;
        }
    } else if (!self->flinches) {
        self->damage = true;
        self->hitEffect = true;
        self->unknown_18 = boss_flinchTime;
        self->seriesTime = boss_addUpTime;
        self->knockDown = false;
    noFlinch:
        self->flinch = false;
    } else {
        self->seriesTime = boss_addUpTime;
        self->damage = true;
        self->hitEffect = true;
        self->interrupt = true;
        if (power < 5.0f) {
            self->knockDown = false;
            self->smallFlinch = false;
            goto noFlinch;
        } else {
            self->strongHit = true;
            if (power < 14.0f) {
                self->flinch = true;
                self->knockDown = false;
                self->smallFlinch = true;
            } else {
                self->smallFlinch = false;
                self->flinch = false;
                /* matching device: finish clearing both flags before setting knockDown. */
                asm volatile("" : : : "memory");
                self->knockDown = true;
            }
        }
    }
}

void boss_HitReaction_construct_base(boss_HitReaction *self)
{
    self->vtable = boss_HitReaction_vtable;
    boss_HitReaction_reset(self);
}

void boss_HitReaction_construct(boss_HitReaction *self)
{
    self->vtable = boss_HitReaction_vtable;
    boss_HitReaction_reset(self);
}

void boss_HitReaction_reset(boss_HitReaction *self)
{
    self->flinches = false;
    self->seriesTime = 0.0f;
    self->sum = 0.0f;
    self->addsUp = false;
    self->unknown_18 = 1.0f;
    boss_HitReaction_clearReports(self);
}

void boss_HitReaction_clearReports(boss_HitReaction *self)
{
    self->damage = false;
    self->hitEffect = false;
    self->smallFlinch = false;
    self->interrupt = false;
    self->strongHit = false;
    self->flinch = false;
    self->knockDown = false;
}

/* The states of a boss switch it off while they cannot be interrupted. */
void boss_HitReaction_setFlinches(boss_HitReaction *self, s32 flinches)
{
    (u8 &)self->flinches = flinches;
}

void boss_HitReaction_setAddsUp(boss_HitReaction *self, s32 addsUp)
{
    (u8 &)self->addsUp = addsUp;
}

static inline void clearFade(boss_PaletteFade *self)
{
    ClutBlender_construct(&self->unknown_04);
    (u8 &)self->active = 0;
    self->mode = 1;
    self->model = 0;
    self->time = 0.0f;
    self->position = 0.0f;
    self->palettes = 0;
    self->count = 0;
    self->period = 1.0f;
}

void boss_PaletteFade_construct_base(boss_PaletteFade *self)
{
    clearFade(self);
}

void boss_PaletteFade_construct(boss_PaletteFade *self)
{
    clearFade(self);
}

/* The model, one of its textures and the names of the palettes. It begins as a wave that takes 2
 * seconds from one end of the list to the other. */
void boss_PaletteFade_init(boss_PaletteFade *self, void *model, const char *texture, const char **palettes, s32 count)
{
    self->model = model;
    ((ClutBlender *)&self->unknown_04)->initialize(texture, false);
    self->palettes = palettes;
    self->count = count;
    self->period = 2.0f;
    self->mode = 1;
    self->active = true;
}

/* Moves the position along a sine wave in mode 1, and mixes the two palettes next to it. */
void boss_PaletteFade_update(boss_PaletteFade *self)
{
    if (!self->active)
        return;
    switch (self->mode) {
    case 0:
        break;
    case 1:
        self->time += game_pictureTime;
        if (self->period == 0.0f)
            self->period = 1.0f;
        self->position = (sin(self->time * 3.1415927f / self->period) + 1.0) * 0.5;
        break;
    }
    f32 position = smaller(larger(self->position, 0.0f), 1.0f) * (self->count - 1);
    s32 index = (s32)position;
    if (index == self->count - 1)
        index = self->count - 2;
    ClutBlender *blender = (ClutBlender *)&self->unknown_04;
    ClutBlender_blendNames(blender, self->palettes[index], self->palettes[index + 1], position - index);
    ClutBlender_flip(blender);
    FadePalette *palette = self->palette;
    palette += blender->current;
    Model_replaceTextureNumber(self->model, self->texture, palette->data);
}

void boss_PaletteFade_setPosition(boss_PaletteFade *self, f32 position)
{
    self->position = position;
}

/* Nobody calls it. */
void boss_PaletteFade_setPeriod(boss_PaletteFade *self, f32 seconds)
{
    self->period = seconds;
}

void boss_PaletteFade_setMode(boss_PaletteFade *self, s32 mode)
{
    self->mode = mode;
}

static inline void clearLamp(boss_Lamp *self)
{
    boss_Effect_construct(&self->red);
    boss_Effect_construct(&self->yellow);
    boss_Effect_construct(&self->blue);
    self->color = LAMP_BLUE;
    (u8 &)self->removed = 0;
    self->unknown_04 = 0;
    self->model = 0;
}

void boss_Lamp_construct_base(boss_Lamp *self)
{
    clearLamp(self);
}

void boss_Lamp_construct(boss_Lamp *self)
{
    clearLamp(self);
}

static inline void finishLamp(boss_Lamp *self, PuppetModel *model)
{
    boss_Attachment_setNode(&self->red, "mark_lamp");
    boss_Attachment_setNode(&self->yellow, "mark_lamp");
    boss_Attachment_setNode(&self->blue, "mark_lamp");
    boss_Attachment_setStopsWithIt(&self->blue, 1);
    boss_Attachment_setStopsWithIt(&self->yellow, 1);
    boss_Attachment_setStopsWithIt(&self->red, 1);
    self->model = model;
    self->color = LAMP_BLUE;
    boss_Lamp_show(self, 1);
}

/* Three effects at the point mark_lamp of the model. The lamp begins blue. */
void boss_Lamp_init(boss_Lamp *self, Entity *owner, PuppetModel *model)
{
    boss_Effect_init(&self->red, owner, "fx_ape_LampRed", 8, 8);
    boss_Effect_init(&self->yellow, owner, "fx_ape_LampYellow", 8, 8);
    boss_Effect_init(&self->blue, owner, "fx_ape_LampBlue", 8, 8);
    finishLamp(self, model);
}

/* With effects of its own: red, yellow, blue. The red boss has them in one of its fights. */
void boss_Lamp_initWithEffects(boss_Lamp *self, Entity *owner, PuppetModel *model, const char **effects)
{
    boss_Effect_init(&self->red, owner, effects[0], 8, 8);
    boss_Effect_init(&self->yellow, owner, effects[1], 8, 8);
    boss_Effect_init(&self->blue, owner, effects[2], 8, 8);
    finishLamp(self, model);
}

/* When the boss is gone. */
void boss_Lamp_remove(boss_Lamp *self)
{
    (u8 &)self->removed = 1;
    boss_Effect_kill(&self->red);
    boss_Effect_kill(&self->yellow);
    boss_Effect_kill(&self->blue);
    self->color = LAMP_RED;
}

/* Called in each frame with the share of energy that is left. The lamp never goes back to an earlier color. */
void boss_Lamp_setEnergy(boss_Lamp *self, f32 share)
{
    s32 color = self->color;
    if (color != LAMP_YELLOW) {
        if (color < LAMP_RED) {
            if (color == LAMP_BLUE && share < 0.66f) {
                self->color = LAMP_YELLOW;
                boss_Lamp_show(self, 1);
            }
        }
    } else if (share < 0.33f) {
        self->color = LAMP_RED;
        boss_Lamp_show(self, 1);
    }
}

/* A name as two vectors of words. */
struct NameWords {
    VuWords lo, hi;
};

/* Stops the three effects. With on it starts the one of the present color and gives the helmet its texture. */
void boss_Lamp_show(boss_Lamp *self, u8 on)
{
    boss_Attachment_stop(&self->blue);
    boss_Attachment_stop(&self->yellow);
    boss_Attachment_stop(&self->red);
    NameWords a, b;
    if (on) {
        switch (self->color) {
        case LAMP_BLUE: {
            boss_Attachment_start(&self->blue);
            NameWords *pa = &a, *pb = &b;
            *pa = (NameWords &)D_006B9AE0;
            *pb = (NameWords &)D_006B9B00;
            Puppet_replaceTexture(self->model, (simd::Octaword *)&b, (simd::Octaword *)&a);
            break;
        }
        case LAMP_YELLOW: {
            boss_Attachment_start(&self->yellow);
            NameWords *pa = &a, *pb = &b;
            *pb = (NameWords &)D_006B9B20;
            *pa = (NameWords &)D_006B9B40;
            Puppet_replaceTexture(self->model, (simd::Octaword *)&a, (simd::Octaword *)&b);
            break;
        }
        case LAMP_RED: {
            boss_Attachment_start(&self->red);
            NameWords *pa = &a, *pb = &b;
            *pb = (NameWords &)D_006B9B60;
            *pa = (NameWords &)D_006B9B80;
            Puppet_replaceTexture(self->model, (simd::Octaword *)&a, (simd::Octaword *)&b);
            break;
        }
        }
    }
}

static inline void clearStars(boss_DizzyStars *self)
{
    boss_Effect_construct(&self->effect);
    self->unknown_00 = 0;
    (u8 &)self->shows = 0;
    self->time = 0.0f;
}

void boss_DizzyStars_construct_base(boss_DizzyStars *self)
{
    clearStars(self);
}

void boss_DizzyStars_construct(boss_DizzyStars *self)
{
    clearStars(self);
}

}

/* The matrix class of the game. */
struct Matrix {
    VuWords row[4];
    Matrix() throw();
};

extern "C" {

/* The point of the head and where the stars are relative to it. */
void boss_DizzyStars_init(boss_DizzyStars *self, Entity *owner, const char *point, Matrix place)
{
    boss_Effect *effect = &self->effect;
    boss_Effect_init(effect, owner, "fx_ape_emotion_piyo", 8, 1);
    boss_Attachment_setNode(effect, point);
    boss_Attachment_setStopsWithIt(effect, 1);
    Matrix copy = place;
    self->effect.usesMatrix = true;
    if (!self->effect.matrix)
        self->effect.matrix = (WorldMatrix *)new Matrix;
    *(Matrix *)effect->matrix = copy;
}

/* The effect ends by itself, so that it is started again every 2.5 seconds. */
void boss_DizzyStars_update(boss_DizzyStars *self)
{
    if ((u8 &)self->shows == 1) {
        self->time += game_pictureTime;
        if (2.5f <= self->time) {
            boss_Attachment_start(&self->effect);
            self->time = 0.0f;
        }
    } else {
        boss_Attachment_stop(&self->effect);
    }
}

void boss_DizzyStars_show(boss_DizzyStars *self, u8 on)
{
    (u8 &)self->shows = on;
    if (on == 1) {
        boss_Attachment_start(&self->effect);
        self->time = 0.0f;
    }
}

/* A number of the table b_GenelalFloatTbl; 0 if there is no such row. */
f32 boss_getGeneralFloat(s32 row, s32 column)
{
    boss_FloatRow *found = Exdbboss_float_tbl_getRow(configPool_findTable("b_GenelalFloatTbl.exdb", Exdbboss_float_tbl_getTypeName()), row);
    f32 value = 0.0f;
    if (found)
        value = boss_readFloat(found->value, column);
    return value;
}

/* Looks for the row that is called "name" instead of the one with the given name: most likely a mistake of the game. */
f32 boss_getGeneralFloatByName(const char *row, s32 column)
{
    void *table = configPool_findTable("b_GenelalFloatTbl.exdb", Exdbboss_float_tbl_getTypeName());
    simd::Octaword name = Octaword_fromText("name");
    boss_FloatRow *found = Exdbboss_float_tbl_findRow(table, &name);
    f32 value = 0.0f;
    if (found)
        value = boss_readFloat(found->value, column);
    return value;
}

/* 1 if the fight is not the first one: in the second round of the story, in survival, or in game mode 3. The bosses take
 * another row of their tables then. */
s32 boss_isRematch(void)
{
    s32 result;
    if (gameProgress_isSurvival() != 0)
        result = 1;
    else if (gameMode_isTimeAttack() != 0)
        result = 1;
    else
        result = gameProgress_isSecondRound() != 0;
    return result;
}

/* Whether small enemies may come into the fight. Demos and some states switch it off. */
void boss_setEnemiesAllowed(s32 allowed)
{
    boss_enemiesAllowed = allowed;
}

u8 boss_areEnemiesAllowed(void)
{
    return boss_enemiesAllowed;
}

/* After a demo: creates the items of the stage that wait for it (key "after_generate"). */
void boss_createItems(void)
{
    chipItems_placeGenerated(stagePlaceholders);
}

void boss_PlayerEnergy_construct_base(boss_PlayerEnergy *self)
{
    self->energy = D_00649918;
}

void boss_PlayerEnergy_construct(boss_PlayerEnergy *self)
{
    self->energy = D_00649918;
}

/* Called in each frame. */
void boss_PlayerEnergy_watch(boss_PlayerEnergy *self, boss_PlayerListener *listener)
{
    f32 energy = D_00649918;
    if (energy < self->energy) {
        if (energy <= 0.0f)
            listener->onPlayerBeaten();
        else
            listener->onPlayerHurt();
    }
    self->energy = energy;
}

/* Begins to read a file from the disc and plays it at the volume of the options. */
void boss_Stream_play(boss_Stream *self, const char *file)
{
    self->time = 0.0f;
    if (self->number >= 0)
        boss_Stream_stop(self);
    s32 number = SoundStream_open(file);
    self->number = number;
    SoundStream_play(number);
    SoundStream_setVolume(self->number, (s32)(SoundConfig_scaleDemoStreamD(D_006981A8, 1.0f) * 100.0f));
}

void boss_Stream_stop(boss_Stream *self)
{
    self->time = 0.0f;
    s32 number = self->number;
    if (number >= 0) {
        SoundStream_stop(number, 1);
        SoundStream_close(self->number);
        self->number = -1;
    }
}

/* Called in each frame while a demo waits for its sound. After 10 seconds it says yes in any case. */
s32 boss_Stream_hasStarted(boss_Stream *self)
{
    s32 result = 1;
    f32 time = self->time + game_pictureTime;
    self->time = time;
    if (!(10.0f <= time)) {
        s32 number = self->number;
        if (number >= 0)
            result = SoundStream_isPlaying(number, 1);
        else
            result = 0;
    }
    return result;
}

void boss_Stream_resume(boss_Stream *self)
{
    s32 number = self->number;
    if (number >= 0)
        SoundStream_play(number);
}

/* While the game is paused. */
void boss_Stream_pause(boss_Stream *self)
{
    s32 number = self->number;
    if (number >= 0)
        SoundStream_pause(number);
}

static inline void setLane(const LaneOf &out, f32 value)
{
    u128 &v = *out.vector;
    v = simd_Vector_with(v, out.lane, value);
}

/* The upward speed comes from the curve; the velocity gives the level part. The enemy shows its jump. */
static inline __attribute__((always_inline)) void constructJump(EnemyJumpMoveEntity *self, Enemy *enemy, u128 position, u128 velocity, const boss_Throw &curve)
{
    simd::Octaword name;        /* of the object, later of the motion */
    Octaword_fromText__into(&name, "EnemyJumpMove");
    Entity_construct_base(self, "EnemyJumpMove", 0xB0, &name, ENTITY_ENEMY);
    *(const void ***)self = EnemyJumpMoveEntity_vtable;
    EntityHandle_constructOrEmpty(self->owner, enemy);
    self->curve = curve;
    (u128 &)self->velocity = velocity;
    LaneOf up = { (u128 *)&self->velocity, 1 };
    setLane(up, curve.speed);
    (u128 &)self->place = position;
    self->time = curve.time;
    if (EntityHandle_isValid(self->owner)) {
        EnemyControl *control = enemy->query(D_006B9BF0);
        if (control) {
            control->setMovedByOthers(1);
            PuppetModel *model = control->getModel();
            Octaword_fromText__into(&name, "zak_gnd_nrm_jump1_o");
            if (Puppet_setMotion(model, name, 1, 0, 0.0f))
                Puppet_applyMotions(model);
            Puppet_getMotionLength(model, 0, 0);
        }
    }
}

void EnemyJumpMoveEntity_construct_base(EnemyJumpMoveEntity *self, Enemy *enemy, u128 position, u128 velocity, boss_Throw curve)
{
    constructJump(self, enemy, position, velocity, curve);
}

void EnemyJumpMoveEntity_construct(EnemyJumpMoveEntity *self, Enemy *enemy, u128 position, u128 velocity, boss_Throw curve)
{
    constructJump(self, enemy, position, velocity, curve);
}

/* One lane of a vector in memory. */
struct VectorLane {
    VuFloats *const vector;
    const s32 lane;
    VectorLane(VuFloats *v, s32 i) : vector(v), lane(i) {}
    operator f32() const
    {
        u128 word;
        /* matching device: shift the selected lane into the low word. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(word) : "r"(lane * 4), "r"(*vector));
        f32 f;
        asm("sll %0,%1,0" : "=r"(f) : "r"(word));
        return f;
    }
    void operator=(f32 f)
    {
        VuFloats &v = *vector;
        v = (VuFloats)simd_Vector_with((u128)v, lane, f);
    }
};

/* Moves the enemy along the curve. After the time the enemy goes on by itself and this object is removed. */
void EnemyJumpMoveEntity_update(EnemyJumpMoveEntity *self)
{
    s32 *owner = self->owner;
    f32 frame = game_pictureTime;
    VuFloats way = __builtin_mips5900_vmulf(15, self->velocity, frame, self->velocity);
    self->place = __builtin_mips5900_vadd(15, self->place, way, self->place);
    VectorLane(&self->velocity, 1) = VectorLane(&self->velocity, 1) + -self->curve.gravity * frame;
    self->time -= frame;
    if (self->time <= 0.0f) {
        if (EntityHandle_isValid(owner)) {
            EnemyControl *control = EntityHandle_get(owner)->query(D_006B9BF0);
            if (control) {
                control->land();
                control->setMovedByOthers(0);
            }
        }
        Entity_kill(self);
    }
    if (EntityHandle_isValid(owner)) {
        EnemyControl *control = EntityHandle_get(owner)->query(D_006B9BF0);
        if (control)
            Puppet_setPosition(control->getModel(), &self->place);
    }
}

struct Point;

struct PointLane {
    Point *const point;
    const s32 lane;
    PointLane(Point *p, s32 i) : point(p), lane(i) {}
    operator f32() const;
    s128 operator=(f32 f) const;
};

struct Point {
    s128 v;
    Point() {}
    Point(s128 a) : v(a) {}
    PointLane operator[](s32 i) { return PointLane(this, i); }
};

inline PointLane::operator f32() const
{
    s128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(lane * 4), "r"(point->v));
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline s128 PointLane::operator=(f32 f) const
{
    return point->v = simd_Vector_with(point->v, lane, f);
}

/* matching device: as m2c_ee_vec4_bits, with the low pair packed first. */
static inline s128 packLowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline StagePoint *findPoint(const char *text)
{
    void *points = stagePlaceholders;
    simd::Octaword name = Octaword_fromText(text);
    return PlaceholderTable_find(points, &name);
}

/* Throws an enemy into the fight if fewer than count of the group exist. The group zako0 has the enemies enemy_zako00,
 * enemy_zako01, ...; they start at the point zako0_point and land at zako0_target, height units above the start in between. */
void boss_throwEnemy(const char *group, s32 count, const char *kind, const char *, f32 height)
{
    char name[32], targetName[32], startName[32];

    s32 i;
    for (i = 0; i < count; i++) {
        sprintf(name, "enemy_%s%d", group, i);
        sprintf(targetName, "%s%s", group, "_target");
        sprintf(startName, "%s%s", group, "_point");
        simd::Octaword key = Octaword_fromText(name);
        if (!entities_find(&key))
            break;
    }
    if (i == count)
        return;
    StagePoint *targetPoint = findPoint(targetName);
    StagePoint *startPoint = findPoint(startName);
    Point target(targetPoint->position);
    Point start(startPoint->position);
    boss_Throw curve;
    curve.start = 0.0f;
    curve.end = 0.0f;
    curve.time = 0.0f;
    curve.peak = 0.0f;
    curve.gravity = 98.0f;
    curve.speed = 0.0f;
    curve.end = target[1];
    curve.start = start[1];
    curve.peak = start[1] + height;
    boss_Throw_solve(&curve, THROW_TIME_AND_SPEED);
    VuFloats way = __builtin_mips5900_vsub(15, (VuFloats)target.v, (VuFloats)start.v, (VuFloats)target.v);
    way = __builtin_mips5900_vmulf(15, way, 1.0f / curve.time, way);
    Point velocity((s128)way);
    s128 direction = packLowFirst(0.0f, 0.0f, 1.0f, 0.0f);
    s128 scale = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 0.0f);
    velocity[1] = 0.0f;
    simd::Octaword key = Octaword_fromText(name);
    Enemy *enemy = EnemyEntity_create(&key, kind, "", start.v, direction, scale);
    enemy->query(D_006B9BF0)->start();
    EnemyJumpMoveEntity_construct((EnemyJumpMoveEntity *)_Znwj(0xB0), enemy, start.v, velocity.v, curve);
}

/* The button that ends a demo. */
s32 boss_isSkipPressed(void)
{
    s32 none = 0;
    /* matching device: a name that nobody uses keeps the frame of the function. */
    u8 name[0x20];
    return (D_006496FC & 2) != none;
}

/* Ends what the player does and lets it move again. */
void boss_releasePlayer(void)
{
    PlayerControl *control = getPlayer()->query(D_006B9850);
    if (control) {
        control->place(1, 0);
        control->place(0, 0);
    }
}

/* Stops the player until boss_releasePlayer. */
void boss_holdPlayer(void)
{
    PlayerControl *control = getPlayer()->query(D_006B9850);
    if (control)
        control->place(1, 0);
}

}
