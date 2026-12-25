/* Match profile of a challenge game (0x6c bytes): copied whole between the matching room and the global profile. */
#ifndef HST_MATCH_PROFILE_H
#define HST_MATCH_PROFILE_H

struct B3 { unsigned char a, b, c; };
struct S3 { short a, b, c; };

struct Profile {
    char name[16];
    unsigned short u10;
    char name2[16];
    short s22, s24;
    unsigned char c26, c27, type, c29, c2a, c2b;
    char c2c, c2d;
    unsigned char c2e;
    char c2f;
    unsigned char c30, c31;
    char c32;
    unsigned char c33, c34;
    short s36, s38, s3a, s3c;
    char key2[16];
    char key3[16];
    B3 b5e;
    S3 s62;
    short s68, s6a;
    Profile();
};

#endif
