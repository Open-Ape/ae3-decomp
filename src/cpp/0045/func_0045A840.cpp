#pragma interface

extern "C" void _ZdlPv(void *);
extern "C" void func_00103CE8(void *);

struct C_006A4188 {
    virtual ~C_006A4188();

    unsigned char reserved_4[0x120];
    void *field_124;
};

C_006A4188::~C_006A4188() {
    _ZdlPv(field_124);
    func_00103CE8(this);
}
