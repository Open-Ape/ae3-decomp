#pragma interface

extern "C" void _ZdlPv(void *);
extern "C" void func_00324648(void *);

struct C_006B2A10 {
    virtual ~C_006B2A10();

    unsigned char reserved_4[0x38];
    void *field_3C;
};

C_006B2A10::~C_006B2A10() {
    _ZdlPv(field_3C);
    func_00324648(this);
}
