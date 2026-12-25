// lite-stream.h: the string and file streams the core uses, without the C++ library's.
//
// One use of a std::stringstream or std::ifstream links every locale facet, about 130 KB of wasm. The core reads
// numbers, words and lines with them and writes a few numbers, so dosbox.h gives its files these instead.
// save and load of states, the other users of streams, are not in the lite build.
#ifndef LITE_STREAM_H
#define LITE_STREAM_H
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <type_traits>

namespace std {

class lite_istringstream {
protected:
    string text;
    size_t at = 0;
    bool good = true;
    int base = 10;
    bool word() { // skip blanks; false at the end, where a real stream leaves the value alone
        while (at < text.size() && isspace((unsigned char)text[at])) at++;
        if (at >= text.size()) good = false;
        return good;
    }
public:
    lite_istringstream() {}
    lite_istringstream(string const& s) : text(s) {}
    lite_istringstream(const char* s) : text(s) {}
    explicit operator bool() const { return good; }
    bool operator!() const { return !good; }
    void flags(int f) { base = f & ios::hex ? 16 : 10; }
    template <class T> typename enable_if<is_arithmetic<T>::value, lite_istringstream&>::type operator>>(T& v) {
        if (!word()) return *this;
        const char* from = text.c_str() + at; char* to;
        v = is_floating_point<T>::value ? (T)strtod(from, &to) : (T)strtoll(from, &to, base);
        good = to != from; // as a stream does since C++11, a word that is no number gives 0
        at += to - from;
        return *this;
    }
    lite_istringstream& operator>>(string& v) {
        if (!word()) return *this;
        size_t from = at;
        while (at < text.size() && !isspace((unsigned char)text[at])) at++;
        v = text.substr(from, at - from);
        return *this;
    }
    bool line(string& v, char end) {
        v.clear();
        if (at >= text.size()) return good = false;
        size_t to = text.find(end, at);
        v = text.substr(at, to == string::npos ? to : to - at);
        at = to == string::npos ? text.size() : to + 1;
        return true;
    }
};
inline bool getline(lite_istringstream& in, string& v, char end = '\n') { return in.line(v, end); }

class lite_ifstream : public lite_istringstream { // the whole file, read at once
public:
    explicit lite_ifstream(const char* name) {
        FILE* f = fopen(name, "rb");
        good = f != nullptr;
        if (!f) return;
        char buf[4096];
        for (size_t n; (n = fread(buf, 1, sizeof(buf), f)) > 0;) text.append(buf, n);
        fclose(f);
    }
    void close() {}
};

class lite_ostringstream {
    string text;
    bool hexadecimal = false;
public:
    string str() const { return text; }
    lite_ostringstream& operator<<(const char* s) { text += s; return *this; }
    lite_ostringstream& operator<<(string const& s) { text += s; return *this; }
    lite_ostringstream& operator<<(char c) { text += c; return *this; }
    lite_ostringstream& operator<<(ios_base& (*f)(ios_base&)) { hexadecimal = f == static_cast<ios_base& (*)(ios_base&)>(hex); return *this; }
    template <class T> typename enable_if<is_integral<T>::value, lite_ostringstream&>::type operator<<(T v) {
        char buf[24];
        snprintf(buf, sizeof(buf), hexadecimal ? "%llx" : "%lld", (long long)v);
        text += buf;
        return *this;
    }
};

} // namespace std

#define istringstream lite_istringstream
#define ostringstream lite_ostringstream
#define stringstream  lite_ostringstream
#define ifstream      lite_ifstream
#endif
