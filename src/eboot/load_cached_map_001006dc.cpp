/* HSTMATCH module=EBOOT.BIN start=0x001006dc end=0x00100a1c symbol=FUN_001006dc lang=c++ helpers=FUN_001006b0@0x001006b0-0x001006dc */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Map { void *data; unsigned size, capacity; };
struct FileOwner { char pad[0x54]; Map *map; unsigned char owned; };
extern "C" {
    extern char DAT_002d8a28[], DAT_002d8a54[], DAT_002d8a5c[], DAT_002d8a60[];
    extern char DAT_0033a6e0[50][65];
    extern Map *DAT_0033b394[50];
    void FUN_000511c4(FileOwner *, char *, int);
    void FUN_00051398(FileOwner *, float);
    char *FUN_000149a8(char *, const char *);
    char *FUN_00014788(char *, const char *);
    char *FUN_00014cfc(const char *, int);
    int FUN_00014a58(const char *, const char *, int);
    int FUN_00014934(const char *, const char *);
    void *FUN_00000bcc(unsigned);
    void FUN_000ff7d8(Map *, char *, int, char *);
    static void FUN_001006b0(...) {}
}
#pragma inline_depth(8)
inline Map *lookup(const char *name)
{
    for (unsigned i = 0; i < 50; ++i) {
        if (!FUN_00014934(name, DAT_0033a6e0[i]) && DAT_0033b394[i])
            return DAT_0033b394[i];
    }
    return 0;
}
inline void create(FileOwner *o, char *path)
{
    Map *m = static_cast<Map *>(FUN_00000bcc(sizeof(Map)));
    if (m) {
        m->data = 0;
        m->size = 0;
        m->capacity = 0;
    }
    o->map = m;
    FUN_000ff7d8(m, path, 1, DAT_002d8a5c);
    o->owned = 1;
}
inline void load(FileOwner *o, char *path, const char *src)
{
    FUN_000149a8(path, src);
    FUN_00014788(path, DAT_002d8a28);
    char *slash = FUN_00014cfc(path, '/');
    if (slash && !FUN_00014a58(slash + 1, DAT_002d8a54, 4)) {
        o->map = lookup(slash + 1);
        if (!o->map)
            create(o, path);
        else
            FUN_001006b0(DAT_002d8a60, slash + 1);
    } else {
        create(o, path);
    }
}
extern "C" void FUN_001006dc(FileOwner *o, char *file, const char *map, int flags)
{
    char path[256];
    FUN_000511c4(o, file, flags);
    FUN_00051398(o, 100000.0f);
    if (map) {
        if (*map)
            load(o, path, map);
    } else {
        load(o, path, file);
    }
}
