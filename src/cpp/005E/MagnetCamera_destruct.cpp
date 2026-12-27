// MagnetCamera_destruct: destructor of the class whose vtable is at 0x006B57B8
struct Camera { virtual void key(); virtual ~Camera(); };
struct MagnetCamera : Camera { virtual void key(); virtual ~MagnetCamera(); };
MagnetCamera::~MagnetCamera() {}
