// EntityCamera_destruct: destructor of the class whose vtable is at 0x006B4318
struct Camera { virtual void key(); virtual ~Camera(); };
struct EntityCamera : Camera { virtual void key(); virtual ~EntityCamera(); };
EntityCamera::~EntityCamera() {}
