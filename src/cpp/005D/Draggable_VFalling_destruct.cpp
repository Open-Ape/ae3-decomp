// Draggable_VFalling_destruct: destructor of the class whose vtable is at 0x006B4DA0
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct Draggable_VFalling : EntityState { virtual void key(); virtual ~Draggable_VFalling(); };
Draggable_VFalling::~Draggable_VFalling() {}
