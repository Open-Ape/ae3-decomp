// TankSubjectiveCamera_destruct: destructor of the class whose vtable is at 0x006B73F8
struct Camera { virtual void key(); virtual ~Camera(); };
struct TankSubjectiveCamera : Camera { virtual void key(); virtual ~TankSubjectiveCamera(); };
TankSubjectiveCamera::~TankSubjectiveCamera() {}
