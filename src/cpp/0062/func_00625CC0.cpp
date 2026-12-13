#pragma interface

extern "C" void func_004154B0(void *);

struct C_006B7D10 {
    virtual ~C_006B7D10();

    unsigned char reserved_4[0x4];
    unsigned char member_8;
};

C_006B7D10::~C_006B7D10() {
    func_004154B0(&member_8);
}
