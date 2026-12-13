#pragma interface

extern "C" void _ZdlPv(void *);
extern "C" void func_00381724(void *);

struct C_006B6A30 {
    virtual void slot_0();
    virtual void slot_4();
    virtual void slot_8();
    virtual ~C_006B6A30();

    unsigned char reserved_4[0x4];
    void *field_8;
};

C_006B6A30::~C_006B6A30() {
    _ZdlPv(field_8);
    func_00381724(this);
}
