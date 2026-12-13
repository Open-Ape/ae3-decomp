#pragma interface

extern "C" void func_002578F0(void *);
extern "C" void func_0038C18C(void *);
extern "C" void func_00256CF8(void *);

struct C_006AF3D8 {
    virtual ~C_006AF3D8();

    unsigned char reserved_4[0x2C];
    unsigned char member_30;
};

C_006AF3D8::~C_006AF3D8() {
    func_002578F0(this);
    func_0038C18C(&member_30);
    func_00256CF8(this);
}
