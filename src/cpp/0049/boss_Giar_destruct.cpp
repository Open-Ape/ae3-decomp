// boss_Giar_destruct: destructor of the class whose vtable is at 0x006A5960
#include "game/entity/boss_bossBase.h"

struct boss_Giar : boss_bossBase {
    boss_Giar();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName();
    virtual ~boss_Giar() throw();
};

boss_Giar::~boss_Giar() throw() {}
