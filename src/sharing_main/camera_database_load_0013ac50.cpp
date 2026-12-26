/* HSTMATCH module=hstp_trans_main.prx start=0x0013ac50 end=0x0013b368 symbol=FUN_0013ac50 lang=c++ data=0x0038201c */
/* Reconstruction by an AI agent: port of camera_database_load_0012f698.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Loads the camera data base (cameradatabase.csv: replay, "guts" and "set" cameras start at rows 0, 128 and 192 of
   the slot table), counts the rows that share an id, then reads the near, far, FOV and height limits of
   camera_nearfar.txt into the camera object. */
#include "hst/camera_obj.h"
#include "hst/scan_slot.h"

struct CsvFile {
    const void *vtable;
    int rows[3];
};
struct KeyMap {
    int f[4];
    KeyMap();
    ~KeyMap();
};

extern "C" {
extern ScanSlot DAT_003e48c4[];
extern char DAT_003b7ebc[];
extern const char DAT_003b0388[];

void FUN_0001c5f4(void *, const char *);
void FUN_0001c73c(void *);
void FUN_00065884(void *);
bool FUN_00065ab8(CsvFile *, const char *, int, const char *);
void FUN_000658cc(void *, int);
int FUN_00065fa4(CsvFile *);
const char *FUN_000661a8(CsvFile *, int, int);
float FUN_000660f0(CsvFile *, int, int);
int FUN_00066038(CsvFile *, int, int);
char *FUN_00014d64(const char *, const char *);
int FUN_0013b368(CameraObj *, const char *);
int FUN_0013b62c(CameraObj *, const char *);
int FUN_0013b564(CameraObj *, const char *);
int FUN_0013b72c(CameraObj *, const char *);
int FUN_0013b82c(CameraObj *, const char *);
int FUN_0013b8bc(CameraObj *, const char *, unsigned int *);
void FUN_0008d97c(KeyMap *);
void FUN_0006778c(KeyMap *, int);
int FUN_00066260(void *, const char *, int, int, const char *);
float FUN_000665a4(void *, const char *, const char *);
}

inline KeyMap::KeyMap() { FUN_0008d97c(this); }
inline KeyMap::~KeyMap() { FUN_0006778c(this, 0); }

/* CSV table with an index of its rows and one of its columns. */
struct CsvTableBase : CsvFile {
    CsvTableBase()
    {
        FUN_00065884(this);
        vtable = DAT_003b0388;
    }
    ~CsvTableBase() { FUN_000658cc(this, 0); }
};
struct CsvTable : CsvTableBase {
    KeyMap rowIndex;
    KeyMap columnIndex;
    ~CsvTable() { vtable = DAT_003b0388; }
};

