/* HSTMATCH module=hstp_trans_main.prx start=0x00105fe4 end=0x00106324 symbol=FUN_00105fe4 lang=c++ helpers=FUN_0010532c@0x0010532c-0x00105358 */
/* Reconstruction by an AI agent: port of load_cached_map_001006dc.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224h3, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct Map { void *data; unsigned size, capacity; };
struct FileOwner { char pad[0x54]; Map *map; unsigned char owned; };
extern "C" {
    extern char DAT_0037f7b0[], DAT_0037f7f4[], DAT_0037f7fc[], DAT_0037f800[];
    extern char DAT_003e3a20[50][65];
    extern Map *DAT_003e46d4[50];
    void FUN_00051ad8(FileOwner *, char *, int);
    void FUN_00051d38(FileOwner *, float);
    char *FUN_000149a8(char *, const char *);
    char *FUN_00014788(char *, const char *);
    char *FUN_00014cfc(const char *, int);
    int FUN_00014a58(const char *, const char *, int);
    int FUN_00014934(const char *, const char *);
    void *FUN_00000bcc(unsigned);
    void FUN_00105070(Map *, char *, int, char *);
    static void FUN_0010532c(...) {}
}
#pragma inline_depth(8)
inline Map *lookup(const char *name)
{
    for (unsigned i = 0; i < 50; ++i) {
        if (!FUN_00014934(name, DAT_003e3a20[i]) && DAT_003e46d4[i])
            return DAT_003e46d4[i];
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
    FUN_00105070(m, path, 1, DAT_0037f7fc);
    o->owned = 1;
}
inline void load(FileOwner *o, char *path, const char *src)
{
    FUN_000149a8(path, src);
    FUN_00014788(path, DAT_0037f7b0);
    char *slash = FUN_00014cfc(path, '/');
    if (slash && !FUN_00014a58(slash + 1, DAT_0037f7f4, 4)) {
        o->map = lookup(slash + 1);
        if (!o->map)
            create(o, path);
        else
            FUN_0010532c(DAT_0037f800, slash + 1);
    } else {
        create(o, path);
    }
}
extern "C" void FUN_00105fe4(FileOwner *o, char *file, const char *map, int flags)
{
    char path[256];
    FUN_00051ad8(o, file, flags);
    FUN_00051d38(o, 100000.0f);
    if (map) {
        if (*map)
            load(o, path, map);
    } else {
        load(o, path, file);
    }
}
