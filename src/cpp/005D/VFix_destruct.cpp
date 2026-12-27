// VFix_destruct: destructor of the class whose vtable is at 0x006B4D18
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VFix : EntityState { virtual void key(); virtual ~VFix(); };
VFix::~VFix() {}
