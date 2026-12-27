// RangeCamera_destruct: destructor of the class whose vtable is at 0x006B5EE8
struct Camera { virtual void key(); virtual ~Camera(); };
struct RangeCamera : Camera { virtual void key(); virtual ~RangeCamera(); };
RangeCamera::~RangeCamera() {}
