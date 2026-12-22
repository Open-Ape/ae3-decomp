/* matching device: enable VU0 for the direction vector. */
#include "link_chain.h"

extern "C" void func_003294B4(State *self)
{
    if (!func_00350970()) {
        const Link links[] = {
            { "1", -1, 1.0f, 1.0f, 1.0f, 0.0f, 0 },
            { "2", 0, 0.4f, 1.0f, 1.0f, 0.0f, 0 },
            { "3", 1, 0.3f, 0.9f, 1.1f, 0.0f, 0 },
            { "4", 2, 0.2f, 0.8f, 1.2f, 0.0f, 0 },
        };
        void *chains = self->actor->slot->chains;
        func_0033BC38(chains, 0, MakeChain(4, links, "jnt_braid", "jnt_neck", Pack(0.0f, 4.0f, 4.0f, 0.0f),
                                           UnitY(), 2.61799335f, 0.0f), 0);
    } else {
        const Link links[] = {
            { "l1", -1, 1.0f, 1.0f, 1.0f, 0.0f, 0 },
            { "l2", 0, 0.3f, 1.0f, 1.0f, 0.0f, 0 },
            { "l3", 1, 0.1f, 0.9f, 1.1f, 0.0f, 0 },
            { "l4", 0, 0.4f, 0.9f, 1.1f, 0.0f, 0 },
            { "l5", 3, 0.1f, 0.9f, 1.1f, 0.0f, 0 },
            { "r1", -1, 1.0f, 1.0f, 1.0f, 0.0f, 0 },
            { "r2", 5, 0.5f, 1.0f, 1.0f, 0.0f, 0 },
            { "r3", 6, 0.1f, 0.9f, 1.1f, 0.0f, 0 },
            { "r4", 5, 0.3f, 0.9f, 1.1f, 0.0f, 0 },
            { "r5", 8, 0.1f, 0.9f, 1.1f, 0.0f, 0 },
        };
        void *chains = self->actor->slot->chains;
        func_0033BC38(chains, 0, MakeChain(10, links, "jnt_ribon_", "jnt_neck", Pack(0.0f, 4.0f, 4.0f, 0.0f),
                                           UnitY(), 2.61799335f, 0.0f), 0);
    }
}
