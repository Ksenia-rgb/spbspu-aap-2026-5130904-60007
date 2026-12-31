#include <algorithm>
#include <climits>
#include <cstddef>
#include <iostream>
#include <limits>
#include <memory>
#include <new>

namespace mukhametdinov {

  std::unique_ptr< char[] > readLine(std::istream &input)
  {
    constexpr std::size_t initial_capacity = 64;
    std::size_t capacity = initial_capacity;
    std::size_t size = 0;
    auto buffer = std::make_unique< char[] >(capacity);
    char ch = '\0';
    while (input.get(ch) && ch != '\n') {
      if (size == capacity - 1) {
        if (capacity > std::numeric_limits< std::size_t >::max() / 2) {
          throw std::bad_alloc();
        }
        capacity *= 2;
        auto larger = std::make_unique< char[] >(capacity);
        std::copy_n(buffer.get(), size, larger.get());
        buffer.swap(larger);
      }
      buffer[size++] = ch;
    }
    buffer[size] = '\0';
    return buffer;
  }

  char *copyRepeated(char *result, const char *source) noexcept
  {
    unsigned char counts[UCHAR_MAX + 1] = {};
    for (const char *p = source; *p != '\0'; ++p) {
      const auto index = static_cast< unsigned char >(*p);
      if (counts[index] < 2) {
        ++counts[index];
      }
    }

    char *next = result;
    for (const char *p = source; *p != '\0'; ++p) {
      const auto index = static_cast< unsigned char >(*p);
      if (counts[index] == 2) {
        *next++ = *p;
        counts[index] = 0;
      }
    }
    *next = '\0';
    return result;
  }

}

int main()
{
  try {
    const auto source = mukhametdinov::readLine(std::cin);
    if (std::cin.bad() || (std::cin.eof() && source[0] == '\0')) {
      std::cerr << "Input error\n";
      return 1;
    }
    const auto result = std::make_unique< char[] >(UCHAR_MAX + 1);
    std::cout << mukhametdinov::copyRepeated(result.get(), source.get()) << '\n';
  } catch (const std::bad_alloc &) {
    std::cerr << "Not enough memory\n";
    return 1;
  }
  return 0;
}
