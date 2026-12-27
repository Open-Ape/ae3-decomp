// CarCamera_destruct: destructor of the class whose vtable is at 0x006B72F8
struct Camera { virtual void key(); virtual ~Camera(); };
struct CarCamera : Camera { virtual void key(); virtual ~CarCamera(); };
CarCamera::~CarCamera() {}
