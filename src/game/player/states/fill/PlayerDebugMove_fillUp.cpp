/* Belongs to states.cpp. Alone because of its build.flags: the two loads in the loop must stay behind their conditions. */
#include "game/player/player.h"

extern "C" {
void *statusValues_get();                                              /* the status display */
void StatusValues_readPlayer(void *display);                                  /* shows the new numbers */
void PlayerStatus_raiseCostumeEnergyMax(PlayerStatus *status);
void PlayerStatus_setPellets(PlayerStatus *status, s32 pellet, s32 count);
void PlayerStatus_setPelletsMax(PlayerStatus *status, s32 pellet, s32 most);
void Costume_addEnergy(PlayerCostume *costume, f32 energy);             /* adds energy for the next costume */
}

/* Full energy, energy for ten costumes, and at least 3 pellets of both kinds that run out, with room for 9. */
void PlayerDebugMove::fillUp()
{
    /* matching device: the object and the status stay in these registers. */
    register PlayerDebugMove *self asm("s0") = this;
    register PlayerStatus *status asm("s2") = &playerStatus;
    asm("" : "+r"(status) : "m"(playerStatus) : "memory");
    s32 left = 1;
    void *display = statusValues_get();
    PlayerStatus_addEnergy(status, 100.0f);
    PlayerStatus_raiseCostumeEnergyMax(status);
    Costume_addEnergy(self->body->costume, 1000.0f);

    const s32 kinds[2] = { PELLET_EXPLOSIVE, PELLET_GUIDED };
    const s32 *next = kinds;
    do {
        s32 kind = *next++;
        /* matching device: the place in the table is counted before the first condition and kept. */
        register s32 offset asm("s1") = kind * 4;
        if (status->pelletsMax[kind] < 9)
            PlayerStatus_setPelletsMax(status, kind, 9);
        asm("" : "+r"(offset));
        register u8 *entry asm("t7") = (u8 *)status + offset;
        if (*(s32 *)(entry + ((u8 *)playerStatus.pellets - (u8 *)&playerStatus)) < 3) {
            /* matching device: the kind is loaded in the delay slot of the condition. */
            register s32 pellet asm("a1") = kind;
            asm volatile("" : : "r"(pellet) : "memory");
            PlayerStatus_setPellets(status, pellet, 3);
        }
    } while (--left >= 0);
    StatusValues_readPlayer(display);
}
