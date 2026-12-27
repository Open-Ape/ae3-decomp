// BehindCamera_destruct: destructor of the class whose vtable is at 0x006B43D0
struct Camera { virtual void key(); virtual ~Camera(); };
struct BehindCamera : Camera { virtual void key(); virtual ~BehindCamera(); };
BehindCamera::~BehindCamera() {}
