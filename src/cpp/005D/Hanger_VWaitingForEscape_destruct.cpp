// Hanger_VWaitingForEscape_destruct: destructor of the class whose vtable is at 0x006B5208
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct Hanger_VWaitingForEscape : EntityState { virtual void key(); virtual ~Hanger_VWaitingForEscape(); };
Hanger_VWaitingForEscape::~Hanger_VWaitingForEscape() {}
