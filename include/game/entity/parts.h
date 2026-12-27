#ifndef GAME_ENTITY_PARTS_H
#define GAME_ENTITY_PARTS_H

/*
 * What Entity::query(name) returns: the parts of an object that other objects may use. The name is a 16-byte text, in quotes
 * below and with its original spelling. docs/game/parts.md has a table of them.
 *
 *   PlayerPart *part = (PlayerPart *)getPlayer()->query(name);
 *   if (part)
 *       part->hold(true, 0);                     C++
 *       part->vtable->hold(part, 1, 0);          C
 *
 * A part with functions begins with a pointer to their table. The names of the types and functions are ours, from what the
 * functions do. A function whose purpose is not known is called by its place in the table (virtual_04), as in entity.h.
 */

#include "game/entity.h"

#ifdef __cplusplus
typedef bool PartBool;
typedef simd::Octaword PartName;
#else
typedef _Bool PartBool;
typedef Octaword PartName;
#endif
typedef s32 PartAnswer;     /* yes or no; only the low byte counts */

struct Matrix;

/* "Trigger": 30 classes, every switch of a stage and everything that one can switch. The object copies next to on once in
 * each frame (preDraw), so all others see the same state during a frame. CounterSwitchEntity keeps its counter in f08 and
 * f0C. */
typedef struct TriggerPart TriggerPart;
typedef struct TriggerPartMethods {
    void (*set)(TriggerPart *self, PartBool on);            /* 0x00: writes next; does nothing in EnemyEntity_zak_zou_nrm */
    void (*destruct)(TriggerPart *self);                    /* 0x04 */
    void (*destroy)(TriggerPart *self);                     /* 0x08: also frees it */
} TriggerPartMethods;
struct TriggerPart {
    const TriggerPartMethods *vtable;
    PartBool on;                /* the state of this frame */
    s32 f08, f0C;               /* both 9 at first */
    f32 value;                  /* 0 at first. How far it is: PlatformEntity, RollerHandleEntity and the fog go by it */
    PartBool next;              /* the state of the next frame */
    PartBool fixed;             /* used by two classes: RopeEntity ignores next then, RangeSwitchEntity is always on */
#ifdef __cplusplus
    void set(PartBool on) { vtable->set(this, on); }
#endif
};

/* "MessagePipe": 27 classes; genieEntity gives one out as "MajinPipe". A list of named messages ("on", "off", "kick"); a
 * message stays until the object takes it. MessagePipe_send, _has, _take, _takeName and _takeText work on it,
 * MessagePipe_sendText sends one by its text, MessagePipe_sendName one with another name as its value. */
typedef struct MessagePipePart MessagePipePart;
struct MessagePipePart {
    void *unknown_00;
    void *messages;             /* the number of messages, then the messages */
};

/* "player": PlayerEntity, MGSPlayerEntity. */
typedef struct PlayerPart PlayerPart;
typedef struct PlayerPartMethods {
    /* 0x00: what it does, as a number: 3 and 4 frighten monkeys, 14 is standing still, 39 presses a HeroSwitchEntity
       (other numbers: see the callers) */
    s32 (*action)(PlayerPart *self);
    s32 (*actionGroup)(PlayerPart *self);                   /* 0x04: 0 to 9: the range that action lies in (D_007110E8) */
    /* 0x08: true: it stands still and cannot be played, as in a demo; false: it goes on. place is where to put it, or 0 */
    void (*hold)(PlayerPart *self, PartBool held, const struct Matrix *place);
    /* 0x0C: sets the byte 0x477 of the player; nothing in MGSPlayerEntity */
    void (*virtual_0C)(PlayerPart *self, PartBool on);
    PartAnswer (*stun)(PlayerPart *self, PartBool on, s32 kind, s32 time); /* 0x10: false if it has no effect now */
} PlayerPartMethods;
struct PlayerPart {
    const PlayerPartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    s32 action() { return vtable->action(this); }
    s32 actionGroup() { return vtable->actionGroup(this); }
    void hold(PartBool held, const struct Matrix *place) { vtable->hold(this, held, place); }
    void virtual_0C(PartBool on) { vtable->virtual_0C(this, on); }
    PartAnswer stun(PartBool on, s32 kind, s32 time) { return vtable->stun(this, on, kind, time); }
#endif
};

