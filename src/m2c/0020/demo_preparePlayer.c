#include "common.h"

typedef struct {
    u128 a, b;
} Name;

typedef struct {
    s32 f0;
    s32 count;
} Group;

extern Group playerStatus;
extern const Name NAME_demo_costumeType;
void *getGameValues(void);
void PlayerStatus_raiseCostumeEnergyMax(Group *);
void Variables_setNumber(void *, Name *, s32);

#ifdef VERSION_SCPS_15096
extern const Name NAME_demo_demoType; /* "demo_type" */
void *getGlobalValues(void);
s32 demo_getPasswordSet(void);
#endif

void demo_preparePlayer(void) {
#ifdef VERSION_SCPS_15096
    /* The Japanese version stores the number of the password set in use first. */
    Group *g = &playerStatus;
    void *flags = getGlobalValues();
    void *owner = getGameValues();
    Name name = NAME_demo_demoType;

    Variables_setNumber(flags, &name, demo_getPasswordSet());
#else
    void *owner = getGameValues();
    Group *g = &playerStatus;
    Name name;
#endif

    g->count = 1;
    PlayerStatus_raiseCostumeEnergyMax(g);
    PlayerStatus_raiseCostumeEnergyMax(g);
    name = NAME_demo_costumeType;
    Variables_setNumber(owner, &name, 2);
}
