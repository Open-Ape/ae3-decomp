// VInitState_destruct: destructor of the class whose vtable is at 0x006B4610
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VInitState : EntityState { virtual void key(); virtual ~VInitState(); };
VInitState::~VInitState() {}
