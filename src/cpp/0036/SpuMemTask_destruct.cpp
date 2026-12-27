#pragma interface

extern "C" void _ZdlPv(void *);
extern "C" void CTask_destruct_base(void *);

struct SpuMemTask {
    virtual ~SpuMemTask();

    unsigned char reserved_4[0x10];
    void *field_14;
};

SpuMemTask::~SpuMemTask() {
    _ZdlPv(field_14);
    CTask_destruct_base(this);
}
