// Dropable_VFalling_destruct: destructor of the class whose vtable is at 0x006B4E98
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct Dropable_VFalling : EntityState { virtual void key(); virtual ~Dropable_VFalling(); };
Dropable_VFalling::~Dropable_VFalling() {}
