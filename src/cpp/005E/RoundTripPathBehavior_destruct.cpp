// RoundTripPathBehavior_destruct: destructor of the class whose vtable is at 0x006B5BD0
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct RoundTripPathBehavior : EntityState { virtual void key(); virtual ~RoundTripPathBehavior(); };
RoundTripPathBehavior::~RoundTripPathBehavior() {}
