// RealTimeDemoCamera_destruct: destructor of the class whose vtable is at 0x006AF688
struct Camera { virtual void key(); virtual ~Camera(); };
struct RealTimeDemoCamera : Camera { virtual void key(); virtual ~RealTimeDemoCamera(); };
RealTimeDemoCamera::~RealTimeDemoCamera() {}
