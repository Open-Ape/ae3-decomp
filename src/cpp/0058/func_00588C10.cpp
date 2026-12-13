#pragma interface

extern "C" void func_00352A6C(void *);
extern "C" void func_00580FC4(void *);
extern "C" void func_00323730(void *);

struct C_006B2018 {
    virtual ~C_006B2018();

    unsigned char reserved_4[0x2C];
    unsigned char member_30;
    unsigned char reserved_31[0x3];
    unsigned char member_34;
};

C_006B2018::~C_006B2018() {
    func_00352A6C(&member_34);
    func_00580FC4(&member_30);
    func_00323730(this);
}
