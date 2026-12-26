/* HSTMATCH module=hstp_trans_main.prx start=0x0001b928 end=0x0001badc symbol=FUN_0001b928 lang=c++ helpers=FUN_0001b6b4@0x0001b6b4-0x0001b6e0 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

extern "C" {
extern int DAT_00374f74;           /* what is being read: 2 for single files */
extern const char *DAT_00374f88;   /* folder of the files */
extern int DAT_00374f8c;           /* the open file */
extern int DAT_003b7e9c;
extern int DAT_003b7ea8;           /* its size */
extern void *DAT_003b7eac;         /* where it goes */
extern const char DAT_00374f90[], DAT_00374fc4[]; /* the message and the file of an assertion */
extern const char DAT_003750cc[];
extern const char DAT_003750a0[], DAT_003750c4[], DAT_003750e4[], DAT_003750f8[]; /* debug messages */
char *FUN_00014788(char *to, const char *text); /* strcat */
char *FUN_000149a8(char *to, const char *text); /* strcpy */
void *FUN_00010184(int alignment, unsigned int size); /* memalign */
void FUN_0001b710(void);
int FUN_002c7518(int file);                     /* close */
int FUN_002c7568(const char *path, int flags, int mode); /* open */
long long FUN_002c7578(int file, long long offset, int whence); /* seek */
static void FUN_0001b6b4(...) {} /* debug print, empty in this build */
}

#define ASSERT(condition, text, line) \
    if (!(condition)) { FUN_0001b6b4(DAT_00374f90, text, DAT_00374fc4, line); for (;;) {} }

/* Starts reading the file `name` into `dest`, or into a new buffer when `dest` is 0, and returns the buffer (0 when
   there is no such file, it is empty or there is no memory). Only valid in mode 2; any other mode reports and stops. */
extern "C" void *FUN_0001b928(const char *name, void *dest, unsigned int limit)
{
    char path[1024];

    if (DAT_00374f74 == 2) {
        DAT_003b7e9c = 0;
        void *result = 0;
        FUN_000149a8(path, DAT_00374f88);
        FUN_00014788(path, name);
        FUN_0001b6b4(DAT_003750a0, path);
        int file = FUN_002c7568(path, 1, 0);
        FUN_0001b6b4(DAT_003750c4, file);
        if (file >= 0) {
            int size = FUN_002c7578(file, 0, 2);
            FUN_002c7578(file, 0, 0);
            if (size != 0) {
                result = dest;
                if (result == 0)
                    result = FUN_00010184(64, (size + 63) & ~63);
                if (result != 0) {
                    ASSERT(limit >= size, DAT_003750cc, 362);
                    DAT_00374f8c = file;
                    DAT_003b7ea8 = size;
                    DAT_003b7eac = result;
                    file = -1;
                    FUN_0001b710();
                }
            }
            if (file >= 0) {
                int error = FUN_002c7518(file);
                if (error < 0)
                    FUN_0001b6b4(DAT_003750e4, file, error);
            }
        }
        return result;
    }
    FUN_0001b6b4(DAT_003750f8, DAT_00374f74);
    for (;;) {
    }
}
