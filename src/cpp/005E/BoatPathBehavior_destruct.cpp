// BoatPathBehavior_destruct: destructor of the class whose vtable is at 0x006B5B98
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct BoatPathBehavior : EntityState { virtual void key(); virtual ~BoatPathBehavior(); };
BoatPathBehavior::~BoatPathBehavior() {}
