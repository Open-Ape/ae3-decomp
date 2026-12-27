// VDragging_destruct: destructor of the class whose vtable is at 0x006B4D68
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VDragging : EntityState { virtual void key(); virtual ~VDragging(); };
VDragging::~VDragging() {}
