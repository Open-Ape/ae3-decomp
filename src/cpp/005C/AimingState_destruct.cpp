// AimingState_destruct: destructor of the class whose vtable is at 0x006B4740
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct AimingState : EntityState { virtual void key(); virtual ~AimingState(); };
AimingState::~AimingState() {}
