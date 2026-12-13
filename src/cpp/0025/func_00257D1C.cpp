#pragma interface

extern "C" void func_002580AC(void *);
extern "C" void func_0038C7A0(void *);
extern "C" void func_00256CF8(void *);

struct C_006AF3C8 {
    virtual ~C_006AF3C8();

    unsigned char reserved_4[0x2C];
    unsigned char member_30;
};

C_006AF3C8::~C_006AF3C8() {
    func_002580AC(this);
    func_0038C7A0(&member_30);
    func_00256CF8(this);
}
