/* HSTMATCH module=EBOOT.BIN start=0x0020fbf0 end=0x00210134 symbol=FUN_0020fbf0 lang=c++ rodata=0x002c961c */
/* Reconstruction by an AI agent from the disassembly (sibling of player_condition_test_0020f048.cpp); exact match verified; names and types await human review. */
#define FLT_MAX 3.40282347e+38f

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Model;

struct Player {
    char pad000[0x144];
    int side;            /* 0x144 */
    char pad148[0x5a0 - 0x148];
    Vec4 dir;            /* 0x5a0 sign of the player's half of the court */
    char pad5b0[0x5bc - 0x5b0];
    Model *model;        /* 0x5bc */
};

struct Game {
    char pad00[0x70];
    Player *player[4];   /* 0x70 */
};

extern "C" {
extern Game *DAT_003386b0;
extern int DAT_002efa78, DAT_002efa7c;
unsigned FUN_0001342c();
const Vec4 *FUN_00093838(Model *);
float FUN_00210134(Player *, float);
float FUN_00210164(Player *, float);
}

static inline float Rand01() { return 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800); }

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

/* Depth at which the computer player aims, by the code of the shot: near the net (-1), in the middle (0), at the base
   line (1), or where the opponent stands. Unknown codes give FLT_MAX. */
extern "C" float FUN_0020fbf0(Player *self, int code, int player)
{
    float target = FLT_MAX;
    Player *opponent = DAT_003386b0->player[self->side ^ 1];
    float side = self->dir.z;
    float z = FUN_00093838(opponent->model)->z;
    z *= side;
    int row = Clamp((int)(z / 3.9623997f), DAT_002efa78, DAT_002efa7c) - 1;
    switch (code) {
    case 100:
        target = FUN_00210134(self, 1.0f);
        break;
    case 101:
        target = FUN_00210134(self, 0.0f);
        break;
    case 102:
        target = FUN_00210134(self, -1.0f);
        break;
    case 103:
        target = z;
        break;
    case 104:
        if (row != 0)
            target = FUN_00210134(self, 0.0f);
        else
            target = FUN_00210134(self, Rand01() < 0.5f ? -1.0f : 1.0f);
        break;
    case 105:
        target = FUN_00210164(self, z);
        break;
    case 106:
        target = FUN_00210134(self, -1.0f);
        break;
    case 107:
        target = FUN_00210134(self, 1.0f);
        break;
    case 108:
        target = FUN_00210134(self, -1.0f);
        break;
    case 109:
        target = FUN_00210134(self, 1.0f);
        break;
    case 110:
        target = FUN_00210134(self, 1.0f);
        break;
    case 111:
        target = FUN_00210134(self, -1.0f);
        break;
    case 112:
        target = FUN_00210134(self, (player & 1) ? 1.0f : -1.0f);
        break;
    case 113:
    case 114:
    case 115:
    case 116:
        target = FUN_00210134(self, player > 1 ? 1.0f : -1.0f);
        break;
    case 117:
    case 118:
    case 119:
    case 120:
        target = FUN_00210134(self, player > 1 ? -1.0f : 1.0f);
        break;
    case 121:
        if (player & 1)
            target = z;
        else
            target = FUN_00210164(self, z);
        break;
    case 122:
    case 123:
    case 124:
    case 125:
        if (player > 1)
            target = z;
        else
            target = FUN_00210164(self, z);
        break;
    case 126:
    case 127:
    case 128:
    case 129:
        if (player > 1)
            target = FUN_00210164(self, z);
        else
            target = z;
        break;
    case 130:
        target = FUN_00210134(self, 1.0f);
        break;
    case 131:
        target = FUN_00210134(self, 0.0f);
        break;
    case 132:
        target = FUN_00210134(self, -1.0f);
        break;
    case 133:
        target = FUN_00210134(self, 1.0f);
        break;
    case 134:
        target = FUN_00210134(self, 1.0f);
        break;
    case 135:
        target = FUN_00210134(self, -1.0f);
        break;
    case 136:
        target = FUN_00210134(self, -1.0f);
        break;
    case 137:
    case 138:
    case 139:
    case 140:
        if (player > 1)
            target = FUN_00210134(self, 1.0f);
        else
            target = FUN_00210134(self, 0.0f);
        break;
    case 141:
    case 142:
    case 143:
    case 144:
        if (player > 1)
            target = FUN_00210134(self, 0.0f);
        else
            target = FUN_00210134(self, 1.0f);
        break;
    case 145:
        target = FUN_00210134(self, 1.0f);
        break;
    case 146:
        target = FUN_00210134(self, 0.0f);
        break;
    case 147:
        target = FUN_00210134(self, -1.0f);
        break;
    case 148:
        target = FUN_00210134(self, 1.0f);
        break;
    case 149:
        target = FUN_00210134(self, 0.0f);
        break;
    case 150:
        target = FUN_00210134(self, -1.0f);
        break;
    case 151:
        if (z > 5.9435997f)
            target = FUN_00210134(self, -1.0f);
        else
            target = FUN_00210134(self, 1.0f);
        break;
    case 152:
        target = FUN_00210164(self, z);
        break;
    }
    return target;
}
