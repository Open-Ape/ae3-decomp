// VSleepState_destruct: destructor of the class whose vtable is at 0x006ADBA8
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VSleepState : EntityState { virtual void key(); virtual ~VSleepState(); };
VSleepState::~VSleepState() {}
