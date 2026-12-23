#pragma interface

extern "C" void func_00103DD8(void *);
extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_ThrowObject_006A4900 {
    virtual ~boss_ThrowObject_006A4900();

    unsigned char reserved_4[0x5FC];
    unsigned char member_600;
    unsigned char reserved_601[0xDF];
    unsigned char member_6E0;
};

boss_ThrowObject_006A4900::~boss_ThrowObject_006A4900() {
    func_00103DD8(this);
    func_0010D608(&member_6E0);
    func_0010CE28(&member_600);
    boss_bossBase_destruct_base(this);
}
