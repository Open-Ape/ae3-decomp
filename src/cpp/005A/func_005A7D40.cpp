#pragma interface

extern char D_006B3520[];
extern "C" void func_003214CC(void *);
extern "C" void func_0033D0E0(void *);

struct C_006B34F0 {
    virtual ~C_006B34F0();

    unsigned char reserved_4[0x3C];
    void *field_40;
};

C_006B34F0::~C_006B34F0() {
    field_40 = D_006B3520;
    func_003214CC(&field_40);
    func_0033D0E0(this);
}
