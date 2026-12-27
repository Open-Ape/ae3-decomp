// VMove_destruct: destructor of the class whose vtable is at 0x006B5C08
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VMove : EntityState { virtual void key(); virtual ~VMove(); };
VMove::~VMove() {}
