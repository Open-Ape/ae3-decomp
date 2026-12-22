/* Joint chains of a character: six muffler links while func_00350970 is zero, otherwise twelve sash (obi) links.
   matching device: enable VU0 for the direction vector. */
#include "link_chain.h"

/* Link with its last two fields typed: the joint whose body the link must stay clear of, and that body's radius.
   Field meanings are inferred from the values. */
struct BodyLink {
    const char *name;
    s32 parent;
    f32 length, first, second;
    const char *body;
    f32 radius;
};

extern "C" void func_00330AE8(State *, s32);

extern "C" void func_0032D424(State *self)
{
    if (func_00350970() == 0) {
        const BodyLink links[] = {
            { "1", -1, 1.0f, 0.95f, 1.0f, NULL, 0.0f },
            { "2", 0, 0.3f, 0.85f, 1.0f, NULL, 0.0f },
            { "3", 1, 0.2f, 0.8f, 1.05f, NULL, 0.0f },
            { "4", 2, 0.15f, 0.925f, 1.05f, NULL, 0.0f },
            { "5", 3, 0.1f, 0.95f, 1.1f, NULL, 0.0f },
            { "6", 4, 0.07f, 0.0f, 0.0f, NULL, 0.0f },
        };
        void *chains = self->actor->slot->chains;
        func_0033BC38(chains, 0, MakeChain(6, (const Link *)links, "jnt_muffler", "jnt_spin1",
                                           Pack(0.0f, 3.0f, 6.0f, 0.0f), UnitY(), 0.3490658f, 0.4f), 0);
    } else {
        const BodyLink links[] = {
            { "L11", -1, 1.0f, 1.0f, 1.0f, NULL, 0.0f },
            { "L12", 0, 0.3f, 1.0f, 1.0f, NULL, 0.0f },
            { "L13", 1, 0.25f, 0.9f, 1.1f, NULL, 0.0f },
            { "L14", 2, 0.2f, 0.9f, 1.1f, NULL, 0.0f },
            { "L0", -1, 1.0f, 1.0f, 1.0f, NULL, 0.0f },
            { "L1", 4, 0.5f, 0.9f, 1.2f, NULL, 0.0f },
            { "R11", -1, 1.0f, 1.0f, 1.0f, NULL, 0.0f },
            { "R12", 6, 0.35f, 1.0f, 1.0f, NULL, 0.0f },
            { "R13", 7, 0.2f, 0.9f, 1.1f, NULL, 0.0f },
            { "R14", 8, 0.15f, 0.9f, 1.1f, NULL, 0.0f },
            { "R0", -1, 1.0f, 1.0f, 1.0f, NULL, 0.0f },
            { "R1", 10, 0.6f, 0.9f, 1.2f, NULL, 0.0f },
        };
        void *chains = self->actor->slot->chains;
        func_0033BC38(chains, 0, MakeChain(12, (const Link *)links, "jnt_obi", "jnt_spin1",
                                           Pack(0.0f, -3.0f, 1.0f, 0.0f), UnitY(), 2.0943947f, 0.0f), 0);
        func_00330AE8(self, 1);
    }
}
