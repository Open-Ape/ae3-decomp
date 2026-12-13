#pragma interface

extern "C" void func_00352A6C(void *);
extern "C" void func_0058DE6C(void *);
extern "C" void func_00580FC4(void *);
extern "C" void func_00323730(void *);

struct C_006B2560 {
    virtual ~C_006B2560();

    unsigned char reserved_4[0x2C];
    unsigned char member_30;
    unsigned char reserved_31[0x4F];
    unsigned char member_80;
    unsigned char reserved_81[0xF];
    unsigned char member_90;
};

C_006B2560::~C_006B2560() {
    func_00352A6C(&member_90);
    func_0058DE6C(&member_80);
    func_00580FC4(&member_30);
    func_00323730(this);
}
