// DemoLauncherCamera_destruct: destructor of the class whose vtable is at 0x006ADC88
struct Camera { virtual void key(); virtual ~Camera(); };
struct DemoLauncherCamera : Camera { virtual void key(); virtual ~DemoLauncherCamera(); };
DemoLauncherCamera::~DemoLauncherCamera() {}
