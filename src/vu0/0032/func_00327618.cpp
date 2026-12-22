/* matching device: enable VU0 for the direction vector. */
#include "link_chain.h"

extern "C" void func_00327618(State *self)
{
    if (func_00350970() == 1) {
        {
            const Link links[] = {
                { "l1", -1, 1.0f, 1.0f, 1.0f, 0.0f, 0 },
                { "l2", 0, 0.3f, 1.0f, 1.1f, 0.0f, 0 },
                { "l3", 1, 0.2f, 0.9f, 1.1f, 0.0f, 0 },
                { "l4", 2, 0.11f, 0.8f, 1.2f, 0.0f, 0 },
                { "l5", 1, 0.22f, 0.9f, 1.1f, 0.0f, 0 },
                { "l6", 4, 0.15f, 0.8f, 1.2f, 0.0f, 0 },
                { "l7", -1, 1.0f, 1.0f, 1.0f, 0.0f, 0 },
                { "l8", 6, 0.3f, 1.0f, 1.1f, 0.0f, 0 },
                { "l9", 7, 0.3f, 0.9f, 1.1f, 0.0f, 0 },
                { "l10", 8, 0.15f, 0.8f, 1.2f, 0.0f, 0 },
                { "l11", 7, 0.2f, 0.9f, 1.1f, 0.0f, 0 },
                { "l12", 10, 0.12f, 0.8f, 1.2f, 0.0f, 0 },
            };
            void *chains = self->actor->slot->chains;
            func_0033BC38(chains, 0, MakeChain(12, links, "jnt_hair_", "jnt_head", Pack(0.0f, -3.0f, 0.0f, 0.0f),
                                               UnitY(), 1.39626324f, 0.0f), 0);
        }
        {
            const Link links[] = {
                { "lb1", -1, 0.5f, 1.0f, 1.0f, 0.0f, 0 },
                { "lb2", 0, 0.3f, 1.0f, 1.0f, 0.0f, 0 },
                { "lb3", 1, 0.25f, 1.0f, 1.0f, 0.0f, 0 },
                { "lb4", 2, 0.15f, 1.0f, 1.0f, 0.0f, 0 },
                { "lt1", -1, 1.0f, 1.0f, 1.0f, 0.0f, 0 },
                { "lt2", 4, 0.2f, 0.9f, 1.2f, 0.0f, 0 },
                { "rb1", -1, 0.5f, 1.0f, 1.0f, 0.0f, 0 },
                { "rb2", 6, 0.4f, 1.0f, 1.0f, 0.0f, 0 },
                { "rb3", 7, 0.3f, 1.0f, 1.0f, 0.0f, 0 },
                { "rb4", 8, 0.15f, 1.0f, 1.0f, 0.0f, 0 },
                { "rt1", -1, 1.0f, 1.0f, 1.0f, 0.0f, 0 },
                { "rt2", 10, 0.3f, 0.9f, 1.2f, 0.0f, 0 },
            };
            void *chains = self->actor->slot->chains;
            func_0033BC38(chains, 1, MakeChain(12, links, "jnt_ribon_", "jnt_head", Pack(0.0f, 3.0f, 0.0f, 0.0f),
                                               UnitY(), 2.79252648f, 0.0f), 0);
        }
    }
}
