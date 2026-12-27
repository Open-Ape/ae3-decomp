// PlayerDieDrown_destruct: destructor of the state in which he drowns (table 0x006B3208), below PlayerDie
struct PlayerDie { virtual void key(); virtual ~PlayerDie(); };
struct PlayerDieDrown : PlayerDie { virtual void key(); virtual ~PlayerDieDrown(); };
PlayerDieDrown::~PlayerDieDrown() {}
