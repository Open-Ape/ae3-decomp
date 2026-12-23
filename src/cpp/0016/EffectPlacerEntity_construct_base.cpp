#include "game/entity.h"
typedef simd::Octaword Name;
extern "C" {
extern void *D_00649D60;
Name Octaword_fromText(const char *) throw();
void func_0027242C(void *, void *) throw();
}
struct C_006A5F38 {
    void *owner;
    virtual void key();
};
struct EffectPlacerEntity : Entity {
    EffectPlacerEntity();
    virtual void *query(u128 part);
    virtual ~EffectPlacerEntity() throw();
};

EffectPlacerEntity::EffectPlacerEntity() : Entity("EffectPlacer", 0x60, Octaword_fromText("EffectPlacer"), 5)
{
    C_006A5F38 v;
    v.owner = this;
    func_0027242C(D_00649D60, &v);
}