/* "main_player": PlayerEntity: what only the real player can do, not the one of the game "MGS". */
typedef struct MainPlayerPart MainPlayerPart;
typedef struct MainPlayerPartMethods {
    PartAnswer (*isHeld)(MainPlayerPart *self);             /* 0x00: hold of PlayerPart was called with true */
    s32 (*virtual_04)(MainPlayerPart *self);                /* 0x04: 0, 1 or 2 by the action */
    /* 0x08: moves it by a matrix; the same as in ForcePart */
    void (*push)(MainPlayerPart *self, const struct Matrix *change, s32 mode);
    /* 0x0C: gets into a vehicle or out of it; seat is a part of the vehicle. False if it cannot now */
    PartAnswer (*ride)(MainPlayerPart *self, PartBool on, void *seat);
    void (*touchAround)(MainPlayerPart *self);              /* 0x10: calls onTouch of all objects near it */
    /* 0x14: starts another state if source is the player than if it is not */
    void (*virtual_14)(MainPlayerPart *self, Entity *source, const void *arg2);
    void (*virtual_18)(MainPlayerPart *self, u128 point);   /* 0x18: keeps a point for this frame (0x900 of the player) */
    void (*takeGadget)(MainPlayerPart *self);               /* 0x1C: takes the gadget into the hand that is selected now */
    /* 0x20: a hit knocks the gadget 1 or 2 out of its hand; false if it holds neither */
    PartAnswer (*dropGadget)(MainPlayerPart *self);
    PartAnswer (*removeDropped)(MainPlayerPart *self, s32 gadget); /* 0x24: removes the dropped one from the stage; 1 or 2 */
    /* 0x28: lets one lie on the ground */
    PartAnswer (*placeDropped)(MainPlayerPart *self, s32 gadget, u128 from, u128 to, PartBool atOnce);
    /* 0x2C: where it lies; false if it was not dropped */
    PartAnswer (*getDropped)(MainPlayerPart *self, s32 gadget, u128 *start, u128 *place);
    s32 (*virtual_30)(MainPlayerPart *self);                /* 0x30: asks the gadget in the hand */
    /* 0x34: shakes for about two seconds (starts cameraPunch_start with random values) */
    void (*virtual_34)(MainPlayerPart *self, PartBool on);
    void (*virtual_38)(MainPlayerPart *self, f32 arg1);     /* 0x38: starts the state of PlayerWarpin_construct */
    void (*virtual_3C)(MainPlayerPart *self);               /* 0x3C: holds the player and starts the state of PlayerClear_construct */
    /* 0x40: how many of the two objects in its list exist; 0 unless player_getCostume gives 3 */
    s32 (*countTargets)(MainPlayerPart *self);
    u128 (*getTarget)(MainPlayerPart *self, s32 index);     /* 0x44: the place of one of them, 10 above it */
    /* 0x48: the one nearest to a point; false if there is none */
    PartAnswer (*nearestTarget)(MainPlayerPart *self, u128 from, u128 *place);
} MainPlayerPartMethods;
struct MainPlayerPart {
    const MainPlayerPartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    PartAnswer isHeld() { return vtable->isHeld(this); }
    s32 virtual_04() { return vtable->virtual_04(this); }
    void push(const struct Matrix *change, s32 mode) { vtable->push(this, change, mode); }
    PartAnswer ride(PartBool on, void *seat) { return vtable->ride(this, on, seat); }
    void touchAround() { vtable->touchAround(this); }
    void virtual_14(Entity *source, const void *arg2) { vtable->virtual_14(this, source, arg2); }
    void virtual_18(u128 point) { vtable->virtual_18(this, point); }
    void takeGadget() { vtable->takeGadget(this); }
    PartAnswer dropGadget() { return vtable->dropGadget(this); }
    PartAnswer removeDropped(s32 gadget) { return vtable->removeDropped(this, gadget); }
    PartAnswer placeDropped(s32 gadget, u128 from, u128 to, PartBool atOnce) { return vtable->placeDropped(this, gadget, from, to, atOnce); }
    PartAnswer getDropped(s32 gadget, u128 *start, u128 *place) { return vtable->getDropped(this, gadget, start, place); }
    s32 virtual_30() { return vtable->virtual_30(this); }
    void virtual_34(PartBool on) { vtable->virtual_34(this, on); }
    void virtual_38(f32 arg1) { vtable->virtual_38(this, arg1); }
    void virtual_3C() { vtable->virtual_3C(this); }
    s32 countTargets() { return vtable->countTargets(this); }
    u128 getTarget(s32 index) { return vtable->getTarget(this, index); }
    PartAnswer nearestTarget(u128 from, u128 *place) { return vtable->nearestTarget(this, from, place); }
    void push(const struct Matrix &change, s32 mode) { vtable->push(this, &change, mode); }
#endif
};

