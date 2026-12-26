/* HSTMATCH module=EBOOT.BIN start=0x001ba05c end=0x001ba644 symbol=FUN_001ba05c lang=c++ rodata=0x002c622c */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Places the characters of the player screen: position and angle of each unit from the camera table, by the number of
   players on each side (two players, three or four). */
struct Vec4 {
    float x, y, z, w;

    void Set(float x_, float y_, float z_, float w_)
    {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }
};

struct ModelSet;

struct Unit {
    ModelSet *model;        /* 0x00 */
    char pad04[0x20 - 4];
    Vec4 position;          /* 0x20 */
    Vec4 angle;             /* 0x30 */
};

template <class T> struct Vector {
    T *data;
    unsigned count;
    unsigned capacity;
    T &operator[](unsigned i) { return data[i]; }
};

struct Stage {
    int unk00;
    Vector<Unit *> units;   /* 0x04 */
};

struct MatchRules {
    char pad00[0x28];
    unsigned char kind;     /* 0x28 */
};

struct CsvReader;

#define DEG_TO_RAD 0.017453292f
enum { UNITS = 4 };

extern "C" {
extern char DAT_002e9c4c[];   /* "Kaku_Pos1P_S" */
extern char DAT_002e9c5c[];   /* "Kaku_Angle1P_S" */
extern char DAT_002e9c6c[];   /* "Kaku_Pos2P_S" */
extern char DAT_002e9c7c[];   /* "Kaku_Angle2P_S" */
extern char DAT_002e9c8c[];   /* "Kaku_Pos1P_D" */
extern char DAT_002e9c9c[];   /* "Kaku_Angle1P_D" */
extern char DAT_002e9cac[];   /* "Kaku_Pos2P_D" */
extern char DAT_002e9cbc[];   /* "Kaku_Angle2P_D" */
extern char DAT_002e9ccc[];   /* "Kaku_Pos3P_D" */
extern char DAT_002e9cdc[];   /* "Kaku_Angle3P_D" */
extern char DAT_002e9cec[];   /* "Kaku_Pos4P_D" */
extern char DAT_002e9cfc[];   /* "Kaku_Angle4P_D" */
void FUN_0019d480(void);
CsvReader *FUN_001ff670(void);
float FUN_000657e4(CsvReader *csv, const char *row, int column);
void FUN_00091c48(ModelSet *model, int level);
}

extern "C" void FUN_001ba05c(Stage *self, int, MatchRules *rules)
{
    FUN_0019d480();
    CsvReader *csv = FUN_001ff670();
    switch (rules->kind) {
    case 0:
    case 4:
        self->units[0]->position.Set(FUN_000657e4(csv, DAT_002e9c4c, 1), 0.0f, 0.0f, 1.0f);
        self->units[0]->angle.Set(0.0f, FUN_000657e4(csv, DAT_002e9c5c, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[2]->position.Set(FUN_000657e4(csv, DAT_002e9c6c, 1), 0.0f, 0.0f, 1.0f);
        self->units[2]->angle.Set(0.0f, FUN_000657e4(csv, DAT_002e9c7c, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        break;
    case 1:
    case 5:
        self->units[0]->position.Set(FUN_000657e4(csv, DAT_002e9c8c, 1), 0.0f, 0.0f, 1.0f);
        self->units[0]->angle.Set(0.0f, FUN_000657e4(csv, DAT_002e9c9c, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[1]->position.Set(FUN_000657e4(csv, DAT_002e9cac, 1), 0.0f, 0.0f, 1.0f);
        self->units[1]->angle.Set(0.0f, FUN_000657e4(csv, DAT_002e9cbc, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[2]->position.Set(FUN_000657e4(csv, DAT_002e9ccc, 1), 0.0f, 0.0f, 1.0f);
        self->units[2]->angle.Set(0.0f, FUN_000657e4(csv, DAT_002e9cdc, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[3]->position.Set(FUN_000657e4(csv, DAT_002e9cec, 1), 0.0f, 0.0f, 1.0f);
        self->units[3]->angle.Set(0.0f, FUN_000657e4(csv, DAT_002e9cfc, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        break;
    case 2:
        self->units[0]->position.Set(FUN_000657e4(csv, DAT_002e9c8c, 1), 0.0f, 0.0f, 1.0f);
        self->units[0]->angle.Set(0.0f, FUN_000657e4(csv, DAT_002e9c9c, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[1]->position.Set(FUN_000657e4(csv, DAT_002e9cac, 1), 0.0f, 0.0f, 1.0f);
        self->units[1]->angle.Set(0.0f, FUN_000657e4(csv, DAT_002e9cbc, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[2]->position.Set(FUN_000657e4(csv, DAT_002e9ccc, 1), 0.0f, 0.0f, 1.0f);
        self->units[2]->angle.Set(0.0f, FUN_000657e4(csv, DAT_002e9cdc, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        break;
    case 3:
        self->units[0]->position.Set(FUN_000657e4(csv, DAT_002e9c8c, 1), 0.0f, 0.0f, 1.0f);
        self->units[0]->angle.Set(0.0f, FUN_000657e4(csv, DAT_002e9c9c, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[2]->position.Set(FUN_000657e4(csv, DAT_002e9ccc, 1), 0.0f, 0.0f, 1.0f);
        self->units[2]->angle.Set(0.0f, FUN_000657e4(csv, DAT_002e9cdc, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[3]->position.Set(FUN_000657e4(csv, DAT_002e9cec, 1), 0.0f, 0.0f, 1.0f);
        self->units[3]->angle.Set(0.0f, FUN_000657e4(csv, DAT_002e9cfc, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        break;
    }
    for (int i = 0; i < UNITS; i++) {
        if (self->units[i]->model != 0)
            FUN_00091c48(self->units[i]->model, -1);
    }
}
