/* HSTMATCH module=EBOOT.BIN start=0x0004cc18 end=0x0004ccb8 symbol=FUN_0004cc18 lang=c99 */
/* Reconstruction by an AI agent: port of load_file_0004cee8.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern int FUN_0004ccb8(const char *name, int a, int b);
extern int FUN_0004d084(int fd);
extern int FUN_0004d028(int fd, void *buf, int size);
extern void FUN_0004cfd0(int fd);

void *FUN_0004cc18(void *buf, const char *name, int *psize)
{
    int fd;
    int size = 0;
    fd = FUN_0004ccb8(name, 1, 1);
    if (fd >= 0) {
        size = FUN_0004d084(fd);
        if (size >= 0) {
            FUN_0004d028(fd, buf, size);
        }
    }
    if (fd >= 0)
        FUN_0004cfd0(fd);
    if (psize)
        *psize = size;
    return buf;
}
