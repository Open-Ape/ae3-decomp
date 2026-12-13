#pragma interface

extern "C" void func_0010CE28(void *);
extern "C" void func_0010D608(void *);
extern "C" void func_00103CE8(void *);

struct C_006A55B8 {
    virtual ~C_006A55B8();

    unsigned char reserved_4[0x14C];
    unsigned char member_150;
    unsigned char reserved_151[0x7F];
    unsigned char member_1D0;
    unsigned char reserved_1D1[0x7F];
    unsigned char member_250;
};

C_006A55B8::~C_006A55B8() {
    func_0010CE28(&member_250);
    func_0010D608(&member_1D0);
    func_0010D608(&member_150);
    func_00103CE8(this);
}
