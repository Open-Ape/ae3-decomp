// AttrVolSwitch_VStop_destruct: destructor of the class whose vtable is at 0x006B4208
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct AttrVolSwitch_VStop : EntityState { virtual void key(); virtual ~AttrVolSwitch_VStop(); };
AttrVolSwitch_VStop::~AttrVolSwitch_VStop() {}
