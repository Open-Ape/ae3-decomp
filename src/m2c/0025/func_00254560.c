extern void func_00253C88(char *);
void func_00254560(char **object, int value) {
    char *state = *object;
    state[0xF8] = value;
    func_00253C88(state);
}
