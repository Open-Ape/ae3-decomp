// VWaitingForDamage_destruct: destructor of the class whose vtable is at 0x006B69F8
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VWaitingForDamage : EntityState { virtual void key(); virtual ~VWaitingForDamage(); };
VWaitingForDamage::~VWaitingForDamage() {}
