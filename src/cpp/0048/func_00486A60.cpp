#pragma interface

extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A52D0 {
    virtual ~C_006A52D0();

    unsigned char reserved_4[0x13C];
    unsigned char member_140;
    unsigned char reserved_141[0xDF];
    unsigned char member_220;
    unsigned char reserved_221[0xDF];
    unsigned char member_300;
    unsigned char reserved_301[0xDF];
    unsigned char member_3E0;
    unsigned char reserved_3E1[0xDF];
    unsigned char member_4C0;
};

C_006A52D0::~C_006A52D0() {
    func_0010CE28(&member_4C0);
    func_0010CE28(&member_3E0);
    func_0010CE28(&member_300);
    func_0010CE28(&member_220);
    func_0010CE28(&member_140);
    func_00103CE8(this);
}
