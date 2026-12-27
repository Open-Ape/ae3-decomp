// RobotCamera_destruct: destructor of the class whose vtable is at 0x006B7390
struct Camera { virtual void key(); virtual ~Camera(); };
struct RobotCamera : Camera { virtual void key(); virtual ~RobotCamera(); };
RobotCamera::~RobotCamera() {}