/* "force": PlayerEntity, MGSPlayerEntity, RCCarEntity: what platforms, belts and wind move. */
typedef struct ForcePart ForcePart;
typedef struct ForcePartMethods {
    void (*push)(ForcePart *self, const struct Matrix *change, s32 mode); /* 0x00: moves it by a matrix */
} ForcePartMethods;
struct ForcePart {
    const ForcePartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    void push(const struct Matrix *change, s32 mode) { vtable->push(this, change, mode); }
    void push(const struct Matrix &change, s32 mode) { vtable->push(this, &change, mode); }
#endif
};

/* "monkey": MonkeyEntity, DummyMonkeyEntity and the bosses that are monkeys (Blue2, Pink, Red, Specter, White, Yellow)
 * once they can be caught. */
typedef struct MonkeyPart MonkeyPart;
typedef struct MonkeyPartMethods {
    void *(*record)(MonkeyPart *self);                      /* 0x00: what is known about this monkey, or 0 */
    s32 (*alert)(MonkeyPart *self);                         /* 0x04: 2: it has seen the player; the radar then draws its view in red */
    f32 (*sightRange)(MonkeyPart *self);                    /* 0x08: how far it sees; -1 for a boss */
    f32 (*sightAngle)(MonkeyPart *self);                    /* 0x0C: in radians; -1 for a boss */
    /* 0x10: the net has it: the name of what happens ("getyou") and where */
    void (*setCaught)(MonkeyPart *self, u128 name, const struct Matrix *place);
    void (*virtual_14)(MonkeyPart *self, void *player);     /* 0x14: sets a flag */
    s32 (*virtual_18)(MonkeyPart *self, void *player);      /* 0x18: 0: the net cannot catch it */
    void (*virtual_1C)(MonkeyPart *self);                   /* 0x1C: starts the motion of the monkey in the net */
    void (*virtual_20)(MonkeyPart *self, s32 motion, const struct Matrix *place); /* 0x20: starts another of its motions */
} MonkeyPartMethods;
struct MonkeyPart {
    const MonkeyPartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    void *record() { return vtable->record(this); }
    s32 alert() { return vtable->alert(this); }
    f32 sightRange() { return vtable->sightRange(this); }
    f32 sightAngle() { return vtable->sightAngle(this); }
    void setCaught(u128 name, const struct Matrix *place) { vtable->setCaught(this, name, place); }
    void virtual_14(void *player) { vtable->virtual_14(this, player); }
    s32 virtual_18(void *player) { return vtable->virtual_18(this, player); }
    void virtual_1C() { vtable->virtual_1C(this); }
    void virtual_20(s32 motion, const struct Matrix *place) { vtable->virtual_20(this, motion, place); }
#endif
};

/* "enemy": twelve classes of enemies: how generators and stages make an enemy and watch it. In some classes most
 * functions are empty (EnemyEntity_zak_shi_nrm, _zak_gen_nrm, _zak_gen_sky). */
