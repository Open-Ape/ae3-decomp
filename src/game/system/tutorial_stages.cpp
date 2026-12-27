/*
 * Which gadget or costume a tutorial is about. Each has a stage of its own where the player tries it out: "tg_..." for the gadgets,
 * "tb_..." for the costumes. PlayerStatus_equipForTutorial (the state of the player for such a stage) and StageLeaving_nextField (the change of the stage)
 * ask for the number that belongs to the name of the stage.
 */
#include "game/system/tutorial_stages.h"
#include "name_compare.h"

struct NamedNumber {
    const char *name;           /* 0 at the end of the list */
    s32 number;
};

extern "C" {
/* "tg_ami" 2, "tg_bou" 1, "tg_rad" 3, "tg_dsh" 4, "tg_oyo" 2, "tg_pac" 5, "tg_yon" 6, "tg_ton" 7 */
extern NamedNumber gadget_tutorialStages[];
/* "tb_kni" 1 knight, "tb_cow" 2 cowboy, "tb_nin" 3 ninja, "tb_ara" 4 genie, "tb_kun" 5 kung fu fighter,
 * "tb_hro" 6 hero, "tb_saru" 7 monkey */
extern NamedNumber costume_tutorialStages[];

void Octaword_fromText(simd::Octaword *out, const char *text);
}

static inline bool sameText(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

static inline s32 find(const simd::Octaword *wanted, const NamedNumber *entry)
{
    for (; entry->name; entry++) {
        simd::Octaword name;
        Octaword_fromText(&name, entry->name);
        if (sameText(*wanted, name))
            return entry->number;
    }
    return 0;
}

extern "C" s32 AreaInfo_getTutorialGadget(const simd::Octaword *name)
{
    return find(name, gadget_tutorialStages);
}

extern "C" s32 AreaInfo_getTutorialCostume(const simd::Octaword *name)
{
    return find(name, costume_tutorialStages);
}
