/* Destructor body: installs the class tables, releases the part at +0x60 and falls back to the base table.
   StrDemoLauncherEntity_destruct is a second copy of the same code. */
extern char StrDemoLauncherEntity_vtable[];
extern char D_006A8A68[];
extern char Entity_vtable[];
void func_004EFC50(void *);

void StrDemoLauncherEntity_destruct_base(char *p) {
    *(void **)(p + 0) = StrDemoLauncherEntity_vtable;
    *(void **)(p + 0xD4) = D_006A8A68;
    func_004EFC50(p + 0x60);
    *(void **)(p + 0) = Entity_vtable;
}