typedef struct EnemyPart EnemyPart;
typedef struct EnemyPartMethods {
    s32 (*virtual_00)(EnemyPart *self);                     /* 0x00: 0 in EnemyEntity_default and the generators */
    const PartName *(*type)(EnemyPart *self);               /* 0x04: the name of its type ("zak_zou_nrm") */
    /* 0x08: pairs of texts, name and value ("walk_velocity", ...) */
    void (*setOptions)(EnemyPart *self, s32 count, const void *options);
    /* 0x0C: the GeneratorPart that made it; it is told when the enemy is gone */
    void (*setGenerator)(EnemyPart *self, void *generator);
    void (*setListener)(EnemyPart *self, void *listener);   /* 0x10 */
    void *(*getListener)(EnemyPart *self);                  /* 0x14 */
    void (*virtual_18)(EnemyPart *self, s32 arg1);          /* 0x18 */
    /* 0x1C: called once after the options: makes the model and looks for its place in the stage */
    void (*start)(EnemyPart *self);
    void (*remove)(EnemyPart *self, PartBool kill);         /* 0x20: takes it out of the stage; true also ends the object */
    void (*hold)(EnemyPart *self, PartBool held);           /* 0x24: true: it stands still until the call with false */
    PartAnswer (*isHeld)(EnemyPart *self);                  /* 0x28 */
    void *(*model)(EnemyPart *self);                        /* 0x2C */
    const PartName *(*place)(EnemyPart *self);              /* 0x30: the name of the part of the stage where it is */
    void (*virtual_34)(EnemyPart *self);                    /* 0x34: starts its state 7 once */
    void *(*members)(EnemyPart *self, s32 *count);          /* 0x38: the enemies of its group */
    s32 (*virtual_3C)(EnemyPart *self);                     /* 0x3C */
    PartAnswer (*virtual_40)(EnemyPart *self);              /* 0x40: true if it did something */
} EnemyPartMethods;
struct EnemyPart {
    const EnemyPartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    s32 virtual_00() { return vtable->virtual_00(this); }
    const PartName *type() { return vtable->type(this); }
    void setOptions(s32 count, const void *options) { vtable->setOptions(this, count, options); }
    void setGenerator(void *generator) { vtable->setGenerator(this, generator); }
    void setListener(void *listener) { vtable->setListener(this, listener); }
    void *getListener() { return vtable->getListener(this); }
    void virtual_18(s32 arg1) { vtable->virtual_18(this, arg1); }
    void start() { vtable->start(this); }
    void remove(PartBool kill) { vtable->remove(this, kill); }
    void hold(PartBool held) { vtable->hold(this, held); }
    PartAnswer isHeld() { return vtable->isHeld(this); }
    void *model() { return vtable->model(this); }
    const PartName *place() { return vtable->place(this); }
    void virtual_34() { vtable->virtual_34(this); }
    void *members(s32 *count) { return vtable->members(this, count); }
    s32 virtual_3C() { return vtable->virtual_3C(this); }
    PartAnswer virtual_40() { return vtable->virtual_40(this); }
#endif
};

/* "enemy_manager": EnemyEntity_manager, EnemyEntity_zak_zou_nrm. */
typedef struct EnemyManagerPart EnemyManagerPart;
typedef struct EnemyManagerPartMethods {
    void (*setOptions)(EnemyManagerPart *self, s32 count, const void *options); /* 0x00: as in EnemyPart */
    void (*virtual_04)(EnemyManagerPart *self);             /* 0x04: called once after the options */
} EnemyManagerPartMethods;
struct EnemyManagerPart {
    const EnemyManagerPartMethods *vtable;
#ifdef __cplusplus
    void setOptions(s32 count, const void *options) { vtable->setOptions(this, count, options); }
    void virtual_04() { vtable->virtual_04(this); }
#endif
};

/* "generator": EnemyEntity_zak_gen_nrm, _zak_gen_sky, RangeSwitchEntity: what makes enemies. */
typedef struct GeneratorPart GeneratorPart;
typedef struct GeneratorPartMethods {
    void (*setOptions)(GeneratorPart *self, s32 count, const void *options); /* 0x00: as in EnemyPart */
    void (*removeOne)(GeneratorPart *self);                 /* 0x04: one of its enemies is gone */
    s32 (*count)(GeneratorPart *self);                      /* 0x08: how many of its enemies live */
    void (*make)(GeneratorPart *self, s32 arg1);            /* 0x0C: asks for the next enemy, unless one is under way */
    void (*makeNow)(GeneratorPart *self, s32 arg1);         /* 0x10: the same as make in the classes that are known */
    void (*setListener)(GeneratorPart *self, void *listener); /* 0x14 */
} GeneratorPartMethods;
struct GeneratorPart {
    const GeneratorPartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    void setOptions(s32 count, const void *options) { vtable->setOptions(this, count, options); }
    void removeOne() { vtable->removeOne(this); }
    s32 count() { return vtable->count(this); }
    void make(s32 arg1) { vtable->make(this, arg1); }
    void makeNow(s32 arg1) { vtable->makeNow(this, arg1); }
    void setListener(void *listener) { vtable->setListener(this, listener); }
#endif
};

