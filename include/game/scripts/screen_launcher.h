#ifndef GAME_SCRIPTS_SCREEN_LAUNCHER_H
#define GAME_SCRIPTS_SCREEN_LAUNCHER_H

/*
 * ScreenLauncher: opens a screen when the player steps into a trigger: the shops, the fortune teller, the save screen, the
 * gate to the stages. Scripts make them with createFeatureLauncher, createWarpGateLauncher and createTutorialExit.
 */
#include "game/types.h"
#include "game/entity.h"
#include "game/scripts/stage_commands.h"
#include "game/scripts/travel_station.h"

/* The screen itself; each has a class of its own. */
struct LauncherScreen {
    bool isOpen;
    bool wantsOpen;             /* isOpen gets it with the next field */

    virtual ~LauncherScreen();
    virtual void preDraw();
    virtual void update();
};

/* A reference to an object that may be gone. */
struct EntityHandle {
    Entity *entity;
    s32 serial;

    EntityHandle() : entity(0) {}
    ~EntityHandle() throw();
};

struct ScreenLauncherEntity;

/* What the launcher gives to the stage (stageCommand_beginModelEvent). */
struct ScreenLauncherEvent : StageEvent {
    ScreenLauncherEntity *owner;
    LauncherScreen *screen;
    bool opened;
    bool skipped;               /* the screen stays closed this time */
    bool withSound;             /* a sound at the end */
    u64 frames;                 /* 0x10 */
    simd::Octaword comment;     /* 0x20: "approach_...", what Akie says when the player comes for the first time, or empty */
    StationCommentSlot slot;    /* 0x40 */

    ScreenLauncherEvent(ScreenLauncherEntity *owner, LauncherScreen *screen, const char *comment);
    virtual ~ScreenLauncherEvent() throw() { delete screen; }
    virtual void start();
    virtual s32 update();
    void requestCameraSwitch() __attribute__((noinline));
    bool hasComment() const;
    bool isComment(const simd::Octaword &name) const;
};                              /* 0x50 */

/* The part "Trigger" (TriggerPart in entity/parts.h) as a class: on while the screen is open. */
struct Trigger {
    bool on;
    s32 f08, f0C;
    f32 value;
    bool next;

    Trigger() { on = false; f08 = f0C = 9; value = 0; next = false; }
    virtual void set(s32 on) = 0;
    virtual ~Trigger() throw() {}
};

struct ScreenLauncherTrigger : Trigger {
    virtual void set(s32 on);
};

struct ScreenLauncherEntity : Entity {
    ScreenLauncherEvent event;          /* 0x060 */
    simd::Octaword triggerName;         /* 0x0B0: the object with the trigger */
    simd::Octaword leaveTag;            /* 0x0D0: the player stands here at the end, or empty */
    EntityHandle triggerEntity;         /* 0x0F0 */
    bool started;                       /* 0x0F8: until the player has left the trigger */
    ScreenLauncherTrigger trigger;      /* 0x0FC */

    ScreenLauncherEntity(const simd::Octaword &name, const simd::Octaword &triggerName, LauncherScreen *screen,
                         const char *comment, const simd::Octaword &leaveTag);
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
    bool hasLeaveTag() const;
};                                      /* 0x120 */

extern "C" {
/* feature: "fortune", "cinema", "shop_super", ...; 0 if there is no such one */
Entity *ScreenLauncherEntity_create(const simd::Octaword &name, const simd::Octaword &triggerName,
                                    const simd::Octaword &feature, const simd::Octaword &leaveTag);
Entity *warpGateLauncher_create(const simd::Octaword &name, const simd::Octaword &triggerName,
                                const simd::Octaword &leaveTag);
Entity *tutorialExit_create(const simd::Octaword &name, const simd::Octaword &triggerName);
}

#endif
