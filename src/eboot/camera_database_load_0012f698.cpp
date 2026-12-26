/* HSTMATCH module=EBOOT.BIN start=0x0012f698 end=0x0012fdb0 symbol=FUN_0012f698 lang=c++ data=0x002dae10 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern ScanSlot DAT_0033b584[];
extern char DAT_0030ebf4[];
extern const char DAT_003070bc[];

void FUN_0001ca58(void *, const char *);
void FUN_0001cb88(void *);
void FUN_000649c0(void *);
bool FUN_00064bf4(CsvFile *, const char *, int, const char *);
void FUN_00064a08(void *, int);
int FUN_000650e0(CsvFile *);
const char *FUN_0006517c(CsvFile *, int, int);
float FUN_00065140(CsvFile *, int, int);
int FUN_00065104(CsvFile *, int, int);
char *FUN_00014d64(const char *, const char *);
int FUN_0012fdb0(CameraObj *, const char *);
int FUN_00130074(CameraObj *, const char *);
int FUN_0012ffac(CameraObj *, const char *);
int FUN_00130174(CameraObj *, const char *);
int FUN_00130274(CameraObj *, const char *);
int FUN_00130304(CameraObj *, const char *, unsigned int *);
void FUN_0008c230(KeyMap *);
void FUN_00066338(KeyMap *, int);
int FUN_000651b8(void *, const char *, int, int, const char *);
float FUN_00065480(void *, const char *, const char *);
}

inline KeyMap::KeyMap() { FUN_0008c230(this); }
inline KeyMap::~KeyMap() { FUN_00066338(this, 0); }

/* CSV table with an index of its rows and one of its columns. */
struct CsvTableBase : CsvFile {
    CsvTableBase()
    {
        FUN_000649c0(this);
        vtable = DAT_003070bc;
    }
    ~CsvTableBase() { FUN_00064a08(this, 0); }
};
struct CsvTable : CsvTableBase {
    KeyMap rowIndex;
    KeyMap columnIndex;
    ~CsvTable() { vtable = DAT_003070bc; }
};

extern "C" int FUN_0012f698(CameraObj *self)
{
    CsvFile file;
    FUN_000649c0(&file);
    FUN_0001ca58(DAT_0030ebf4, "game/500_ookubo/cameradata.xb");
    if (FUN_00064bf4(&file, "data/camera/cameradatabase.csv", 1, ",") == 0) {
        FUN_00064a08(&file, -1);
        return 0;
    }

    int slot = 0;
    for (int row = 0; row < FUN_000650e0(&file); row++) {
        int col = 0;
        if (FUN_00014d64(FUN_0006517c(&file, row, 0), "REPLAYCAMERA")) {
            row++;
            slot = 0;
        } else if (FUN_00014d64(FUN_0006517c(&file, row, 0), "GUTSCAMERA")) {
            row++;
            slot = 128;
        } else if (FUN_00014d64(FUN_0006517c(&file, row, 0), "SET")) {
            row++;
            slot = 192;
        }
        col++;
        DAT_0033b584[slot].f00[0] = FUN_00065140(&file, row, col++);
        DAT_0033b584[slot].f00[1] = FUN_00065140(&file, row, col++);
        DAT_0033b584[slot].f00[2] = FUN_00065140(&file, row, col++);
        DAT_0033b584[slot].f00[3] = FUN_00065140(&file, row, col++);
        DAT_0033b584[slot].target[0] = FUN_0012fdb0(self, FUN_0006517c(&file, row, col++));
        DAT_0033b584[slot].f10[0] = FUN_00065140(&file, row, col++);
        DAT_0033b584[slot].f10[1] = FUN_00065140(&file, row, col++);
        DAT_0033b584[slot].f10[2] = FUN_00065140(&file, row, col++);
        DAT_0033b584[slot].target[1] = FUN_0012fdb0(self, FUN_0006517c(&file, row, col++));
        DAT_0033b584[slot].target[2] = FUN_0012fdb0(self, FUN_0006517c(&file, row, col++));
        DAT_0033b584[slot].mode4d = FUN_00130074(self, FUN_0006517c(&file, row, col++));
        DAT_0033b584[slot].interp = FUN_0012ffac(self, FUN_0006517c(&file, row, col++));
        DAT_0033b584[slot].mode4f = FUN_00130074(self, FUN_0006517c(&file, row, col++));
        DAT_0033b584[slot].f1c = FUN_00065140(&file, row, col++);
        DAT_0033b584[slot].type = FUN_00130174(self, FUN_0006517c(&file, row, col++));
        DAT_0033b584[slot].id = FUN_00065104(&file, row, col++);
        for (int i = 0; i < 2; i++) {
            if ((int)FUN_0006517c(&file, row, col) > 0)
                DAT_0033b584[slot].next[i] = FUN_00130274(self, FUN_0006517c(&file, row, col++));
            else
                DAT_0033b584[slot].next[i] = FUN_00065104(&file, row, col++);
        }
        DAT_0033b584[slot].f34 = FUN_00065104(&file, row, col++);
        for (int i = 0; i < 2; i++)
            DAT_0033b584[slot].condition[i] = FUN_00130304(self, FUN_0006517c(&file, row, col++), &DAT_0033b584[slot].arg[i]);
        DAT_0033b584[slot].b53 = FUN_00065104(&file, row, col++);
        DAT_0033b584[slot].b54 = FUN_00065104(&file, row, col++);
        DAT_0033b584[slot].b55 = FUN_00065104(&file, row, col++);
        DAT_0033b584[slot].target56[0] = FUN_0012fdb0(self, FUN_0006517c(&file, row, col++));
        DAT_0033b584[slot].target56[1] = FUN_0012fdb0(self, FUN_0006517c(&file, row, col++));
        DAT_0033b584[slot].f20[0] = FUN_00065140(&file, row, col++);
        DAT_0033b584[slot].f20[1] = FUN_00065140(&file, row, col++);
        DAT_0033b584[slot].f20[2] = FUN_00065140(&file, row, col++);
        DAT_0033b584[slot].f20[3] = FUN_00065140(&file, row, col++);
        DAT_0033b584[slot].f20[4] = FUN_00065140(&file, row, col++);
        slot++;
    }
    FUN_00064a08(&file, -1);

    for (int i = 0; i < 224; i++) {
        if (DAT_0033b584[i].count > 0) {
            DAT_0033b584[i].count = 1;
            for (int j = i + 1; j < 224; j++) {
                if (DAT_0033b584[i].id == DAT_0033b584[j].id) {
                    DAT_0033b584[i].count++;
                    DAT_0033b584[j].count = 0;
                }
            }
        } else {
            DAT_0033b584[i].count = 0;
        }
    }

    CsvTable table;
    const char *column = "VALUE";
    const char *names[11] = {
        "s_NearMin", "s_NearMax", "s_FOVMin", "s_FOVMax", "s_FOVRatioMin", "s_FOVRatioMax",
        "s_FarMin", "s_FarMax", "s_HeightMin", "s_HeightMax", "s_CointossNear",
    };
    if (FUN_000651b8(&table, "data/camera/camera_nearfar.txt", 1, 1, "\t")) {
        for (int i = 0; i < 11; i++)
            self->unk50[i] = FUN_00065480(&table, names[i], column);
    }
    FUN_0001cb88(DAT_0030ebf4);
    return 1;
}
