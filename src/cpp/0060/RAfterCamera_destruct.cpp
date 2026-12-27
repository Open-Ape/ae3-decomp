// RAfterCamera_destruct: destructor of the class whose vtable is at 0x006B6CD0
struct Camera { virtual void key(); virtual ~Camera(); };
struct RAfterCamera : Camera { virtual void key(); virtual ~RAfterCamera(); };
RAfterCamera::~RAfterCamera() {}
