#pragma interface

extern "C" void func_0010D608(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_GimmickManager {
    virtual ~boss_GimmickManager();

    unsigned char reserved_4[0x14C];
    unsigned char member_150;
    unsigned char reserved_151[0x7F];
    unsigned char member_1D0;
};

boss_GimmickManager::~boss_GimmickManager() {
    func_0010D608(&member_1D0);
    func_0010D608(&member_150);
    boss_bossBase_destruct_base(this);
}
