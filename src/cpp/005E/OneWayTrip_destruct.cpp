// OneWayTrip_destruct: destructor of the class whose vtable is at 0x006B5AF0
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct OneWayTrip : EntityState { virtual void key(); virtual ~OneWayTrip(); };
OneWayTrip::~OneWayTrip() {}
