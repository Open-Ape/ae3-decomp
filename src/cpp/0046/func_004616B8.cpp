#pragma interface

extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A4308 {
    virtual ~C_006A4308();

    unsigned char reserved_4[0x13C];
    unsigned char member_140;
    unsigned char reserved_141[0xDF];
    unsigned char member_220;
    unsigned char reserved_221[0xDF];
    unsigned char member_300;
    unsigned char reserved_301[0xDF];
    unsigned char member_3E0;
};

C_006A4308::~C_006A4308() {
    func_0010CE28(&member_3E0);
    func_0010CE28(&member_300);
    func_0010CE28(&member_220);
    func_0010CE28(&member_140);
    func_00103CE8(this);
}
