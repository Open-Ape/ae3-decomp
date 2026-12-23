#pragma interface

extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void func_0023F9A0(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_Weak {
    virtual ~boss_Weak();

    unsigned char reserved_4[0x12C];
    unsigned char member_130;
    unsigned char reserved_131[0x5F];
    unsigned char member_190;
    unsigned char reserved_191[0xDF];
    unsigned char member_270;
    unsigned char reserved_271[0xDF];
    unsigned char member_350;
};

boss_Weak::~boss_Weak() {
    func_0010D608(&member_350);
    func_0010CE28(&member_270);
    func_0010CE28(&member_190);
    func_0023F9A0(&member_130);
    boss_bossBase_destruct_base(this);
}
