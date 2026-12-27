#ifndef GAME_SCRIPTS_TRAVEL_STATION_H
#define GAME_SCRIPTS_TRAVEL_STATION_H

/*
 * The travel station, where the player chooses the stages. Akie (the object StationAkie, the character npc_aki) stands there,
 * explains new gadgets, costumes and stages (TravelDemoManagerEntity) and says something when the player comes to a shop for
 * the first time (StationComment).
 */
#include "game/types.h"
#include "game/entity.h"
#include "game/scripts/stage_commands.h"
#include "game/text/tags.h"

struct Puppet;
struct Model;

/* The numbers of texts and pictures of other systems, valid until these delete them. */
typedef s32 LabelHandle;

/* The pictures of a screen: a list of parts, each with an animation. */
struct PictureList {
    void *first, *memory;

    PictureList();
    ~PictureList() throw();
};

/* A text of Akie's in the window at the bottom of the screen. One more can wait behind it. */
struct StationComment {
    simd::Vector place;                 /* 0x00 */
    PictureList pictures;               /* 0x10 */
    LabelHandle label;                  /* 0x18 */
    char name[0x40];                    /* 0x1C: "approach_..." */
    struct Text { char group[0x20], text[0x20]; } waiting[1];   /* 0x5C */
    s32 waitingCount;                   /* 0x9C */
    bool closing, done;                 /* 0xA0 */
    s32 wait;                           /* 0xA4: frames until it is done */

    StationComment();
    StationComment(const char *name);
    ~StationComment() throw();
    void reset();
    void add(const char *group, const char *text);
    void update();
    const char *findText();
    void loadPictures();
    void freePictures();
};                                      /* 0xB0 */

/* Has a comment while one is shown. */
struct StationCommentSlot {
    StationComment *comment;

    StationCommentSlot() throw();
    ~StationCommentSlot() throw();
    void start(const char *name);
    bool startIfNew(const char *name);
    void add(const char *group, const char *text);
    void update();
    bool isRunning();
};

/* An animation time that goes to a target. */
struct TravelDemoTime {
    f32 value, step, target;
    s32 mode;                           /* 1: by a part of the way that is left, else by step */
    f32 rate;
    bool wraps;

    TravelDemoTime();
};

enum TravelItemType {
    TRAVEL_GADGET = 0,                  /* a model turns beside Akie */
    TRAVEL_IN_HAND = 1,                 /* Akie has the model in her hand */
    TRAVEL_TEXT = 2,                    /* no model: the picture goes dark and Akie talks */
    TRAVEL_BY_NAME = 3                  /* the name of the text says which item it is */
};

struct TravelItem {
    s32 type, number;
};

/* The text that belongs to an item. */
struct TravelItemRow : TravelItem {
    const char *text;                   /* "c_t01" */
};

struct TravelGadgetModel {
    s32 number;
    const char *model, *motion;         /* "gm_b_rad", "gm_b_rad_sel"; with other costumes of the gadgets "gm_g_..." */
    f32 scale;
    f32 x, y, z;
    f32 pitch, yaw, roll;
    s32 picture;                        /* which picture has its name */
};                                      /* 0x2C */

/* What TravelDemoManagerEntity gets. */
struct TravelDemoOrder {
    TravelItem item;
    u8 pad08[8];
    union {
        struct { u128 f10, f20; };
        char text[32];                  /* for TRAVEL_BY_NAME: "c_t01" */
    };
};

struct TravelDemoManagerEntity;

/* A question with its answers. */
struct StationDialog {
    ~StationDialog() throw();
};

/* The part "stationDemoIF" (StationDemoPart in entity/parts.h) as a class. */
struct TravelDemoPart {
    TravelDemoManagerEntity *owner;

    TravelDemoPart(TravelDemoManagerEntity *owner) : owner(owner) {}
    virtual u8 isDone();
    virtual s32 answer();
    virtual void end();
    virtual void start();
    virtual ~TravelDemoPart() throw() {}
};

/* The tag "akie" in a text: "akie%mot%NAME" and "akie%loop_mot%NAME" let her play a motion, "akie%text_wait%FRAMES" keeps
 * the text for a time. */
struct AkieTagHandler : TagHandler {
    TravelDemoManagerEntity *owner;     /* 0x30 */

