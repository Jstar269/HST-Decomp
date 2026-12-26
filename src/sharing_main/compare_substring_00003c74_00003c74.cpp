/* HSTMATCH module=hstp_trans_main.prx start=0x00003c74 end=0x00003d64 symbol=FUN_00003c74 lang=c++ data=0x00374690 */
/* Clone of src/eboot/compare_substring_00003c74.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
namespace std {
class exception {
public:
    exception();
    virtual ~exception();
};
class logic_error : public exception {
public:
    logic_error(const char *);
    virtual ~logic_error();
private:
    int pad[2];
};
class out_of_range : public logic_error {
public:
    out_of_range(const char *);
    virtual ~out_of_range();
};
}
extern "C" {
void FUN_00003778(const void *, const char **, unsigned *);
const unsigned &FUN_00003ba4(const unsigned &, const unsigned &);
int FUN_00003d64(const char *, const char *, unsigned);
extern const char DAT_00374738[];
}

extern "C" int FUN_00003c74(const void *self, unsigned pos, unsigned n, const char *text, unsigned len)
{
    const char *data;
    unsigned size;
    FUN_00003778(self, &data, &size);
    if (size < pos) {
        throw std::out_of_range(DAT_00374738);
    }
    unsigned count = FUN_00003ba4(size - pos, n);
    unsigned length = FUN_00003ba4(count, len);
    int result = FUN_00003d64(data + pos, text, length);
    if (!result) {
        if (count < len)
            return -1;
        return count != len;
    }
    return result;
}
