#pragma interface

extern "C" void func_0020D160(void *);
extern "C" void func_0017CD94(void *);
extern "C" void EntityHandle_destruct(void *);

struct C_006A6A68 {
    virtual ~C_006A6A68();

    unsigned char reserved_4[0x15C];
    unsigned char member_160;
    unsigned char reserved_161[0x7];
    unsigned char member_168;
    unsigned char reserved_169[0x10F];
    unsigned char member_278;
    unsigned char reserved_279[0x57];
    unsigned char member_2D0;
    unsigned char reserved_2D1[0x5F7];
    unsigned char member_8C8;
};

C_006A6A68::~C_006A6A68() {
    func_0020D160(&member_8C8);
    func_0017CD94(&member_2D0);
    func_0017CD94(&member_278);
    EntityHandle_destruct(&member_168);
    EntityHandle_destruct(&member_160);
}
