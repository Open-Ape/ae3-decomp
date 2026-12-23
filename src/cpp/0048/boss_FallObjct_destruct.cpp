// boss_FallObjct_destruct: destructor of the class whose vtable is at 0x006A5818
#include "game/entity/boss_bossBase.h"

struct boss_FallObjct : boss_bossBase {
    boss_FallObjct();
    virtual void doUpdate();
    virtual const char *getStateName();
    virtual ~boss_FallObjct() throw();
};

boss_FallObjct::~boss_FallObjct() throw() {}
