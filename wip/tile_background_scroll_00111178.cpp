/* HSTMATCH module=EBOOT.BIN start=0x00111178 end=0x00112674 symbol=FUN_00111178 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; NEAR miss, 6 words of 1343: retail reads x0 before x1 and y0 before y1 for the size of the first tile; names and types await human review. */
/* Moves the tiled background of a menu by one step: the first tile runs through two tile sizes, every other tile stands
   to the right of the one before it, and the first tile of a row below the first tile of the row above. */
#include "hst/progress_frame.h"

/* Seven rows of six tiles. */
struct TileBackground {
    char pad00[0x10];
    FramePart **tiles;      /* 0x10 */
    char pad14[0x28 - 0x14];
    int step;               /* 0x28 */

    /* The first tile runs through two tile sizes, from outside the screen. */
    void PlaceFirst()
    {
        FramePart *tile = tiles[0];
        int t = step;
        int w = tile->W() * 2;
        int h = tile->H() * 2;
        tile->SetX(t % w - w);
        tile->SetY(t % h - h);
    }
    /* Tile i stands at the right of tile `left`, centred on it. */
    void PlaceRight(int i, int left)
    {
        FramePart *a = tiles[left];
        FramePart *tile = tiles[i];
        tile->SetPos(a->x1, a->y0 + (a->H() - tile->H()) / 2);
    }
    /* Tile i stands below tile `above`. */
    void PlaceBelow(int i, int above)
    {
        FramePart *a = tiles[above];
        tiles[i]->SetPos(a->x0, a->y1);
    }
};

extern "C" void FUN_00111178(TileBackground *self)
{
    self->PlaceFirst();
    self->PlaceRight(1, 0);
    self->PlaceRight(2, 1);
    self->PlaceRight(3, 2);
    self->PlaceRight(4, 3);
    self->PlaceRight(5, 4);
    self->PlaceBelow(6, 0);
    self->PlaceRight(7, 6);
    self->PlaceRight(8, 7);
    self->PlaceRight(9, 8);
    self->PlaceRight(10, 9);
    self->PlaceRight(11, 10);
    self->PlaceBelow(12, 6);
    self->PlaceRight(13, 12);
    self->PlaceRight(14, 13);
    self->PlaceRight(15, 14);
    self->PlaceRight(16, 15);
    self->PlaceRight(17, 16);
    self->PlaceBelow(18, 12);
    self->PlaceRight(19, 18);
    self->PlaceRight(20, 19);
    self->PlaceRight(21, 20);
    self->PlaceRight(22, 21);
    self->PlaceRight(23, 22);
    self->PlaceBelow(24, 18);
    self->PlaceRight(25, 24);
    self->PlaceRight(26, 25);
    self->PlaceRight(27, 26);
    self->PlaceRight(28, 27);
    self->PlaceRight(29, 28);
    self->PlaceBelow(30, 24);
    self->PlaceRight(31, 30);
    self->PlaceRight(32, 31);
    self->PlaceRight(33, 32);
    self->PlaceRight(34, 33);
    self->PlaceRight(35, 34);
    self->PlaceBelow(36, 30);
    self->PlaceRight(37, 36);
    self->PlaceRight(38, 37);
    self->PlaceRight(39, 38);
    self->PlaceRight(40, 39);
    self->PlaceRight(41, 40);
    self->step++;
}
