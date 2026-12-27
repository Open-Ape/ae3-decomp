// CatchTarget_Monkey_destruct, CatchTarget_Player_destruct, CatchTarget_destruct, LockTarget_destruct: complete-object destructors of four classes derived
// from the class whose vtable is at 0x006B3BA0. Each inlines the base destructor, which releases the member at 0x60.
#include "common.h"

extern "C" void EntityHandle_destruct(void *);

struct AimTarget {
    u8 pad004[0x5C];
    u8 member60;
    virtual void key();
    virtual ~AimTarget() { EntityHandle_destruct(&member60); }
};

struct CatchTarget_Monkey : AimTarget { virtual void key(); virtual ~CatchTarget_Monkey(); };
struct CatchTarget_Player : AimTarget { virtual void key(); virtual ~CatchTarget_Player(); };
struct CatchTarget : AimTarget { virtual void key(); virtual ~CatchTarget(); };
struct LockTarget : AimTarget { virtual void key(); virtual ~LockTarget(); };

CatchTarget_Monkey::~CatchTarget_Monkey() {}
CatchTarget_Player::~CatchTarget_Player() {}
CatchTarget::~CatchTarget() {}
LockTarget::~LockTarget() {}
