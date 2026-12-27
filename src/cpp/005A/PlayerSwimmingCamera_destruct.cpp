// PlayerSwimmingCamera_destruct: destructor of the class whose vtable is at 0x006B3290
struct CameraRequest { virtual void key(); virtual ~CameraRequest(); };
struct PlayerSwimmingCamera : CameraRequest { virtual void key(); virtual ~PlayerSwimmingCamera(); };
PlayerSwimmingCamera::~PlayerSwimmingCamera() {}
