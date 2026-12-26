/* HSTMATCH module=hstp_trans_main.prx start=0x0004d4b8 end=0x0004d5e0 symbol=FUN_0004d4b8 lang=c++ */
/* Reconstruction by an AI agent: port of file_size_0004d140.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
struct Archive;

enum { SEEK_SET, SEEK_CUR, SEEK_END };

extern "C" {
extern int DAT_003ba498;            /* files opened outside the archive */
extern unsigned char DAT_003b8ec5;  /* the archive is open */
extern Archive DAT_003b3e6c;
int FUN_0004cfac(const char *path, int, int);
int FUN_0001bd2c(Archive *);
void FUN_0001c340(Archive *);
int FUN_002c7518(int fd);                                  /* sceIoClose */
long long FUN_002c7578(int fd, long long offset, int whence); /* sceIoLseek */
}

inline int FileSize(int fd)
{
    if (DAT_003ba498 == 0 && DAT_003b8ec5)
        return FUN_0001bd2c(&DAT_003b3e6c);
    int result = 0;
    int pos = FUN_002c7578(fd, 0, SEEK_CUR);
    if (pos >= 0) {
        if ((result = FUN_002c7578(fd, 0, SEEK_END)) < 0)
            result = 0;
        FUN_002c7578(fd, pos, SEEK_SET);
    }
    return result;
}

inline void FileClose(int fd)
{
    if (DAT_003ba498 == 0) {
        if (DAT_003b8ec5) {
            FUN_0001c340(&DAT_003b3e6c);
            return;
        }
    } else {
        DAT_003ba498--;
    }
    FUN_002c7518(fd);
}

/* Size of a file, 0 when it cannot be opened. */
extern "C" int FUN_0004d4b8(const char *path)
{
    int size = 0;
    int fd = FUN_0004cfac(path, 1, 1);
    if (fd >= 0) {
        size = FileSize(fd);
        FileClose(fd);
    }
    return size;
}
