// HandDownState_destruct: destructor of the class whose vtable is at 0x006B53E0
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct HandDownState : EntityState { virtual void key(); virtual ~HandDownState(); };
HandDownState::~HandDownState() {}
