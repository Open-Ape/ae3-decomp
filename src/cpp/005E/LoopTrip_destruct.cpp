// LoopTrip_destruct: destructor of the class whose vtable is at 0x006B5B28
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct LoopTrip : EntityState { virtual void key(); virtual ~LoopTrip(); };
LoopTrip::~LoopTrip() {}
