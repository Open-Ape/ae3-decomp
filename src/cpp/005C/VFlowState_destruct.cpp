// VFlowState_destruct: destructor of the class whose vtable is at 0x006B4648
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VFlowState : EntityState { virtual void key(); virtual ~VFlowState(); };
VFlowState::~VFlowState() {}
