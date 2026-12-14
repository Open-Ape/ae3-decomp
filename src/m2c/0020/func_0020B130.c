typedef struct Entry Entry;
typedef struct Table Table;
typedef struct Key Key;

extern Table *D_00647A5C;
Entry *func_004DD340(Table *, const Key *);

Entry *func_0020B130(const Key *key)
{
    return func_004DD340(D_00647A5C, key);
}
