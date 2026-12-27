/*
 * Belongs to normal.cpp: the constructor of NormalCostume. The compiler makes two copies of it, one for derived classes and one for
 * complete objects. In the executable they differ (one calls the constructor of the list of models, the other has it inside),
 * so they are written as two functions here. They need -fno-strict-aliasing.
 */
#include "game/player/player.h"

/* A name that is known when the game is compiled. */
union LongName {
    char text[32];
    simd::Octaword name;
};

extern "C" {
/* The makers of the gadgets; each is in the file of its gadget. */
Gadget *Hands_create(PlayerBody *body);    /* the hands */
Gadget *Club_create(PlayerBody *body);    /* the club */
Gadget *Net_create(PlayerBody *body);    /* the net */
Gadget *Radar_create(PlayerBody *body);    /* the radar */
Gadget *Hoop_create(PlayerBody *body);    /* the hoop */
Gadget *Slingshot_create(PlayerBody *body);    /* the slingshot */
Gadget *RCCarRemote_create(PlayerBody *body);    /* the car */
Gadget *Flyer_create(PlayerBody *body);    /* the flyer */
Gadget *WaterNet_create(PlayerBody *body);    /* the net under water */

simd::Octaword playerFile_makePlayer(const char *part, s32 number);                 /* "pl_b_nrm" */
PlayerModel *Costume_loadModel(PlayerCostume *costume, const simd::Octaword *name);     /* loads it and gives it to the body */
s32 Model_attach(void *model, const simd::Octaword *name);

void NormalCostume_addShirt(NormalCostume *self);
void NormalCostume_addSkirt(NormalCostume *self);
void Costume_construct_base(PlayerCostume *self, PlayerBody *body, u32 gadgetCount);         /* the constructor of PlayerCostume */
void ModelList_construct(CostumeModels *self);                                            /* the constructor of CostumeModels */
extern char NormalCostume_methods[] asm("_ZTV13NormalCostume");
}

/* What both copies do after the parts have been made. */
static inline __attribute__((always_inline)) void setUp(NormalCostume *self, PlayerBody *body)
{
    self->lastButton = -1;
    simd::Octaword file = playerFile_makePlayer(0, 0);
    simd::Octaword copy = file;
    self->models.items[0] = Costume_loadModel(self, &copy);
    if (player_getCharacter() == CHARACTER_GIRL) {
        static const LongName SKIRT = { "pl_g_nrm_skirt2" };
        LongName name = SKIRT;
        Model_attach(self->models.items[0]->node->model, &name.name);
    }
    PlayerBody_setHold(body, 0);
    if (player_getCharacter() == CHARACTER_BOY)
        NormalCostume_addShirt(self);
    else
        NormalCostume_addSkirt(self);
    self->gadgets.items[GADGET_HANDS] = Hands_create(body);
    self->gadgets.items[GADGET_CLUB] = Club_create(body);
    self->gadgets.items[GADGET_NET] = Net_create(body);
    self->gadgets.items[GADGET_RADAR] = Radar_create(body);
    self->gadgets.items[GADGET_HOOP] = Hoop_create(body);
    self->gadgets.items[GADGET_SLINGSHOT] = Slingshot_create(body);
    self->gadgets.items[GADGET_CAR] = RCCarRemote_create(body);
    self->gadgets.items[GADGET_FLYER] = Flyer_create(body);
    self->gadgets.items[GADGET_WATER] = WaterNet_create(body);
}

extern "C" void NormalCostume_construct_base(NormalCostume *self, PlayerBody *body)
{
    Costume_construct_base(self, body, GADGET_COUNT);
    s32 i = 0;
    PlayerModel **model = self->models.items;
    *(char **)self = NormalCostume_methods + 8;
    do {
        *model = 0;
        i++;
        model++;
    } while (i == 0);
    setUp(self, body);
}

extern "C" void NormalCostume_construct(NormalCostume *self, PlayerBody *body)
{
    Costume_construct_base(self, body, GADGET_COUNT);
    *(char **)self = NormalCostume_methods + 8;
    ModelList_construct(&self->models);
    setUp(self, body);
}
