int *func_0050BDDC(void *, const void *);

int func_002533BC(void **p, const void *key, int i)
{
    int index = *func_0050BDDC(*p, key);
    char **table = *(char ***)((char *)*p + 20);
    return *(int *)(*(char **)(table[index] + 4) + 12 * i + 40);
}
