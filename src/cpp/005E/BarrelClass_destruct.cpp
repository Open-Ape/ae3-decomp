// BarrelClass_destruct: destructor of the class whose vtable is at 0x006B5930
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct BarrelClass : EntityState { virtual void key(); virtual ~BarrelClass(); };
BarrelClass::~BarrelClass() {}
