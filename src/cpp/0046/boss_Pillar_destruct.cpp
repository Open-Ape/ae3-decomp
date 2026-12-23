// boss_Pillar_destruct: destructor of the class whose vtable is at 0x006A4788
#include "game/entity/boss_bossBase.h"

struct boss_Pillar : boss_bossBase {
    boss_Pillar();
    virtual void doUpdate();
    virtual const char *getStateName();
    virtual ~boss_Pillar() throw();
};

boss_Pillar::~boss_Pillar() throw() {}
