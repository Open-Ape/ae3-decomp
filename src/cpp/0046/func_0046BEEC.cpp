#pragma interface

extern "C" void func_0020AF68(void *);
extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A48B0 {
    virtual ~C_006A48B0();

    unsigned char reserved_4[0x5CC];
    unsigned char member_5D0;
    unsigned char reserved_5D1[0xDF];
    unsigned char member_6B0;
    unsigned char reserved_6B1[0xDF];
    unsigned char member_790;
    unsigned char reserved_791[0xDF];
    unsigned char member_870;
};

C_006A48B0::~C_006A48B0() {
    func_0020AF68(this);
    func_0010CE28(&member_870);
    func_0010CE28(&member_790);
    func_0010CE28(&member_6B0);
    func_0010CE28(&member_5D0);
    func_00103CE8(this);
}
