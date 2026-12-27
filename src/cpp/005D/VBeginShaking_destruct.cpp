// VBeginShaking_destruct: destructor of the class whose vtable is at 0x006B4E60
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VBeginShaking : EntityState { virtual void key(); virtual ~VBeginShaking(); };
VBeginShaking::~VBeginShaking() {}
