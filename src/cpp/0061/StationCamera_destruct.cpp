// StationCamera_destruct: destructor of the class whose vtable is at 0x006B6E60
struct Camera { virtual void key(); virtual ~Camera(); };
struct StationCamera : Camera { virtual void key(); virtual ~StationCamera(); };
StationCamera::~StationCamera() {}
