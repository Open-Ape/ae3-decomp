// boss_Laser_006A5530_destruct: destructor of the class whose vtable is at 0x006A5528
#include "game/entity/boss_bossBase.h"

struct boss_Laser_006A5530 : boss_bossBase {
    boss_Laser_006A5530();
    virtual void onKill();
    virtual void doUpdate();
    virtual ~boss_Laser_006A5530() throw();
};

boss_Laser_006A5530::~boss_Laser_006A5530() throw() {}
