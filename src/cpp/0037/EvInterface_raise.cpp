#include "common.h"
#include "m2c_macros.h"

typedef struct { u128 lo, hi; } Key;
struct _Rb_tree;
struct iterator {
    s32 node;
    iterator() {}
    iterator(const iterator &other) : node(other.node) {}
};

extern "C" {

void EvInterface_checkEventName(void *, void *);
iterator tree_find_EventFlagList(_Rb_tree *, const void *);
void *EventFlagList_raiseAll(s32);
s32 *map_get_EventFlagList(s32 *, void *);
void allocator_destruct_base_Char(void *);
void allocator_destruct_Char(void *);
void string_Rep_M_dispose(s32, void *);
void string_constructWithCString(void *, void *, void *);

/* Reports an event such as "onDamage" to all script orders that wait for it, forgets them and gives back how many they
 * were. */
void *EvInterface_raise(void *arg0, void *arg1) {
    u8 sp[0x40] __attribute__((aligned(16)));
    void *var_s1;
    s32 *temp_t7;
    void *var_s2;
    s32 temp_t6;
    void *var_s0;
    void *var_v0;

    var_s0 = arg0;
    var_s1 = (sp + 0x30);
    var_s2 = (sp + 0x20);
    *(Key *)sp = *(const Key *)arg1;
    EvInterface_checkEventName(arg0, sp);
    {
        /* matching device: keep the a2 argument live during call setup. */
        __typeof__(var_s1) arg = var_s1;
        __asm__("" : "+r"(arg));
        string_constructWithCString(var_s2, sp, arg);
    }
    iterator found = tree_find_EventFlagList(M2C_FIELD(var_s0, _Rb_tree **, 4), var_s2);
    temp_t7 = M2C_FIELD(var_s0, s32 **, 4);
    temp_t6 = *temp_t7;
    iterator end;
    end.node = temp_t6;
    if (found.node != temp_t6) {
        var_s0 = EventFlagList_raiseAll(*map_get_EventFlagList(temp_t7, var_s2));
        string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x20) - 0xC, var_s1);
        allocator_destruct_Char(var_s1);
        allocator_destruct_base_Char(var_s2);
        var_v0 = var_s0;
    } else {
        string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x20) - 0xC, var_s1);
        allocator_destruct_Char(var_s1);
        allocator_destruct_base_Char(var_s2);
        var_v0 = NULL;
    }
    return var_v0;
}

}
