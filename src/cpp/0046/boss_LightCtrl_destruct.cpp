// boss_LightCtrl_destruct: destructor of the class whose vtable is at 0x006A4868
#include "game/entity/boss_bossBase.h"

struct boss_LightCtrl : boss_bossBase {
    boss_LightCtrl();
    virtual void doUpdate();
    virtual const char *getStateName();
    virtual ~boss_LightCtrl() throw();
};

boss_LightCtrl::~boss_LightCtrl() throw() {}