    AkieTagHandler(TravelDemoManagerEntity *owner) : owner(owner) { TagHandler_setTag(this, "akie"); }
    virtual s32 run(const char *text);
    virtual ~AkieTagHandler() {}
};                                      /* 0x40 */

/* What TravelDemoManagerEntity does. */
enum TravelDemoStep {
    TRAVEL_DEMO_LOAD = 0,               /* camera, model, files */
    TRAVEL_DEMO_OPEN = 1,               /* waits for the files, then text, voice and pictures */
    TRAVEL_DEMO_TEXT = 2,
    TRAVEL_DEMO_ASK = 3,                /* a question in a window on the monitor */
    TRAVEL_DEMO_CLOSE = 4
};

/* Shows an item at the station: camera, swaying model, text and voice. */
struct TravelDemoManagerEntity : Entity {
    PictureList parts;                  /* 0x058: the parts of its screen */
    void *camera;                       /* 0x060 */
    void *previousCamera;               /* 0x064 */
    Model *model;                       /* 0x068 */
    Model *secondModel;                 /* 0x06C, or 0 */
    TravelDemoTime motion;              /* 0x070 */
    f32 pitch, yaw;                     /* 0x088: phases of the slow sway */
    simd::Vector modelPosition;         /* 0x090 */
    LabelHandle comment;                /* 0x0A0 */
    s32 wait;                           /* 0x0A4: frames */
    TravelDemoOrder order;              /* 0x0B0 */
    StationDialog *dialog;                       /* 0x0E0 */
    s32 step;                           /* 0x0E4: TravelDemoStep */
    s32 frames;                         /* 0x0E8 */
    bool active, closing;               /* 0x0EC */
    bool commented;                     /* 0x0EE: the text was shown before */
    s32 answer;                         /* 0x0F0: of the dialog */
    s32 voice;                          /* 0x0F4 */
    f32 volume;                         /* 0x0F8 */
    TravelDemoPart part;                /* 0x0FC */
    AkieTagHandler tag;                 /* 0x110 */

    TravelDemoManagerEntity(const simd::Octaword &name, const TravelDemoOrder &order);
    virtual ~TravelDemoManagerEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};                                      /* 0x150 */

struct StationAkieEntity;

/* The part "stationCharIf" (StationCharPart in entity/parts.h) as a class. */
struct StationAkiePart {
    StationAkieEntity *owner;

    StationAkiePart(StationAkieEntity *owner) : owner(owner) {}
    virtual void play(const char *motion);
    virtual void setNext(const char *motion);
    virtual void keepStill();
    virtual void lookAtPlayer();
};

/* Akie. Her head turns to the player. */
struct StationAkieEntity : Entity {
    s32 frames;                         /* 0x58 */
    f32 talkTime;                       /* 0x5C: her mouth moves while a voice is heard */
    StationAkiePart part;               /* 0x60 */
    simd::Octaword nextMotion;          /* 0x70: when the present one is over */
    f32 turn;                           /* 0x90: angle to the player */
    bool still;                         /* 0x94: does not turn */
    Puppet *puppet;                     /* 0x98 */
    s32 spine, neck, head;              /* 0x9C: numbers of the bones */

    StationAkieEntity(const simd::Octaword &name);
    virtual ~StationAkieEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void preDraw();
    virtual void update();
    void turnHead();
};                                      /* 0xB0 */

/* Akie says something when the player comes back to the station; stationTalk_choose says what, or 0. */
struct StationTalk : StageEvent {
    TravelDemoManagerEntity *demo;

    virtual ~StationTalk() throw() {}
    virtual void start();
    virtual s32 update();
};

extern "C" {
TravelDemoManagerEntity *TravelDemoManagerEntity_create(const simd::Octaword &name, const TravelDemoOrder &order);
const TravelItemRow *travelDemo_findItem(const TravelItem *item);
const TravelGadgetModel *travelDemo_findGadgetModel(const TravelItem *item);

s32 stationComment_isNew(const char *name);

/* Expressions of the faces: NpcFaceAnimManager::set for the motion that the puppet plays, and for one with this name. */
void npcFace_setForMotion(s32 npc, Puppet *puppet, s32 channel);
void npcFace_setByName(s32 npc, Puppet *puppet, const char *motion, s32 channel, f32 time);
void stationCamera_requestSwitch();
}

#endif
