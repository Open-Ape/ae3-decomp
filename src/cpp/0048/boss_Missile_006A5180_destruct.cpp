#pragma interface

extern "C" void Entity_kill(void *);
extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_Missile_006A5180 {
    virtual ~boss_Missile_006A5180();

    unsigned char reserved_4[0x25C];
    unsigned char member_260;
    unsigned char reserved_261[0xDF];
    unsigned char member_340;
    unsigned char reserved_341[0x7F];
    unsigned char member_3C0;
    unsigned char reserved_3C1[0x7F];
    unsigned char member_440;
};

boss_Missile_006A5180::~boss_Missile_006A5180() {
    Entity_kill(this);
    func_0010D608(&member_440);
    func_0010D608(&member_3C0);
    func_0010D608(&member_340);
    func_0010CE28(&member_260);
    boss_bossBase_destruct_base(this);
}
