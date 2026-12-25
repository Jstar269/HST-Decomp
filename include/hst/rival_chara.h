/* Character record (0x9c bytes) and the match profile that names the two rivals, used by the ad-hoc match setup. */
#ifndef HST_RIVAL_CHARA_H
#define HST_RIVAL_CHARA_H

struct CharaTriple { short x, y, z; };

/* One row of the character table; non-POD, so assignments copy member by member. */
struct CharaRec {
    short a00[6];
    unsigned char b0c, b0d, b0e;
    char name[16];              /* 0x0f */
    unsigned short h20, h22;
    unsigned char b24;
    char s25[6];
    unsigned char b2b, b2c;
    char s2d[16];
    short h3e, h40;
    unsigned char b42, b43;
    float f44, f48, f4c;
    short h50, h52;
    char s54[16];
    unsigned char b64, b65, b66, b67;
    char s68[16];
    short h78, h7a;
    unsigned char b7c;
    char s7d[12];
    CharaTriple v8a;
    short a90[5];
    CharaRec();
};

/* The match profile (DAT_00341d10 in EBOOT.BIN). */
struct MatchProfile {
    char pad00[0x36];
    short set;                  /* 0x36 the 998 / 999 of the generated names */
    short number;               /* 0x38 the number after it */
    char pad3a[4];
    char rival1[16];            /* 0x3e */
    char rival2[16];            /* 0x4e */
};

struct FlagPair { unsigned char a, b; };
struct Float4 { float x, y, z, w; };

#endif
