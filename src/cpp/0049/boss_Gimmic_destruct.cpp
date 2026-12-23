// boss_Gimmic_destruct: destructor of the class whose vtable is at 0x006A56E8
#include "game/entity/boss_bossBase.h"

struct boss_Gimmic : boss_bossBase {
    boss_Gimmic();
    virtual void onKill();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName();
    virtual ~boss_Gimmic() throw();
};

boss_Gimmic::~boss_Gimmic() throw() {}
