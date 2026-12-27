// VWater_destruct: destructor of the class whose vtable is at 0x006B5020
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VWater : EntityState { virtual void key(); virtual ~VWater(); };
VWater::~VWater() {}
