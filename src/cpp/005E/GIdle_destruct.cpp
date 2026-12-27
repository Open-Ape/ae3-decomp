// GIdle_destruct: destructor of the class whose vtable is at 0x006B5338
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct GIdle : EntityState { virtual void key(); virtual ~GIdle(); };
GIdle::~GIdle() {}
