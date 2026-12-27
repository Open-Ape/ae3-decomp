// BrokenState_destruct: destructor of the class whose vtable is at 0x006B5548
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct BrokenState : EntityState { virtual void key(); virtual ~BrokenState(); };
BrokenState::~BrokenState() {}
