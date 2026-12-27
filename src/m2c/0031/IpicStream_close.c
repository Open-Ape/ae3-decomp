#include "common.h"
#include "m2c_macros.h"
void ipuQueue_run();
u8 FileSystem_wait();
u8 FileSystem_close();
u8 FileSystem_release();
s32 ipicStream_countOpenJobs();
void ipicStream_releaseJobs();
void IpicStream_freeBuffer();
void MovieSystem_closeIpuQueue();
void MemoryManager_free(void *);
void FileSystem_construct();
extern s8 theFileSystemExists;
extern s8 theFileSystem;

/* Ends a film of single pictures: waits for everything that still runs, then frees its memory and closes the file. */
s32 IpicStream_close(void *arg0) {
    void *temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 var_v0;
    s8 *var_s1;
    void *var_s0;
    void *var_s2;

    var_v0 = 0;
    var_s0 = arg0;
    if (M2C_FIELD(arg0, s32 *, 8) != 0) {
        M2C_FIELD(arg0, s8 *, 0x63) = 0;

        if (M2C_FIELD(arg0, s32 *, 0x4C) != 0) {
            ipuQueue_run();
            do {
            } while (ipicStream_countOpenJobs(M2C_FIELD(var_s0, s32 *, 0x44), M2C_FIELD(var_s0, s32 *, 0x4C)) != 0);
            ipicStream_releaseJobs(M2C_FIELD(var_s0, s32 *, 0x44), M2C_FIELD(var_s0, s32 *, 0x4C));
            do {
            } while (ipicStream_countOpenJobs(M2C_FIELD(var_s0, s32 *, 0x48), M2C_FIELD(var_s0, s32 *, 0x4C)) != 0);
            ipicStream_releaseJobs(M2C_FIELD(var_s0, s32 *, 0x48), M2C_FIELD(var_s0, s32 *, 0x4C));

        }
        if (theFileSystemExists == 0) {
            FileSystem_construct(&theFileSystem);
            theFileSystemExists = 1;
        }
        temp_a1 = M2C_FIELD(var_s0, s32 *, 0x10);
        var_s1 = &theFileSystem;
        if (temp_a1 >= 0) {
            FileSystem_wait(var_s1, temp_a1, 1, 0);
            FileSystem_release(var_s1, M2C_FIELD(var_s0, s32 *, 0x10));
        }
        temp_a1_2 = M2C_FIELD(var_s0, s32 *, 0xC);
        var_s2 = var_s0 + 0xC;
        if (temp_a1_2 >= 0) {
            FileSystem_wait(var_s1, temp_a1_2, 1, 0);
            FileSystem_release(var_s1, M2C_FIELD(var_s0, s32 *, 0xC));
        }
        IpicStream_freeBuffer(var_s0);
        temp_a0 = M2C_FIELD(var_s0, void **, 0x18);
        if (temp_a0 != 0) {
            MemoryManager_free(temp_a0);
            M2C_FIELD(var_s0, void **, 0x18) = NULL;
        }
        temp_a2 = M2C_FIELD(var_s0, s32 *, 0x14);
        if (temp_a2 >= 0) {
            FileSystem_close(var_s1, var_s2, temp_a2);
            FileSystem_wait(var_s1, M2C_FIELD(var_s0, s32 *, 0xC), 1, 0);
            FileSystem_release(var_s1, M2C_FIELD(var_s0, s32 *, 0xC));
            M2C_FIELD(var_s0, s32 *, 0x14) = -1;
        }
        M2C_FIELD(var_s0, s32 *, 8) = 0;
        MovieSystem_closeIpuQueue();
        var_v0 = 1;
    }
    return var_v0;
}
