// Rope_VIdleState_destruct: destructor of the class whose vtable is at 0x006B6AD0
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct Rope_VIdleState : EntityState { virtual void key(); virtual ~Rope_VIdleState(); };
Rope_VIdleState::~Rope_VIdleState() {}
