#pragma interface

extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_Missile_006A5320 {
    virtual ~boss_Missile_006A5320();

    unsigned char reserved_4[0x25C];
    unsigned char member_260;
    unsigned char reserved_261[0xDF];
    unsigned char member_340;
    unsigned char reserved_341[0xDF];
    unsigned char member_420;
};

boss_Missile_006A5320::~boss_Missile_006A5320() {
    func_0010D608(&member_420);
    func_0010CE28(&member_340);
    func_0010CE28(&member_260);
    boss_bossBase_destruct_base(this);
}
