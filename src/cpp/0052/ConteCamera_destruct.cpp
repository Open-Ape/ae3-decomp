// ConteCamera_destruct: destructor of the class whose vtable is at 0x006AFBB8
struct Camera { virtual void key(); virtual ~Camera(); };
struct ConteCamera : Camera { virtual void key(); virtual ~ConteCamera(); };
ConteCamera::~ConteCamera() {}
