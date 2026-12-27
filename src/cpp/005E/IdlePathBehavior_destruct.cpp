// IdlePathBehavior_destruct: destructor of the class whose vtable is at 0x006B5C78
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct IdlePathBehavior : EntityState { virtual void key(); virtual ~IdlePathBehavior(); };
IdlePathBehavior::~IdlePathBehavior() {}
