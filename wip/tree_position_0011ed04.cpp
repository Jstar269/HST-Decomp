/* HSTMATCH module=EBOOT.BIN start=0x0011ed04 end=0x0011ede8 symbol=FUN_0011ed04 lang=c++ */
typedef struct RingView_0011ed04 {
    int first_index;
    int enabled;
    int end_index;
    void **data;
    unsigned int phase;
} RingView_0011ed04;

typedef struct RingPosition_0011ed04 {
    void **current;
    void **data;
    void **end;
    void **first;
    char *value;
    char *limit;
    RingPosition_0011ed04(void **current_value, void **data_value, void **end_value,
                          void **first_value, char *value_value, char *limit_value)
        : current(current_value), data(data_value), end(end_value), first(first_value),
          value(value_value), limit(limit_value) {}
} RingPosition_0011ed04;

extern "C" RingPosition_0011ed04 FUN_0011ed04(const RingView_0011ed04 *view, int delta) {
    unsigned int phase;
    int end_index;
    int first_index;
    void **base;
    void **end;
    void **first;
    int end_count;
    int first_count;
    int index;
    int step;
    void **current;
    int value;

    phase = view->phase + (unsigned int)delta;
    end_index = view->end_index;
    first_index = view->first_index;
    base = view->data;
    end = base + end_index;
    first = base + first_index;
    end_count = (int)((char *)end - (char *)base) / 4;
    first_count = (int)((char *)first - (char *)base) / 4;
    index = (int)(phase / 42u) + end_count;

    if (index < 0) {
        index += first_count;
    } else if (index >= first_count) {
        index -= first_count;
    }
    step = view->enabled;
    current = base + index;
    value = step == 0 ? 0 : (int)*current;

    return RingPosition_0011ed04(current, base, end, first,
                                 (char *)value + (phase % 42u) * 12,
                                 (char *)value + 0x1f8);
}
// Retail tests the phase range after its quotient multiply and loads the view base later; this source preloads the base and differs in 44 of 57 words, mostly register and scheduling choices.
// Tried C output-parameter and C++ by-value-result forms, declaration order, const input, and index versus pointer-difference calculations; none improved the best score.
// near miss from lane luna-pilot2-20261208 (unreviewed)
