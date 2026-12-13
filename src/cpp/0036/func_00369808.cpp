#pragma interface

extern "C" void _ZdlPv(void *);
extern "C" void func_001EF33C(void *);

struct C_006B3F50 {
    virtual ~C_006B3F50();

    unsigned char reserved_4[0x10];
    void *field_14;
};

C_006B3F50::~C_006B3F50() {
    _ZdlPv(field_14);
    func_001EF33C(this);
}
