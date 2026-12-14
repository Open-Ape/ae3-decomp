/* matching device: syscall asm with argument register pins */
#include "common.h"
#include "ee_kernel_traps.h"

void ResetEE(u32 flags) __asm__("func_004356D0");
void ResetEE(u32 flags)
{
    register u32 a0 __asm__("$4") = flags;
    VOID_TRAP(0x01, "r"(a0));
}

void KExit(int status) __asm__("func_00435700");
void KExit(int status)
{
    register int a0 __asm__("$4") = status;
    VOID_TRAP(0x04, "r"(a0));
}

void _LoadExecPS2(const char *filename, int argc, char **argv) __asm__("func_00435720");
void _LoadExecPS2(const char *filename, int argc, char **argv)
{
    register const char * a0 __asm__("$4") = filename;
    register int a1 __asm__("$5") = argc;
    register char ** a2 __asm__("$6") = argv;
    VOID_TRAP(0x06, "r"(a0), "r"(a1), "r"(a2));
}

int _ExecPS2(void *entry, void *gp, int argc, char **argv) __asm__("func_00435730");
int _ExecPS2(void *entry, void *gp, int argc, char **argv)
{
    register void * a0 __asm__("$4") = entry;
    register void * a1 __asm__("$5") = gp;
    register int a2 __asm__("$6") = argc;
    register char ** a3 __asm__("$7") = argv;
    TRAP(0x07, "r"(a0), "r"(a1), "r"(a2), "r"(a3));
}

void ExitThread(void) __asm__("func_00435910");
void ExitThread(void)
{
    VOID_TRAP(0x23);
}

void ExitDeleteThread(void) __asm__("func_00435920");
void ExitDeleteThread(void)
{
    VOID_TRAP(0x24);
}

void *SetupThread(void *gp, void *stack, int stackSize, void *args, void *root) __asm__("func_00435AA0");
void *SetupThread(void *gp, void *stack, int stackSize, void *args, void *root)
{
    register void * a0 __asm__("$4") = gp;
    register void * a1 __asm__("$5") = stack;
    register int a2 __asm__("$6") = stackSize;
    register void * a3 __asm__("$7") = args;
    register void * a4 __asm__("$8") = root;
    register int service __asm__("$3") = 0x3c;
    register void * result __asm__("$2");
    __asm__ volatile ("syscall" : "=r"(result), "+r"(service) : "r"(a0), "r"(a1), "r"(a2), "r"(a3), "r"(a4) : "memory");
    return result;
}

void SetupHeap(void *start, int size) __asm__("func_00435AB0");
void SetupHeap(void *start, int size)
{
    register void * a0 __asm__("$4") = start;
    register int a1 __asm__("$5") = size;
    VOID_TRAP(0x3d, "r"(a0), "r"(a1));
}

void *EndOfHeap(void) __asm__("func_00435AC0");
void *EndOfHeap(void)
{
    register int service __asm__("$3") = 0x3e;
    register void * result __asm__("$2");
    __asm__ volatile ("syscall" : "=r"(result), "+r"(service) :  : "memory");
    return result;
}

CALL1(ExpandScratchPad, func_00435C70, 0x59, u32, page)

void *GetEntryAddress(int number) __asm__("func_00435C90");
void *GetEntryAddress(int number)
{
    register int a0 __asm__("$4") = number;
    register int service __asm__("$3") = 0x5b;
    register void * result __asm__("$2");
    __asm__ volatile ("syscall" : "=r"(result), "+r"(service) : "r"(a0) : "memory");
    return result;
}

void SetSyscall(int number, void *handler) __asm__("func_00435E60");
void SetSyscall(int number, void *handler)
{
    register int a0 __asm__("$4") = number;
    register void * a1 __asm__("$5") = handler;
    VOID_TRAP(0x74, "r"(a0), "r"(a1));
}

void _ExecOSD(int argc, char **argv) __asm__("func_00435F00");
void _ExecOSD(int argc, char **argv)
{
    register int a0 __asm__("$4") = argc;
    register char ** a1 __asm__("$5") = argv;
    VOID_TRAP(0x7b, "r"(a0), "r"(a1));
}

CALL2(Deci2Call, func_00435F10, 0x7c, int, operation, u32 *, args)

void PSMode(void) __asm__("func_00435F20");
void PSMode(void)
{
    VOID_TRAP(0x7d);
}

CALL0(MachineType, func_00435F30, 0x7e)

CALL0(GetMemorySize, func_00435F40, 0x7f)

CALL0(_InitTLB, func_00435F50, 0x82)
