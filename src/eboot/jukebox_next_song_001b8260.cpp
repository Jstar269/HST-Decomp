/* HSTMATCH module=EBOOT.BIN start=0x001b8260 end=0x001b86f8 symbol=FUN_001b8260 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern Game *DAT_003386b0;
extern char DAT_0034179c[];
void *FUN_000111c0(void *dst, const void *src, unsigned size);
int FUN_001b2bb8(void *sound, int cue);
Random *FUN_001b4e08(void);
void FUN_001b9020(Song **first, Song **last, SongOrder order);
Song **FUN_001b9410(Song **first, Song **last, SongClosed closed);
}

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
    SongRandom() : random(FUN_001b4e08()) {}
    unsigned operator()(unsigned n) { return random->Next() % n; }
};

extern "C" void FUN_001b8260(Jukebox *self)
{
    if (DAT_003386b0->scene == SCENE_RESULT && self->cue != CUE_NONE) {
        FUN_001b2bb8(DAT_0034179c, self->cue);
        return;
    }
    for (int i = 0; i < SONGS; i++) {
        if (++self->songs[i]->age >= REOPEN_AGE)
            self->songs[i]->closed = 0;
    }
    Song *open[SONGS];
    FUN_000111c0(open, self->songs, sizeof(open));
    Song **first = open;
    Song **last = FUN_001b9410(first, open + SONGS, SongClosed());
    if (first == last)
        return;
    FUN_001b9020(first, last, SongOrder());
    SongRandom rng;
    random_shuffle(first, last, rng);
    int index = -1;
    for (int i = 0; i < SONGS; i++) {
        if (self->songs[i] == *first) {
            index = i;
            break;
        }
    }
    self->cue = index + FIRST_SONG_CUE;
    FUN_001b2bb8(DAT_0034179c, self->cue);
    (*first)->plays++;
    for (int i = 0; i < SONGS; i++)
        self->songs[i]->closed = 0;
}
