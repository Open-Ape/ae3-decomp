// boss_Wall_destruct: destructor of the class whose vtable is at 0x006A58A8
#include "game/entity/boss_bossBase.h"

struct boss_Wall : boss_bossBase {
    boss_Wall();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName();
    virtual ~boss_Wall() throw();
};

boss_Wall::~boss_Wall() throw() {}