/* "monkey_ride": EnemyEntity_zak_pow_nrm, _zak_zou_nrm, _zak_ape_ufo, PlatformEntity: what a monkey can get into. */
typedef struct MonkeyRidePart MonkeyRidePart;
typedef struct MonkeyRidePartMethods {
    PartAnswer (*reserve)(MonkeyRidePart *self);            /* 0x00: false if somebody has it already */
    /* 0x04: the monkey with this name is in it now */
    void (*board)(MonkeyRidePart *self, const PartName *monkey, const PartName *arg2);
} MonkeyRidePartMethods;
struct MonkeyRidePart {
    const MonkeyRidePartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    PartAnswer reserve() { return vtable->reserve(this); }
    void board(const PartName *monkey, const PartName *arg2) { vtable->board(this, monkey, arg2); }
#endif
};

/* "monkey_hanger": EnemyEntity_default, EnemyEntity_base: an enemy that carries a monkey. */
typedef struct MonkeyHangerPart MonkeyHangerPart;
typedef struct MonkeyHangerPartMethods {
    void (*attach)(MonkeyHangerPart *self, void *monkey);   /* 0x00 */
    void (*detach)(MonkeyHangerPart *self);                 /* 0x04 */
    void (*getPlace)(MonkeyHangerPart *self, struct Matrix *out); /* 0x08: the matrix of the point where the monkey hangs */
} MonkeyHangerPartMethods;
struct MonkeyHangerPart {
    const MonkeyHangerPartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    void attach(void *monkey) { vtable->attach(this, monkey); }
    void detach() { vtable->detach(this); }
    void getPlace(struct Matrix *out) { vtable->getPlace(this, out); }
#endif
};

/* "enemy_system": EnemyEntity and the enemies below it. */
typedef struct EnemySystemPart EnemySystemPart;
typedef struct EnemySystemPartMethods {
    void *(*virtual_00)(EnemySystemPart *self);             /* 0x00 */
} EnemySystemPartMethods;
struct EnemySystemPart {
    const EnemySystemPartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    void *virtual_00() { return vtable->virtual_00(this); }
#endif
};

/* "item_chatcher": PlayerEntity, EnemyEntity_zak_dro_yel (a thief); genieEntity and RCCarEntity give out the one of the
 * player. */
typedef struct ItemCatcherPart ItemCatcherPart;
typedef struct ItemCatcherPartMethods {
    /* 0x00: the player gets an item: 0 to 2 count as 1, 5 and 10 (probably chips), 4 and 5 give 20 or 100 (probably
       energy) */
    void (*take)(ItemCatcherPart *self, s32 kind);
} ItemCatcherPartMethods;
struct ItemCatcherPart {
    const ItemCatcherPartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    void take(s32 kind) { vtable->take(this, kind); }
#endif
};

/* "rccar": RCCarEntity. */
typedef struct RCCarPart RCCarPart;
typedef struct RCCarPartMethods {
    s32 (*virtual_00)(RCCarPart *self);                     /* 0x00 */
    void (*destroy)(RCCarPart *self);                       /* 0x04: without an explosion */
} RCCarPartMethods;
struct RCCarPart {
    const RCCarPartMethods *vtable;
    u8 pad04[0x1C];
    void *owner;                /* 0x20 */
#ifdef __cplusplus
    s32 virtual_00() { return vtable->virtual_00(this); }
    void destroy() { vtable->destroy(this); }
#endif
};

/* "genie": genieEntity. */
typedef struct GeniePart GeniePart;
typedef struct GeniePartMethods {
    void (*virtual_00)(GeniePart *self, PartBool on);       /* 0x00: sets a flag of the genie */
    PartAnswer (*contains)(GeniePart *self, u128 point);    /* 0x04: true if the point is not farther than radius */
    void (*virtual_08)(GeniePart *self);                    /* 0x08: empty */
    void (*virtual_0C)(GeniePart *self);                    /* 0x0C */
    void (*virtual_10)(GeniePart *self, f32 arg1);          /* 0x10 */
} GeniePartMethods;
struct GeniePart {
    const GeniePartMethods *vtable;
    f32 radius;                 /* 0: it has no effect */
    void *owner;
#ifdef __cplusplus
    void virtual_00(PartBool on) { vtable->virtual_00(this, on); }
    PartAnswer contains(u128 point) { return vtable->contains(this, point); }
    void virtual_08() { vtable->virtual_08(this); }
    void virtual_0C() { vtable->virtual_0C(this); }
    void virtual_10(f32 arg1) { vtable->virtual_10(this, arg1); }
#endif
};

