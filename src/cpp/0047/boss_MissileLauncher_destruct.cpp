// boss_MissileLauncher_destruct: destructor of the class whose vtable is at 0x006A4F98
#include "game/entity/boss_bossBase.h"

struct boss_MissileLauncher : boss_bossBase {
    boss_MissileLauncher();
    virtual void onKill();
    virtual void doUpdate();
    virtual ~boss_MissileLauncher() throw();
};

boss_MissileLauncher::~boss_MissileLauncher() throw() {}
