// ValuePathBehavior_destruct: destructor of the class whose vtable is at 0x006B5968
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct ValuePathBehavior : EntityState { virtual void key(); virtual ~ValuePathBehavior(); };
ValuePathBehavior::~ValuePathBehavior() {}
