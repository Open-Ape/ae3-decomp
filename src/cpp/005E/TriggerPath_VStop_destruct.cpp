// TriggerPath_VStop_destruct: destructor of the class whose vtable is at 0x006B5A10
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct TriggerPath_VStop : EntityState { virtual void key(); virtual ~TriggerPath_VStop(); };
TriggerPath_VStop::~TriggerPath_VStop() {}
