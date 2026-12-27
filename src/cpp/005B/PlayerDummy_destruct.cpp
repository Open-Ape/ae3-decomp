// PlayerDummy_destruct: destructor of the class whose vtable is at 0x006B1BB8
struct PlayerStateBase { virtual void key(); virtual ~PlayerStateBase(); };
struct PlayerDummy : PlayerStateBase { virtual void key(); virtual ~PlayerDummy(); };
PlayerDummy::~PlayerDummy() {}
