/* Match profile of a challenge game (0x6c bytes): copied whole between the matching room and the global profile. */
#ifndef HST_MATCH_PROFILE_H
#define HST_MATCH_PROFILE_H

/* Text field; its constructor makes the copy of a profile go member by member. */
struct ProfileText { char c[16]; ProfileText() {} };
struct S3 { short a, b, c; };

struct Profile {
    ProfileText name;
    unsigned short u10;
    ProfileText name2;
    short s22, s24;
    unsigned char c26, c27, type, c29, c2a, c2b;
    char c2c, c2d;
    unsigned char c2e;
    char c2f;
    unsigned char c30, c31;
    char c32;
    unsigned char c33, c34;
    short s36, s38, s3a, s3c;
    ProfileText key2;
    ProfileText key3;
    unsigned char b5e[3];
    short s62[3];
    short s68, s6a;
    Profile();
};

#endif
