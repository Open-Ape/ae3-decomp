// VInterpolate_destruct: destructor of the class whose vtable is at 0x006B4258
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VInterpolate : EntityState { virtual void key(); virtual ~VInterpolate(); };
VInterpolate::~VInterpolate() {}
