// Destructor of an object that starts with two 24-byte handles: shuts the object down, then destroys the handles
// in reverse order. Retail keeps both destructor copies: the base-object one (D2) at 0x001ACAA0 and the
// complete-object one (D1) at 0x001ACAEC.
#include "common.h"

struct Handle_001ACAA0;
struct enemy_MonkeyRobotDisplay;
extern "C" {
void enemy_MonkeyRobotDisplay_close(enemy_MonkeyRobotDisplay *) throw();
void Ipicture_destruct(Handle_001ACAA0 *) throw();
}

struct Handle_001ACAA0 {
    u8 pad[0x18];
    ~Handle_001ACAA0() { Ipicture_destruct(this); }
};

struct enemy_MonkeyRobotDisplay {
    Handle_001ACAA0 handles[2];
    ~enemy_MonkeyRobotDisplay();
};

enemy_MonkeyRobotDisplay::~enemy_MonkeyRobotDisplay()
{
    enemy_MonkeyRobotDisplay_close(this);
}
