#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void entities_setRunningKinds();
void entities_clearRunsAlways();
typedef struct Entry Entry;
typedef struct { s128 a, b; } Name;
Entry *entities_find(const Name *);
int getPlayer();
void SoundConfig_fadeForPhone();
extern s32 D_006981A8;
extern s128 D_0071A2D0; /* "player" */
extern const Name D_0071A440;

/* True while the call goes on; keeps the object breath_00 running meanwhile and sets stage and player free when it is
 * over. */
s32 PersonalPhoneEvent_isRunning(void *arg0) {
    Name key;
    s32 var_v0;
    Entity *player;
    PlayerPart *playerPart;
    void *temp_v0;

    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x90), u8 *, 5) != 0) {
        key = D_0071A440;
        temp_v0 = entities_find(&key);
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, _Bool *, 0x50) = 1;
        }
        SoundConfig_fadeForPhone(D_006981A8);
        var_v0 = 1;
    } else {
        entities_setRunningKinds(-1);
        entities_clearRunsAlways();
        player = (Entity *)getPlayer();
        playerPart = player->vtable->query(player, D_0071A2D0);
        playerPart->vtable->hold(playerPart, 0, 0);
        var_v0 = 0;
    }
    return var_v0;
}
