// boss_EnemyManager_006A4B00_destruct: destructor of the class whose vtable is at 0x006A4AF8
#include "game/entity/boss_bossBase.h"

struct boss_EnemyManager_006A4B00 : boss_bossBase {
    boss_EnemyManager_006A4B00();
    virtual void doUpdate();
    virtual const char *getStateName();
    virtual ~boss_EnemyManager_006A4B00() throw();
};

boss_EnemyManager_006A4B00::~boss_EnemyManager_006A4B00() throw() {}
