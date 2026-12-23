void TerminateLibrary(void);
void _Exit(int);

void Exit(int a0)
{
    TerminateLibrary();
    _Exit(a0);
}
