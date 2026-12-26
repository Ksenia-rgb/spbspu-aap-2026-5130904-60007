#include "variant.hpp"

#include <cstddef>

char* kugushev::uniteTwo(const char* a, const char* b, char* res) noexcept
{
  if (a == nullptr || b == nullptr || res == nullptr) {
    return nullptr;
  }
  std::size_t i = 0;
  std::size_t j = 0;
  std::size_t k = 0;
  while (a[i] != '\0' || b[j] != '\0') {
    if (a[i] != '\0') {
      res[k] = a[i];
      k = k + 1;
      i = i + 1;
    }
    if (b[j] != '\0') {
      res[k] = b[j];
      k = k + 1;
      j = j + 1;
    }
  }
  res[k] = '\0';
  return res;
}
