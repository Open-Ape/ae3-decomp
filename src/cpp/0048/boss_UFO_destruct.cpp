// boss_UFO_destruct: destructor of the class whose vtable is at 0x006A5448
#include "game/entity/boss_bossBase.h"

struct boss_UFO : boss_bossBase {
    boss_UFO();
    virtual Matrix getWorldMatrix();
    virtual ~boss_UFO() throw();
};

boss_UFO::~boss_UFO() throw() {}
