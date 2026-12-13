#pragma interface

extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A59B0 {
    virtual ~C_006A59B0();

    unsigned char reserved_4[0x2AC];
    unsigned char member_2B0;
    unsigned char reserved_2B1[0xDF];
    unsigned char member_390;
};

C_006A59B0::~C_006A59B0() {
    func_0010D608(&member_390);
    func_0010CE28(&member_2B0);
    func_00103CE8(this);
}
