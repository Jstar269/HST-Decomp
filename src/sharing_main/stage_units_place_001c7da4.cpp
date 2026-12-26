/* HSTMATCH module=hstp_trans_main.prx start=0x001c7da4 end=0x001c838c symbol=FUN_001c7da4 lang=c++ rodata=0x002d673c */
/* Reconstruction by an AI agent: port of stage_units_place_001ba05c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern char DAT_00391814[];   /* "Kaku_Pos1P_S" */
extern char DAT_00391824[];   /* "Kaku_Angle1P_S" */
extern char DAT_00391834[];   /* "Kaku_Pos2P_S" */
extern char DAT_00391844[];   /* "Kaku_Angle2P_S" */
extern char DAT_00391854[];   /* "Kaku_Pos1P_D" */
extern char DAT_00391864[];   /* "Kaku_Angle1P_D" */
extern char DAT_00391874[];   /* "Kaku_Pos2P_D" */
extern char DAT_00391884[];   /* "Kaku_Angle2P_D" */
extern char DAT_00391894[];   /* "Kaku_Pos3P_D" */
extern char DAT_003918a4[];   /* "Kaku_Angle3P_D" */
extern char DAT_003918b4[];   /* "Kaku_Pos4P_D" */
extern char DAT_003918c4[];   /* "Kaku_Angle4P_D" */
void FUN_001aa928(void);
CsvReader *FUN_0020de40(void);
float FUN_00066bb0(CsvReader *csv, const char *row, int column);
void FUN_000938e0(ModelSet *model, int level);
}

extern "C" void FUN_001c7da4(Stage *self, int, MatchRules *rules)
{
    FUN_001aa928();
    CsvReader *csv = FUN_0020de40();
    switch (rules->kind) {
    case 0:
    case 4:
        self->units[0]->position.Set(FUN_00066bb0(csv, DAT_00391814, 1), 0.0f, 0.0f, 1.0f);
        self->units[0]->angle.Set(0.0f, FUN_00066bb0(csv, DAT_00391824, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[2]->position.Set(FUN_00066bb0(csv, DAT_00391834, 1), 0.0f, 0.0f, 1.0f);
        self->units[2]->angle.Set(0.0f, FUN_00066bb0(csv, DAT_00391844, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        break;
    case 1:
    case 5:
        self->units[0]->position.Set(FUN_00066bb0(csv, DAT_00391854, 1), 0.0f, 0.0f, 1.0f);
        self->units[0]->angle.Set(0.0f, FUN_00066bb0(csv, DAT_00391864, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[1]->position.Set(FUN_00066bb0(csv, DAT_00391874, 1), 0.0f, 0.0f, 1.0f);
        self->units[1]->angle.Set(0.0f, FUN_00066bb0(csv, DAT_00391884, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[2]->position.Set(FUN_00066bb0(csv, DAT_00391894, 1), 0.0f, 0.0f, 1.0f);
        self->units[2]->angle.Set(0.0f, FUN_00066bb0(csv, DAT_003918a4, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[3]->position.Set(FUN_00066bb0(csv, DAT_003918b4, 1), 0.0f, 0.0f, 1.0f);
        self->units[3]->angle.Set(0.0f, FUN_00066bb0(csv, DAT_003918c4, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        break;
    case 2:
        self->units[0]->position.Set(FUN_00066bb0(csv, DAT_00391854, 1), 0.0f, 0.0f, 1.0f);
        self->units[0]->angle.Set(0.0f, FUN_00066bb0(csv, DAT_00391864, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[1]->position.Set(FUN_00066bb0(csv, DAT_00391874, 1), 0.0f, 0.0f, 1.0f);
        self->units[1]->angle.Set(0.0f, FUN_00066bb0(csv, DAT_00391884, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[2]->position.Set(FUN_00066bb0(csv, DAT_00391894, 1), 0.0f, 0.0f, 1.0f);
        self->units[2]->angle.Set(0.0f, FUN_00066bb0(csv, DAT_003918a4, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        break;
    case 3:
        self->units[0]->position.Set(FUN_00066bb0(csv, DAT_00391854, 1), 0.0f, 0.0f, 1.0f);
        self->units[0]->angle.Set(0.0f, FUN_00066bb0(csv, DAT_00391864, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[2]->position.Set(FUN_00066bb0(csv, DAT_00391894, 1), 0.0f, 0.0f, 1.0f);
        self->units[2]->angle.Set(0.0f, FUN_00066bb0(csv, DAT_003918a4, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        self->units[3]->position.Set(FUN_00066bb0(csv, DAT_003918b4, 1), 0.0f, 0.0f, 1.0f);
        self->units[3]->angle.Set(0.0f, FUN_00066bb0(csv, DAT_003918c4, 1) * DEG_TO_RAD, 0.0f, 1.0f);
        break;
    }
    for (int i = 0; i < UNITS; i++) {
        if (self->units[i]->model != 0)
            FUN_000938e0(self->units[i]->model, -1);
    }
}
