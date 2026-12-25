#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <stdio.h>
#include <stdlib.h>
#include <clocale>

#include "c_string.hpp"

static int stdinReadWchar(wchar_t& out) noexcept
{
  int c{0};
  c = getchar_unlocked();
  if (c == EOF || c == '\n') {
    return 0;
  }
  out = static_cast< wchar_t >(c);
  return 1;
}

int main()
{
  setlocale(LC_ALL, "");

  wchar_t c{};
  cstring_::CStrings< wchar_t > cstring{};

  setvbuf(stdin, NULL, _IONBF, 0);

  while (stdinReadWchar(c)) {
    cstring.pushBack(c);
  }

  if (cstring.size() == 0) {
    fprintf(stderr, "cstring_: empty input\n");
    return 1;
  }

  cstring.removeLatin().writeStdout();
  return 0;
}
