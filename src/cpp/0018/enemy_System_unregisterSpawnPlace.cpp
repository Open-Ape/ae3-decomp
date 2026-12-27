#include "common.h"

struct Name {
    u128 a, b;
    void Set(const Name &o) { *this = o; }
};
struct E { Name name; s32 id; u8 pad2[0xC]; };
struct G { u8 pad[0x420]; E e[64]; s32 count; };
extern "C" {
extern G D_0063DD10;
Name Octaword_fromText(const char *) throw();
}

/* Removes the matching placement record from the spawn registry when its spawn state is destroyed. */
extern "C" void enemy_System_unregisterSpawnPlace(s32 id) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (D_0063DD10.e[i].id == id) {
            D_0063DD10.e[i].id = 0;
            D_0063DD10.e[i].name.Set(Octaword_fromText(0));
            D_0063DD10.count--;
            return;
        }
    }
}
