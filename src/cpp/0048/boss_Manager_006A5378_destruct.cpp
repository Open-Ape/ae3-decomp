// boss_Manager_006A5378_destruct: destructor of the class whose vtable is at 0x006A5370
#include "game/entity/boss_Manager.h"

struct boss_Manager_006A5378 : boss_Manager {
    boss_Manager_006A5378();
    virtual void update();
    virtual void onDebugPad80();
    virtual ~boss_Manager_006A5378() throw();
};

boss_Manager_006A5378::~boss_Manager_006A5378() throw() {}
