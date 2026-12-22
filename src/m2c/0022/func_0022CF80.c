/* Destructor body: installs the class tables, releases the part at +0x60 and falls back to the base table.
   func_0022CFCC is a second copy of the same code. */
extern char D_006AE5F0[];
extern char D_006A8A68[];
extern char D_006A2E98[];
void func_004EFC50(void *);

void func_0022CF80(char *p) {
    *(void **)(p + 0) = D_006AE5F0;
    *(void **)(p + 0xD4) = D_006A8A68;
    func_004EFC50(p + 0x60);
    *(void **)(p + 0) = D_006A2E98;
}