/* "galleryItemIF": GalleryItemEntity: a thing in a showcase. */
typedef struct GalleryItemPart GalleryItemPart;
typedef struct GalleryItemPartMethods {
    void (*destruct)(GalleryItemPart *self);                /* 0x00 */
    void (*destroy)(GalleryItemPart *self);                 /* 0x04: also frees it */
    void (*show)(GalleryItemPart *self, PartBool on);       /* 0x08 */
    void (*setPlace)(GalleryItemPart *self, const void *place); /* 0x0C: four vectors */
} GalleryItemPartMethods;
struct GalleryItemPart {
    const GalleryItemPartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    void show(PartBool on) { vtable->show(this, on); }
    void setPlace(const void *place) { vtable->setPlace(this, place); }
#endif
};

/* "stationDemoIF": TravelDemoManagerEntity: the talk before a journey. */
typedef struct StationDemoPart StationDemoPart;
typedef struct StationDemoPartMethods {
    PartAnswer (*isDone)(StationDemoPart *self);            /* 0x00 */
    s32 (*answer)(StationDemoPart *self);                   /* 0x04 */
    void (*end)(StationDemoPart *self);                     /* 0x08: removes the object */
    void (*start)(StationDemoPart *self);                   /* 0x0C */
    void (*destruct)(StationDemoPart *self);                /* 0x10 */
    void (*destroy)(StationDemoPart *self);                 /* 0x14: also frees it */
} StationDemoPartMethods;
struct StationDemoPart {
    const StationDemoPartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    PartAnswer isDone() { return vtable->isDone(this); }
    s32 answer() { return vtable->answer(this); }
    void end() { vtable->end(this); }
    void start() { vtable->start(this); }
#endif
};

/* "stationCharIf": StationAkieEntity: the one who talks there. */
typedef struct StationCharPart StationCharPart;
typedef struct StationCharPartMethods {
    void (*play)(StationCharPart *self, const char *motion); /* 0x00: once */
    void (*setNext)(StationCharPart *self, const char *motion); /* 0x04: the motion after this one */
    void (*virtual_08)(StationCharPart *self);              /* 0x08: sets the byte 0x94 of the object */
    void (*virtual_0C)(StationCharPart *self);              /* 0x0C: clears it */
} StationCharPartMethods;
struct StationCharPart {
    const StationCharPartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    void play(const char *motion) { vtable->play(this, motion); }
    void setNext(const char *motion) { vtable->setNext(this, motion); }
    void virtual_08() { vtable->virtual_08(this); }
    void virtual_0C() { vtable->virtual_0C(this); }
#endif
};

/* "subCameraIF": SubCameraEntity: a second camera whose picture goes to a texture. */
typedef struct SubCameraPart SubCameraPart;
typedef struct SubCameraPartMethods {
    PartAnswer (*isOn)(SubCameraPart *self);                /* 0x00 */
    u128 (*position)(SubCameraPart *self);                  /* 0x04 */
    s32 (*draw)(SubCameraPart *self, void *view);           /* 0x08 */
    s32 (*getTexture)(SubCameraPart *self, s32 *out);       /* 0x0C: three numbers */
    void (*virtual_10)(SubCameraPart *self);                /* 0x10: empty */
} SubCameraPartMethods;
struct SubCameraPart {
    const SubCameraPartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    PartAnswer isOn() { return vtable->isOn(this); }
    u128 position() { return vtable->position(this); }
    s32 draw(void *view) { return vtable->draw(this, view); }
    s32 getTexture(s32 *out) { return vtable->getTexture(this, out); }
    void virtual_10() { vtable->virtual_10(this); }
#endif
};

/* "conte": ConteLauncherEntity. */
typedef struct ContePart ContePart;
typedef struct ContePartMethods {
    void (*end)(ContePart *self);                           /* 0x00: removes the object */
} ContePartMethods;
struct ContePart {
    const ContePartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    void end() { vtable->end(this); }
#endif
};

/* "iTrapRender": RopeEntity: draws the rope for the player's special view. */
typedef struct TrapRenderPart TrapRenderPart;
typedef struct TrapRenderPartMethods {
    void (*draw)(TrapRenderPart *self);                     /* 0x00 */
} TrapRenderPartMethods;
struct TrapRenderPart {
    const TrapRenderPartMethods *vtable;
    void *owner;
#ifdef __cplusplus
    void draw() { vtable->draw(this); }
#endif
};

