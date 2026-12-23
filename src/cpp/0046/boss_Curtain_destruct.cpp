// boss_Curtain_destruct: destructor of the class whose vtable is at 0x006A4740
#include "game/entity/boss_bossBase.h"

struct boss_Curtain : boss_bossBase {
    boss_Curtain();
    virtual void doUpdate();
    virtual const char *getStateName();
    virtual ~boss_Curtain() throw();
};

boss_Curtain::~boss_Curtain() throw() {}
