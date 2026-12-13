#pragma interface

extern "C" void func_0020AF68(void *);
extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A50C0 {
    virtual ~C_006A50C0();

    unsigned char reserved_4[0x1BC];
    unsigned char member_1C0;
    unsigned char reserved_1C1[0xDF];
    unsigned char member_2A0;
    unsigned char reserved_2A1[0xDF];
    unsigned char member_380;
    unsigned char reserved_381[0xDF];
    unsigned char member_460;
};

C_006A50C0::~C_006A50C0() {
    func_0020AF68(this);
    func_0010CE28(&member_460);
    func_0010CE28(&member_380);
    func_0010CE28(&member_2A0);
    func_0010CE28(&member_1C0);
    func_00103CE8(this);
}
