// CatchCamera_destruct: destructor of the class whose vtable is at 0x006B3AB0
struct CameraRequest { virtual void key(); virtual ~CameraRequest(); };
struct CatchCamera : CameraRequest { virtual void key(); virtual ~CatchCamera(); };
CatchCamera::~CatchCamera() {}
