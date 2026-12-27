// HugeSpecter_IdleState_destruct: destructor of the class whose vtable is at 0x006B5300
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct HugeSpecter_IdleState : EntityState { virtual void key(); virtual ~HugeSpecter_IdleState(); };
HugeSpecter_IdleState::~HugeSpecter_IdleState() {}
