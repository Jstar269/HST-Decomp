/* HSTMATCH module=EBOOT.BIN start=0x0004d140 end=0x0004d268 symbol=FUN_0004d140 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Archive;

enum { SEEK_SET, SEEK_CUR, SEEK_END };

extern "C" {
extern int DAT_00311158;            /* files opened outside the archive */
extern unsigned char DAT_0030fbfd;  /* the archive is open */
extern Archive DAT_0030ab9c;
int FUN_0004ccb8(const char *path, int, int);
int FUN_0001c1fc(Archive *);
void FUN_0001c810(Archive *);
int FUN_002b7738(int fd);                                  /* sceIoClose */
long long FUN_002b77a0(int fd, long long offset, int whence); /* sceIoLseek */
}

inline int FileSize(int fd)
{
    if (DAT_00311158 == 0 && DAT_0030fbfd)
        return FUN_0001c1fc(&DAT_0030ab9c);
    int result = 0;
    int pos = FUN_002b77a0(fd, 0, SEEK_CUR);
    if (pos >= 0) {
        if ((result = FUN_002b77a0(fd, 0, SEEK_END)) < 0)
            result = 0;
        FUN_002b77a0(fd, pos, SEEK_SET);
    }
    return result;
}

inline void FileClose(int fd)
{
    if (DAT_00311158 == 0) {
        if (DAT_0030fbfd) {
            FUN_0001c810(&DAT_0030ab9c);
            return;
        }
    } else {
        DAT_00311158--;
    }
    FUN_002b7738(fd);
}

/* Size of a file, 0 when it cannot be opened. */
extern "C" int FUN_0004d140(const char *path)
{
    int size = 0;
    int fd = FUN_0004ccb8(path, 1, 1);
    if (fd >= 0) {
        size = FileSize(fd);
        FileClose(fd);
    }
    return size;
}
