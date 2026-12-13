#pragma interface

extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A4C00 {
    virtual ~C_006A4C00();

    unsigned char reserved_4[0x15C];
    unsigned char member_160;
    unsigned char reserved_161[0xDF];
    unsigned char member_240;
    unsigned char reserved_241[0xDF];
    unsigned char member_320;
};

C_006A4C00::~C_006A4C00() {
    func_0010CE28(&member_320);
    func_0010CE28(&member_240);
    func_0010CE28(&member_160);
    func_00103CE8(this);
}