/* "weapon": The seven classes of shots. weapon_report writes what happened to the shot and tells the listener. */
typedef struct WeaponPart WeaponPart;
struct WeaponPart {
    s32 shot;                   /* 0 BulletEntity, 1 StoneEntity, 2 MissileEntity, 3 GrenadeEntity, 4 BananaTrapEntity,
                                   5 ParalyzerEntity, 6 ReturnBulletEntity */
    void *params;               /* the settings of the shot; the first query makes a copy that others may change */
    u32 event;                  /* 1: its time is over, 2: it hit an object, 3: it hit a wall, 4: it was hit */
    Entity *target;             /* what it hit */
    void *listener;             /* gets the events, or 0 (weapon_setListener) */
};

/* "SeEntHolder": BreakableEntity, ButtonEntity, CollidableEntity, PlatformEntity, RangeSwitchEntity; made by the first
 * query. The sounds that belong to an object: SeEntityHolder_add, SeEntityHolder_kick. The name is from the message
 * "SeEntityHolderInterface". */
typedef struct SeEntityHolderPart SeEntityHolderPart;
struct SeEntityHolderPart {
    const void *vtable;         /* SeEntityHolder_vtable */
    u8 pad04[0x0C];
    PartName owner;
    void *sounds;               /* 0x30 */
    u8 pad34[0x0C];
};

/* "InfTransmitter": BreakableEntity, CarEntity, SaruCar2Entity, PlatformEntity: tells something about the object, by kind
 * (texts of the program call two of them Transmitter::TYPE_BANANA, 5, and Transmitter::TYPE_AREA, 3). InfTransmitter_setMonkey fills
 * it, InfTransmitter_turnOff switches it off. */
typedef struct InfTransmitterPart InfTransmitterPart;
struct InfTransmitterPart {
    PartBool on;
    PartBool changed;
    s8 kind;
    u8 pad03[0x0D];
    PartName name;
    u8 pad30[0x50];
};

/* "ValueIfc": ControllerEntity, LightHandlerEntity: four numbers that move towards their goal; other objects go by the
 * first one. ValueInterface_reqLimX starts a movement, ValueInterface_reqImm sets the value. */
typedef struct ValuePart ValuePart;
struct ValuePart {
    u8 pad00[0x80];
    u128 value;                 /* 0x80: four floats */
    u128 unknown_90, unknown_A0;
    u8 padB0[0x32];
    PartBool unknown_E2, unknown_E3;
    u8 padE4[0x0C];
};

/* "finishblow": five classes of enemies: what flies off when it is hit. */
typedef struct FinishBlowPart FinishBlowPart;
struct FinishBlowPart {
    void *pieces[2];            /* or 0 */
};

/* "iZone": PlayerEntity (with a gadget for it), VehicleEntity_car: a RangeSwitchEntity writes where it wants the object
 * to go. */
typedef struct ZonePart ZonePart;
struct ZonePart {
    PartBool active;            /* the reader clears it */
    u128 point, direction;      /* 0x10 */
    u128 matrix[4];             /* 0x30 */
};

/* "iDashBall": PlayerEntity. */
typedef struct DashBallPart DashBallPart;
struct DashBallPart {
    Entity *current;
    s32 count;
    s32 entries[32];
};

/* "iHeroSwitch": PlayerEntity. */
typedef struct HeroSwitchPart HeroSwitchPart;
struct HeroSwitchPart {
    Entity *touched;            /* the switch it stands at, or 0 */
};

/* "iTrapTracker": TrapSingleEntity, the one object that holds what all traps share. */
typedef struct TrapTrackerPart TrapTrackerPart;
struct TrapTrackerPart {
    f32 time;                   /* counts up by 1 */
};

/* "bar_release": BarEntity. */
typedef struct BarReleasePart BarReleasePart;
struct BarReleasePart {
    f32 time;                   /* when the player let go of the bar */
    f32 unknown_04;
};

/* "bar_interface": PlayerEntity (only if getTrapSingle gives the player): the bar that the player can grab.
 * BarEntity_onTouch fills it, BarPart_getIfInReach says whether the player may take hold. */
