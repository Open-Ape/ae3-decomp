// WaitingForGetOut_destruct: destructor of the class whose vtable is at 0x006B5F68
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct WaitingForGetOut : EntityState { virtual void key(); virtual ~WaitingForGetOut(); };
WaitingForGetOut::~WaitingForGetOut() {}
