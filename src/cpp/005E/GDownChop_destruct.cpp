// GDownChop_destruct: destructor of the class whose vtable is at 0x006B52C8
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct GDownChop : EntityState { virtual void key(); virtual ~GDownChop(); };
GDownChop::~GDownChop() {}
