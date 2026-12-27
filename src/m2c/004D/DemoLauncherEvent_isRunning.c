#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void music_fadeTo(f32, f32);
void chipItems_setTimeRuns();
unsigned char stage_isSnakeGame(void);
void entities_setRunningKinds();
void entities_clearRunsAlways();
int getPlayer();
void screenFade_hideBars();
void StatusEnergy_fadeTo(s32, f32, f32);
void GadgetButtons_fadeTo(s32, f32, f32);
void mgsStatus_setVisible(u8);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void soundFilter_clearLists();
void SoundConfig_fadeForDemo();
int getTrapSingle();
void MessagePipe_send();
s32 DemoCameraPlayer_update();
extern s32 D_006981A8;
extern s32 D_006A3318;
extern s32 gadgetButtons_instance;
extern s128 D_006DFE20; /* "player" */
extern s128 D_006DFEF0; /* "MessagePipe" */
extern u8 D_006DFF60;

/* Moves the demo on by one frame; returns 0 at its end, after objects, player, music and displays have been released. */
s32 DemoLauncherEvent_isRunning(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    f32 temp_f20;
    MessagePipePart *messages;
    s32 var_v0;
    Entity *entity;
    Entity *player;
    PlayerPart *playerPart;

    if (DemoCameraPlayer_update(arg0 + 0x340) != 0) {
        SoundConfig_fadeForDemo(D_006981A8);
        var_v0 = 1;
    } else {
        soundFilter_clearLists();
        music_fadeTo(1.0f, 0.33f);
        entity = (Entity *)getTrapSingle();
        messages = entity->vtable->query(entity, D_006DFEF0);
        *(Name *)sp = Octaword_fromText((const char *)&D_006DFF60);
        MessagePipe_send(messages, sp);
        entities_setRunningKinds(-1);
        entities_clearRunsAlways();
        player = (Entity *)getPlayer();
        playerPart = player->vtable->query(player, D_006DFE20);
        playerPart->vtable->hold(playerPart, 0, 0);
        if (stage_isSnakeGame() == 0) {
            temp_f20 = 0.083f;
            StatusEnergy_fadeTo(D_006A3318, 1.0f, temp_f20);
            GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, temp_f20);
        } else {
            mgsStatus_setVisible(1);
        }
        screenFade_hideBars();
        M2C_FIELD(arg0, s32 *, 0x440) = (s32) (M2C_FIELD(arg0, s32 *, 0x440) + 1);
        chipItems_setTimeRuns(1);
        var_v0 = 0;
    }
    return var_v0;
}
