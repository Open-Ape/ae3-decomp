typedef struct Entry Entry;
typedef struct Table Table;
typedef struct Key Key;

extern Table *D_00647A5C;
Entry *EntityTable_find(Table *, const Key *);

/* Object of the stage with the given name, or 0; the common way to reach another object. */
Entry *entities_find(const Key *key)
{
    return EntityTable_find(D_00647A5C, key);
}
