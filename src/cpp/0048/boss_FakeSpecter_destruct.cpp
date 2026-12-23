#pragma interface

extern "C" void Entity_kill(void *);
extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_FakeSpecter {
    virtual ~boss_FakeSpecter();

    unsigned char reserved_4[0x13C];
    unsigned char member_140;
    unsigned char reserved_141[0xDF];
    unsigned char member_220;
    unsigned char reserved_221[0xDF];
    unsigned char member_300;
    unsigned char reserved_301[0xDF];
    unsigned char member_3E0;
    unsigned char reserved_3E1[0xDF];
    unsigned char member_4C0;
    unsigned char reserved_4C1[0x7F];
    unsigned char member_540;
    unsigned char reserved_541[0x7F];
    unsigned char member_5C0;
    unsigned char reserved_5C1[0x7F];
    unsigned char member_640;
    unsigned char reserved_641[0x7F];
    unsigned char member_6C0;
};

boss_FakeSpecter::~boss_FakeSpecter() {
    Entity_kill(this);
    func_0010D608(&member_6C0);
    func_0010D608(&member_640);
    func_0010D608(&member_5C0);
    func_0010D608(&member_540);
    func_0010D608(&member_4C0);
    func_0010CE28(&member_3E0);
    func_0010CE28(&member_300);
    func_0010CE28(&member_220);
    func_0010CE28(&member_140);
    boss_bossBase_destruct_base(this);
}
