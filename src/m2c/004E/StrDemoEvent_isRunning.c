#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void entities_setRunningKinds(s32);
void entities_clearRunsAlways(void);
int cameras_getCurrent(void);
int getPlayer(void);
s32 strDemo_isSkipPressed(void);
void SceneCamera_setAngle(void *, f32);
void SceneCamera_lookAt(void *, s128, s128, s128, f32);
void SceneCamera_update(void *);
void screenFade_showBars(u8);
void screenFade_hideBars(void);
void screenFade_toBlack(f32);
void screenFade_fromLast(f32);
void realTimeDemo_update(f32);
void realTimeDemo_closeStream(void);
void realTimeDemo_delete(void);
s32 realTimeDemo_isReady(void);
void realTimeDemo_start(void);
s32 realTimeDemo_isOver(void);
void ***getSceneManager(void);
s32 SceneManager_getFirst(void ****);
void StatusEnergy_fadeTo(void *, f32, f32);
void GadgetButtons_fadeTo(void *, f32, f32);
int getGenie(void);
void guide_hide(void);
void *FirstPersonHelp_get(s32);
void StrDemoEvent_load(void *);

extern f32 game_pictureTime;
extern void *D_0064943C;
extern void *D_006A3318;
extern void *gadgetButtons_instance;
extern s128 D_006E6E60; /* "player" */
extern s128 D_006E6E70; /* "genie" */

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* Method offsets and flag names are inferred from the paired virtual calls. */
typedef struct {
    void *vt;
    u8 pending, flag, ready, fast;
    s32 frame, wait;
    u8 pad[0x34];
    s32 state;
} Action;

static inline void toggle(int on)
{
    Entity *obj = (Entity *)getPlayer();
    if (obj) {
        PlayerPart *playerPart = obj->vtable->query(obj, D_006E6E60);
        if (playerPart)
            playerPart->vtable->virtual_0C(playerPart, on);
    }
    obj = (Entity *)getGenie();
    if (obj) {
        GeniePart *genie = obj->vtable->query(obj, D_006E6E70);
        if (genie)
            genie->vtable->virtual_00(genie, on);
    }
}

static inline s128 withW(s128 v, f32 w)
{
    v4si pair;
    /* matching device: combine the W lane and the existing vector before rotating. */
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(w), "r"(v));
    v4si upper = __builtin_mips5900_prot3w(pair);
    return (s128)__builtin_mips5900_pcpyld((v2di)upper, (v2di)v);
}

/* One frame of a real-time demo within a stage: loads it, plays it until its end or a skip, then gives the stage back
 * to the player. */
s32 StrDemoEvent_isRunning(Action *p)
{
    p->frame++;
    if (!p->ready && p->frame >= 2)
        StrDemoEvent_load(p);
    if (!p->ready)
        return 1;

    guide_hide();
    toggle(0);
    if (p->pending) {
        switch (p->state) {
        case 0:
            if (realTimeDemo_isReady() && p->frame >= 11) {
                realTimeDemo_start();
                screenFade_showBars(0);
                p->state = 1;
                p->wait = 0;
            }
            p->flag = 0;
            break;
        case 1:
            realTimeDemo_update(game_pictureTime);
            p->wait++;
            if (realTimeDemo_isOver() || (p->wait >= 61 && strDemo_isSkipPressed())) {
                if (realTimeDemo_isOver()) {
                    p->fast = 0;
                } else {
                    screenFade_toBlack(0.01f);
                    p->fast = 1;
                }
                p->state = 2;
            }
            break;
        case 2:
            realTimeDemo_closeStream();
            p->pending = 0;
            break;
        }
        return 1;
    }

    realTimeDemo_delete();
    u8 *data = (u8 *)cameras_getCurrent();
    s128 second = M2C_FIELD(data, s128 *, 0x40);
    SceneCamera_lookAt(D_0064943C, withW(M2C_FIELD(data, s128 *, 0x30), 1.0f),
                  withW(second, 1.0f), M2C_FIELD(data, s128 *, 0x50), 0.0f);
    SceneCamera_setAngle(D_0064943C, M2C_FIELD(data, f32 *, 0x84));
    SceneCamera_update(D_0064943C);
    entities_setRunningKinds(-1);
    entities_clearRunsAlways();
    StatusEnergy_fadeTo(D_006A3318, 1.0f, 0.08f);
    GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, 0.08f);
    screenFade_hideBars();
    M2C_FIELD(SceneManager_getFirst((void ****)getSceneManager()), s64 *, 0x58) = -1;
    toggle(1);
    M2C_FIELD(FirstPersonHelp_get(0), u8 *, 0x1C) = 0;
    screenFade_fromLast(p->fast ? 0.2f : 0.4f);
    return 0;
}
