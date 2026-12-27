// WarpGateCamera_destruct: destructor of the class whose vtable is at 0x006B0340
struct Camera { virtual void key(); virtual ~Camera(); };
struct WarpGateCamera : Camera { virtual void key(); virtual ~WarpGateCamera(); };
WarpGateCamera::~WarpGateCamera() {}
