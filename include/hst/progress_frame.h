#ifndef HST_PROGRESS_FRAME_H
#define HST_PROGRESS_FRAME_H
/* The nine-part frame ("waku") drawn around a progress bar: WakuForProgressBar::Layout. */

struct FramePart {
    int order;              /* draw order */
    short x0;
    short y0;
    short x1;
    short y1;
    short W() const { return x1 - x0; }
    short H() const { return y1 - y0; }
    void SetX(short x)
    {
        short d = x - x0;
        x0 = x;
        x1 += d;
    }
    void SetY(short y)
    {
        short d = y - y0;
        y0 = y;
        y1 += d;
    }
    void SetPos(short x, short y)
    {
        SetX(x);
        SetY(y);
    }
};

struct FrameSprites {
    char pad00[0x10];
    FramePart **parts;
    int count;
    FramePart *&Part(unsigned i) { return parts[i]; }
    FramePart *Get(unsigned i) const { return parts[i]; }
};

struct ProgressFrame {
    FrameSprites *sprites;
};

#endif
