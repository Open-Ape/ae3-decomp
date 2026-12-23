// boss_EnemyManager_006A5868_destruct: destructor of the class whose vtable is at 0x006A5860
#include "game/entity/boss_bossBase.h"

struct boss_EnemyManager_006A5868 : boss_bossBase {
    boss_EnemyManager_006A5868();
    virtual void doUpdate();
    virtual const char *getStateName();
    virtual ~boss_EnemyManager_006A5868() throw();
};

boss_EnemyManager_006A5868::~boss_EnemyManager_006A5868() throw() {}
