// VDeactiveState_destruct: destructor of the class whose vtable is at 0x006ADC00
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VDeactiveState : EntityState { virtual void key(); virtual ~VDeactiveState(); };
VDeactiveState::~VDeactiveState() {}
