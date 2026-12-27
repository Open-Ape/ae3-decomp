// LimitCamera_destruct: destructor of the class whose vtable is at 0x006B56E8
struct Camera { virtual void key(); virtual ~Camera(); };
struct LimitCamera : Camera { virtual void key(); virtual ~LimitCamera(); };
LimitCamera::~LimitCamera() {}
