/* matching device: -fno-strict-aliasing for instruction scheduling and register allocation. */
#include "game/entity/boss_Manager.h"

typedef unsigned int size_t;
void *operator new(size_t);

struct Name {
    u128 a, b;
    Name(const Name &o) { a = o.a; b = o.b; }
};
struct boss_Manager_006A2ED0 : boss_Manager {
    void *boss;     /* boss_Blue2 */

    boss_Manager_006A2ED0();
};

extern "C" {
extern void *boss_Manager_006A2ED0_vtable;
extern const Name D_006B82C0;
extern char D_006B82E0[];
extern u8 D_0072DBDC;
extern u8 D_0062FBA0[];
void boss_Manager_construct_base(boss_Manager *, void *) throw();
void func_0010FEDC(void) throw();
void func_00364890(Name) throw();
void func_0010DB50(const char *) throw();
void func_00442374(void *) throw();
void boss_EnemyManager_006A3100_construct(void *) throw();
void func_0010DB3C(void *, s32) throw();
}

extern "C" boss_Manager_006A2ED0 *boss_Manager_006A2ED0_create(void *arg)
{
    boss_Manager_006A2ED0 *a = (boss_Manager_006A2ED0 *)operator new(sizeof(boss_Manager_006A2ED0));
    boss_Manager_construct_base(a, arg);
    *(void **)a = &boss_Manager_006A2ED0_vtable;
    func_0010FEDC();
    D_0072DBDC = 1;
    func_00364890(D_006B82C0);
    func_0010DB50(D_006B82E0);
#ifdef VERSION_SCPS_15096
    void *x = operator new(0x2170);
#else
    void *x = operator new(0x21A0);
#endif
    func_00442374(x);
    a->boss = x;
    boss_EnemyManager_006A3100_construct(operator new(0x270));
    func_0010DB3C(D_0062FBA0, 15);
    return a;
}