extern "C" int FUN_0013ac50(CameraObj *self)
{
    CsvFile file;
    FUN_00065884(&file);
    FUN_0001c5f4(DAT_003b7ebc, "game/500_ookubo/cameradata.xb");
    if (FUN_00065ab8(&file, "data/camera/cameradatabase.csv", 1, ",") == 0) {
        FUN_000658cc(&file, -1);
        return 0;
    }

    int slot = 0;
    for (int row = 0; row < FUN_00065fa4(&file); row++) {
        int col = 0;
        if (FUN_00014d64(FUN_000661a8(&file, row, 0), "REPLAYCAMERA")) {
            row++;
            slot = 0;
        } else if (FUN_00014d64(FUN_000661a8(&file, row, 0), "GUTSCAMERA")) {
            row++;
            slot = 128;
        } else if (FUN_00014d64(FUN_000661a8(&file, row, 0), "SET")) {
            row++;
            slot = 192;
        }
        col++;
        DAT_003e48c4[slot].f00[0] = FUN_000660f0(&file, row, col++);
        DAT_003e48c4[slot].f00[1] = FUN_000660f0(&file, row, col++);
        DAT_003e48c4[slot].f00[2] = FUN_000660f0(&file, row, col++);
        DAT_003e48c4[slot].f00[3] = FUN_000660f0(&file, row, col++);
        DAT_003e48c4[slot].target[0] = FUN_0013b368(self, FUN_000661a8(&file, row, col++));
        DAT_003e48c4[slot].f10[0] = FUN_000660f0(&file, row, col++);
        DAT_003e48c4[slot].f10[1] = FUN_000660f0(&file, row, col++);
        DAT_003e48c4[slot].f10[2] = FUN_000660f0(&file, row, col++);
        DAT_003e48c4[slot].target[1] = FUN_0013b368(self, FUN_000661a8(&file, row, col++));
        DAT_003e48c4[slot].target[2] = FUN_0013b368(self, FUN_000661a8(&file, row, col++));
        DAT_003e48c4[slot].mode4d = FUN_0013b62c(self, FUN_000661a8(&file, row, col++));
        DAT_003e48c4[slot].interp = FUN_0013b564(self, FUN_000661a8(&file, row, col++));
        DAT_003e48c4[slot].mode4f = FUN_0013b62c(self, FUN_000661a8(&file, row, col++));
        DAT_003e48c4[slot].f1c = FUN_000660f0(&file, row, col++);
        DAT_003e48c4[slot].type = FUN_0013b72c(self, FUN_000661a8(&file, row, col++));
        DAT_003e48c4[slot].id = FUN_00066038(&file, row, col++);
        for (int i = 0; i < 2; i++) {
            if ((int)FUN_000661a8(&file, row, col) > 0)
                DAT_003e48c4[slot].next[i] = FUN_0013b82c(self, FUN_000661a8(&file, row, col++));
            else
                DAT_003e48c4[slot].next[i] = FUN_00066038(&file, row, col++);
        }
        DAT_003e48c4[slot].f34 = FUN_00066038(&file, row, col++);
        for (int i = 0; i < 2; i++)
            DAT_003e48c4[slot].condition[i] = FUN_0013b8bc(self, FUN_000661a8(&file, row, col++), &DAT_003e48c4[slot].arg[i]);
        DAT_003e48c4[slot].b53 = FUN_00066038(&file, row, col++);
        DAT_003e48c4[slot].b54 = FUN_00066038(&file, row, col++);
        DAT_003e48c4[slot].b55 = FUN_00066038(&file, row, col++);
        DAT_003e48c4[slot].target56[0] = FUN_0013b368(self, FUN_000661a8(&file, row, col++));
        DAT_003e48c4[slot].target56[1] = FUN_0013b368(self, FUN_000661a8(&file, row, col++));
        DAT_003e48c4[slot].f20[0] = FUN_000660f0(&file, row, col++);
        DAT_003e48c4[slot].f20[1] = FUN_000660f0(&file, row, col++);
        DAT_003e48c4[slot].f20[2] = FUN_000660f0(&file, row, col++);
        DAT_003e48c4[slot].f20[3] = FUN_000660f0(&file, row, col++);
        DAT_003e48c4[slot].f20[4] = FUN_000660f0(&file, row, col++);
        slot++;
    }
    FUN_000658cc(&file, -1);

    for (int i = 0; i < 224; i++) {
        if (DAT_003e48c4[i].count > 0) {
            DAT_003e48c4[i].count = 1;
            for (int j = i + 1; j < 224; j++) {
                if (DAT_003e48c4[i].id == DAT_003e48c4[j].id) {
                    DAT_003e48c4[i].count++;
                    DAT_003e48c4[j].count = 0;
                }
            }
        } else {
            DAT_003e48c4[i].count = 0;
        }
    }

    CsvTable table;
    const char *column = "VALUE";
    const char *names[11] = {
        "s_NearMin", "s_NearMax", "s_FOVMin", "s_FOVMax", "s_FOVRatioMin", "s_FOVRatioMax",
        "s_FarMin", "s_FarMax", "s_HeightMin", "s_HeightMax", "s_CointossNear",
    };
    if (FUN_00066260(&table, "data/camera/camera_nearfar.txt", 1, 1, "\t")) {
        for (int i = 0; i < 11; i++)
            self->unk50[i] = FUN_000665a4(&table, names[i], column);
    }
    FUN_0001c73c(DAT_003b7ebc);
    return 1;
}
