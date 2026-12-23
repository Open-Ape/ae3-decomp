// boss_EnemyManager_006A4700_destruct: destructor of the class whose vtable is at 0x006A46F8
#include "game/entity/boss_bossBase.h"

struct boss_EnemyManager_006A4700 : boss_bossBase {
    boss_EnemyManager_006A4700();
    virtual void doUpdate();
    virtual const char *getStateName();
    virtual ~boss_EnemyManager_006A4700() throw();
};

boss_EnemyManager_006A4700::~boss_EnemyManager_006A4700() throw() {}
