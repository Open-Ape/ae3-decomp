#pragma interface

extern "C" void func_00165220(void *);
extern "C" void func_00580FC4(void *);
extern "C" void func_00323730(void *);

struct C_006B1B98 {
    virtual ~C_006B1B98();

    unsigned char reserved_4[0x2C];
    unsigned char member_30;
    unsigned char reserved_31[0xB];
    unsigned char member_3C;
};

C_006B1B98::~C_006B1B98() {
    func_00165220(&member_3C);
    func_00580FC4(&member_30);
    func_00323730(this);
}
