/* HSTMATCH module=hstp_trans_main.prx start=0x001c5f20 end=0x001c63e4 symbol=FUN_001c5f20 lang=c++ */
/* Reconstruction by an AI agent: port of jukebox_next_song_001b8260.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Picks the next song: songs not heard for ten picks are open again, the closed ones are removed, the rest is sorted
   by how often it was played and shuffled, and the first one is started. */
struct Song {
    short closed;           /* 0x00 */
    short plays;            /* 0x02 */
    short age;              /* 0x04 */
};

struct SongClosed {
    bool operator()(const Song *song) const;
};

struct SongOrder {
};

struct Random {
    unsigned state;

    unsigned Next()
    {
        state = state * 0x343fd + 0x269ec3;
        return (state >> 16) & 0x7fff;
    }
    unsigned operator()(unsigned n) { return Next() % n; }
};

struct Game {
    char pad00[0x3c];
    int scene;              /* 0x3c */
};

enum { SONGS = 18, REOPEN_AGE = 10, FIRST_SONG_CUE = 190, SCENE_RESULT = 7, CUE_NONE = 208 };

struct Jukebox {
    char pad00[0xa0];
    Song *songs[SONGS];     /* 0xa0 */
    int cue;                /* 0xe8 */
};

extern "C" {
extern const char DAT_00391484[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_0039162c[];   /* "index >= 0" */
extern const char DAT_003914d4[];   /* "sound_control.cpp" */
void FUN_001c328c(const char *format, ...);
extern Game *DAT_003e19f0;
extern char DAT_003eaad8[];
void *FUN_000111c0(void *dst, const void *src, unsigned size);
int FUN_001c0ce8(void *sound, int cue);
Random *FUN_001c2a1c(void);
void FUN_001c6d0c(Song **first, Song **last, SongOrder order);
Song **FUN_001c70fc(Song **first, Song **last, SongClosed closed);
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_001c328c(DAT_00391484, text, DAT_003914d4, line); for (;;) {} } } while (0)

template <class T> inline void swap(T &a, T &b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template <class It, class Rng> inline void random_shuffle(It first, It last, Rng &rng)
{
    int n = last - first;
    if (n > 1) {
        --last;
        for (; first < last; ++first, --n)
            swap(*first, *(first + rng(n)));
    }
}

struct SongRandom {
    Random *random;
    SongRandom() : random(FUN_001c2a1c()) {}
    unsigned operator()(unsigned n) { return random->Next() % n; }
};

extern "C" void FUN_001c5f20(Jukebox *self)
{
    if (DAT_003e19f0->scene == SCENE_RESULT && self->cue != CUE_NONE) {
        FUN_001c0ce8(DAT_003eaad8, self->cue);
        return;
    }
    for (int i = 0; i < SONGS; i++) {
        if (++self->songs[i]->age >= REOPEN_AGE)
            self->songs[i]->closed = 0;
    }
    Song *open[SONGS];
    FUN_000111c0(open, self->songs, sizeof(open));
    Song **first = open;
    Song **last = FUN_001c70fc(first, open + SONGS, SongClosed());
    if (first == last)
        return;
    FUN_001c6d0c(first, last, SongOrder());
    SongRandom rng;
    random_shuffle(first, last, rng);
    int index = -1;
    for (int i = 0; i < SONGS; i++) {
        if (self->songs[i] == *first) {
            index = i;
            break;
        }
    }
    HST_ASSERT(index >= 0, DAT_0039162c, 1854);
    self->cue = index + FIRST_SONG_CUE;
    FUN_001c0ce8(DAT_003eaad8, self->cue);
    (*first)->plays++;
    for (int i = 0; i < SONGS; i++)
        self->songs[i]->closed = 0;
}
