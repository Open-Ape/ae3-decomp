#pragma interface

extern "C" void func_00103DD8(void *);
extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A48F8 {
    virtual ~C_006A48F8();

    unsigned char reserved_4[0x5FC];
    unsigned char member_600;
    unsigned char reserved_601[0xDF];
    unsigned char member_6E0;
};

C_006A48F8::~C_006A48F8() {
    func_00103DD8(this);
    func_0010D608(&member_6E0);
    func_0010CE28(&member_600);
    func_00103CE8(this);
}
