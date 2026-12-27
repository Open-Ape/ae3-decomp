/* The adjacent entry at 0x0041C880 also initializes these two file-wrapper fields. */
void std_basic_file_char_construct_base(void *wrapper)
{
    *(int *)wrapper = 0;
    ((signed char *)wrapper)[4] = 0;
}
