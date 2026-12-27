// VInrangeEffective_destruct: destructor of the class whose vtable is at 0x006B5FA0
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VInrangeEffective : EntityState { virtual void key(); virtual ~VInrangeEffective(); };
VInrangeEffective::~VInrangeEffective() {}
