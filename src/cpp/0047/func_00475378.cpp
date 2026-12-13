#pragma interface

extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A4C48 {
    virtual ~C_006A4C48();

    unsigned char reserved_4[0x13C];
    unsigned char member_140;
    unsigned char reserved_141[0xDF];
    unsigned char member_220;
};

C_006A4C48::~C_006A4C48() {
    func_0010CE28(&member_220);
    func_0010CE28(&member_140);
    func_00103CE8(this);
}