typedef struct BarPart BarPart;
struct BarPart {
    f32 grip;                   /* where on the bar: 0 the lower end, 1 the upper one */
    f32 yaw, side;
    u8 pad0C[0x04];
    u128 position, from, to;    /* 0x10 */
    u128 matrix[4];             /* 0x40 */
    void *bar;                  /* 0x80: handle of the BarEntity */
    s32 barStamp;
    u8 pad88[0x08];
    PartBool held;              /* 0x90 */
    PartBool near;
    f32 releaseTime;            /* 0x94: the time of iTrapTracker when it let go: it cannot grab again for half a second */
    f32 touchTime;              /* 0x98: when it touched the bar last */
};

/* "iHanger": PlayerEntity: the hangers that the player touches, and the one whose trigger is on (PlayerGrip_findTarget looks for
 * it). */
typedef struct HangerPart HangerPart;
struct HangerPart {
    const void *vtable;         /* PlayerHanger_vtable */
    void *touched;              /* up to 16 */
    f32 unknown_08;
    u8 pad0C[0x0C];
};

/* "iRope": PlayerEntity: the same for the ropes. */
typedef struct RopePart RopePart;
struct RopePart {
    const void *vtable;
    void *touched;              /* up to 16 */
    u8 pad08[0x08];
    u128 unknown_10;
    f32 unknown_20;
    u8 pad24[0x0C];
};

/* "EvInterface": ButtonEntity, RangeSwitchEntity: who wants to know of "onDamage" and "onTouch". EvInterface_listen adds
 * one. */
typedef struct ListenerPart ListenerPart;
struct ListenerPart {
    void *unknown_00;
    void *lists;                /* a map from the event to its listeners */
};

/* "IfcReviveEx": ReviveExEntity: the places where the player can start again. IfcReviveEx_addPoint adds a group, IfcReviveEx_addBoxToLastPoint a
 * place. */
typedef struct RevivePart RevivePart;
struct RevivePart {
    void *groups;
};

/* "iEnvSeHolder": EnvSeHolderEntity: sounds of the surroundings. EnvSeHolder_add adds one, EnvSeHolder_setOn switches those
 * with one name. */
typedef struct EnvSeHolderPart EnvSeHolderPart;
struct EnvSeHolderPart {
    void *sounds;
};

/* "iFogParamHolder": TrapSingleEntity: the fogs of the stage by name. FogParamHolder_add adds one, FogParamHolder_find looks one
 * up. */
typedef struct FogParamHolderPart FogParamHolderPart;
struct FogParamHolderPart {
    s32 unknown_00;
    void *fogs;
};

/* "iLightHolder": TrapSingleEntity: the lights of the stage by name. LightHolder_add adds one, LightHolder_find looks one
 * up. */
typedef struct LightHolderPart LightHolderPart;
struct LightHolderPart {
    s32 unknown_00;
    void *lights;
};

/* "iSpring": TrapSingleEntity: the settings of springs by name. SpringHolder_add adds one, SpringHolder_find looks one up. */
typedef struct SpringHolderPart SpringHolderPart;
struct SpringHolderPart {
    s32 unknown_00;
    void *springs;
};

/* "iDashBallHolder": TrapSingleEntity. DashBallHolder_add adds one to its list. */
typedef struct DashBallHolderPart DashBallHolderPart;
struct DashBallHolderPart {
    void *owner;
};

/* "iArgBreak": TrapSingleEntity. ArgBreak_add keeps a copy of the settings of a broken object, at most 20. */
typedef struct ArgBreakPart ArgBreakPart;
struct ArgBreakPart {
    void *owner;
};

/* "iVectorMap": RopeEntity: points by name ("start", "end"). VectorMap_set writes one, VectorMap_get reads one. */
typedef struct VectorMapPart VectorMapPart;
struct VectorMapPart {
    struct {
        PartName name;
        u128 point;
    } entries[4];
    s32 count;                  /* 0xC0 */
    u8 padC4[0x0C];
};

/* "vehicleBoatIF": VehicleEntity_boat. VehicleBoatInterface_getRightOarSpeed to VehicleBoatInterface_setStrokeStrength work on it. */
typedef struct BoatPart BoatPart;
struct BoatPart {
    void *unknown_00;
    void *owner;
};

/* "vehicleIF": VehicleEntity_robot, VehicleEntity_tank. */
typedef struct VehiclePart VehiclePart;
struct VehiclePart {
    void *vehicle;              /* the object itself; its kind is at 0x58 */
};

/* "Car": CarEntity. CarInterface_addTouched adds a number to its list. */
typedef struct CarPart CarPart;
struct CarPart {
    void *numbers;
};

#endif
