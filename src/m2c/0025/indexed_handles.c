typedef struct { int key, pad, ids[32]; void *objects[32]; } Entries;
typedef struct { int data[4]; } Handle;
void *func_00252E1C(void);
void *func_00252CD8(void *, int, int);
void func_0026E704(Handle *, void *);
int func_0026EA10(Handle *, int);
int func_0026EA2C(Handle *, int);
int func_0026EA48(Handle *, int);
void func_0026EA7C(Handle *);
void func_00275C90(void *);
void _ZdlPv(void *);
void func_0026E7D8(Handle *);

void func_0025DF0C(Entries *self, int index)
{
    int *ids = self->ids;
    int *id = (int *)(index * sizeof(int) + (unsigned)ids);
    if (*id != -1) {
        void *manager = func_00252E1C();
        Handle handle;
        void **object = (void **)((unsigned)id + sizeof(self->ids));
        func_0026E704(&handle, func_00252CD8(manager, self->key, *id));
        func_0026EA7C(&handle);
        if (*object) {
            void *ptr = *object;
            func_00275C90(ptr);
            _ZdlPv(ptr);
            *object = 0;
        }
        func_0026E7D8(&handle);
    }
}

int func_0025DFA0(Entries *self, int index)
{
    int *ids = self->ids;
    int *id = (int *)(index * sizeof(int) + (unsigned)ids);
    if (*id != -1) {
        void *manager = func_00252E1C();
        if (func_00252CD8(manager, self->key, *id)) {
            Handle handle;
            int result;
            func_0026E704(&handle, func_00252CD8(manager, self->key, *id));
            result = func_0026EA10(&handle, 0);
            func_0026E7D8(&handle);
            return result;
        }
    }
    return 0;
}

int func_0025E048(Entries *self, int index)
{
    int *ids = self->ids;
    int *id = (int *)(index * sizeof(int) + (unsigned)ids);
    if (*id != -1) {
        void *manager = func_00252E1C();
        if (func_00252CD8(manager, self->key, *id)) {
            Handle handle;
            int result;
            func_0026E704(&handle, func_00252CD8(manager, self->key, *id));
            result = func_0026EA2C(&handle, 0);
            func_0026E7D8(&handle);
            return result;
        }
    }
    return 0;
}

int func_0025E0F0(Entries *self, int index)
{
    int *ids = self->ids;
    int *id = (int *)(index * sizeof(int) + (unsigned)ids);
    if (*id != -1) {
        void *manager = func_00252E1C();
        if (func_00252CD8(manager, self->key, *id)) {
            Handle handle;
            int result;
            func_0026E704(&handle, func_00252CD8(manager, self->key, *id));
            result = func_0026EA48(&handle, 0);
            func_0026E7D8(&handle);
            return result;
        }
    }
    return 0;
}
