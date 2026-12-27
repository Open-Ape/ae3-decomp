// CosPathBehavior_destruct: destructor of the class whose vtable is at 0x006B5B60
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct CosPathBehavior : EntityState { virtual void key(); virtual ~CosPathBehavior(); };
CosPathBehavior::~CosPathBehavior() {}
