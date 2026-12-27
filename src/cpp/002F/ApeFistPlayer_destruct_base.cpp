// ApeFistPlayer_destruct_base and ApeFistPlayer_destruct: destructor of the class whose vtable is at 0x006B09A8 (base-object and
// complete-object copies)
struct ApeFistChar { virtual void key(); virtual ~ApeFistChar(); };
struct ApeFistPlayer : ApeFistChar { virtual void key(); virtual ~ApeFistPlayer(); };
ApeFistPlayer::~ApeFistPlayer() {}
