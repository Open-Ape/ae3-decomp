// Dropable_VWaitingIdle_destruct: destructor of the class whose vtable is at 0x006B4E10
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct Dropable_VWaitingIdle : EntityState { virtual void key(); virtual ~Dropable_VWaitingIdle(); };
Dropable_VWaitingIdle::~Dropable_VWaitingIdle() {}
