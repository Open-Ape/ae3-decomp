// func_005853C4: clears the list at +0x38, releases the object at +0x6C, then calls the pointer-to-member at +0x30.
struct X;
typedef int (X::*Fn)();
struct X {
    char pad0[0x30];
    Fn fn;
    char list[0x34];
    void *obj;
};
extern "C" void func_00353704(void *list);
extern "C" void func_002BFCC4(void *obj);
extern "C" int func_005853C4(X *self)
{
    func_00353704(self->list);
    if (self->obj != 0)
        func_002BFCC4(self->obj);

    return (self->*self->fn)();
}
