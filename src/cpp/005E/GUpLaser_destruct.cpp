// GUpLaser_destruct: destructor of the class whose vtable is at 0x006B53A8
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct GUpLaser : EntityState { virtual void key(); virtual ~GUpLaser(); };
GUpLaser::~GUpLaser() {}
