/* HSTMATCH module=hstp_trans_main.prx start=0x00053150 end=0x00053504 symbol=FUN_00053150 lang=c++ */
/* Clone of src/eboot/emit_sprite_vectors_00052690.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/menu_state.h"
union Color { unsigned word; unsigned char rgba[4]; };
struct Vertex { unsigned short u, v; unsigned color; float x, y, z; };
struct Packet {
    unsigned base, jump;
    Vertex vertex[2];
    unsigned enable, format, address, start, draw;
};
struct List { char pad[40]; Packet *next; };
extern "C" int DAT_00376a54, DAT_00376a58, DAT_00376a5c, DAT_00376a60;
inline float Min(float x, const int &limit) { return x > limit ? float(limit) : x; }
inline unsigned base(unsigned addr) { return (((addr >> 24) & 15) << 16) | 0x10000000; }

extern "C" void FUN_00053150(List *list, const Vec4 &uv0, const Vec4 &a, const Vec4 &uv1, const Vec4 &b, const Vec4 &rgba)
{
    Packet *p = list->next;
    Color color;
    color.rgba[0] = Min(255.0f * rgba.x, DAT_00376a54);
    color.rgba[1] = Min(255.0f * rgba.y, DAT_00376a58);
    color.rgba[2] = Min(255.0f * rgba.z, DAT_00376a5c);
    color.rgba[3] = Min(255.0f * rgba.w, DAT_00376a60);
    const unsigned packed = color.word;
    int za = int(a.z) & 0xffff;
    int zb = int(b.z) & 0xffff;
    unsigned jump = (unsigned)&p->vertex[1].z;
    p->base = base(jump);
    p->jump = (jump & 0xffffff) | 0x08000000;
    Vertex *verts = p->vertex;
    verts[0].u = uv0.x;
    verts[0].v = uv0.y;
    verts[0].color = packed;
    verts[0].x = a.x;
    verts[0].y = a.y;
    verts[0].z = za;
    verts[1].u = uv1.x;
    verts[1].v = uv1.y;
    verts[1].color = packed;
    verts[1].x = b.x;
    verts[1].y = b.y;
    verts[1].z = zb;
    p->enable = 0x1e000001;
    p->format = 0x1280019e;
    p->address = base((unsigned)verts);
    p->start = ((unsigned)verts & 0xffffff) | 0x01000000;
    p->draw = 0x04060002;
    list->next = p + 1;
}
