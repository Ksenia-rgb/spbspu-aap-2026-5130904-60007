#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <clocale>

#include "c_string.hpp"

static int stdin_read_wchar(wchar_t& out) noexcept { // link is 8 bite, whcar_t 4
    int c_ {0};
    c_ = getchar_unlocked();
    if (c_ == EOF || c_ == '\n') return 0;
    out = static_cast<wchar_t>(c_);
    return 1;
}

int main() {
    setlocale(LC_ALL, ""); // wcrtomb UTF-8

    wchar_t c {};
    cstring_::CStrings<wchar_t> cstring {};

    setvbuf(stdin, NULL, _IONBF, 0); // Disable buffering(by default is _IOLBF), protection from $ stdbuf -oF*

    while (stdin_read_wchar(c)) {
        cstring.push_back(c);
    }

    cstring.remove_latin().stdout_();
    return 0;
}
