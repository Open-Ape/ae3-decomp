// RangeCamera_VIdleState_destruct: destructor of the class whose vtable is at 0x006B5E60
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct RangeCamera_VIdleState : EntityState { virtual void key(); virtual ~RangeCamera_VIdleState(); };
RangeCamera_VIdleState::~RangeCamera_VIdleState() {}
