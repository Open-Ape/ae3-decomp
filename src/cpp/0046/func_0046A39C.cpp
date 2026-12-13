#pragma interface

extern "C" void func_0010D608(void *);
extern "C" void func_00103CE8(void *);

struct C_006A4668 {
    virtual ~C_006A4668();

    unsigned char reserved_4[0x14C];
    unsigned char member_150;
    unsigned char reserved_151[0x7F];
    unsigned char member_1D0;
};

C_006A4668::~C_006A4668() {
    func_0010D608(&member_1D0);
    func_0010D608(&member_150);
    func_00103CE8(this);
}
