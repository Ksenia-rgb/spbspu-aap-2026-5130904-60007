#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>

namespace krasilov
{
  class AsciiString
  {
  public:
    AsciiString();
    explicit AsciiString(std::size_t initial_cap);
    AsciiString(const AsciiString & other);
    AsciiString(AsciiString && other) noexcept;
    ~AsciiString();

    AsciiString & operator=(const AsciiString & other);
    AsciiString & operator=(AsciiString && other) noexcept;

    void pushBack(char ch);
    void insert(std::size_t pos, char ch);
    void erase(std::size_t pos);
    void clear();

    char & operator[](std::size_t idx);
    const char & operator[](std::size_t idx) const;

    const char * c_str() const noexcept;
    const char * data() const noexcept;
    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;

  private:
    char * data_;
    std::size_t size_;
    std::size_t cap_;

    void grow(std::size_t min_cap);
  };
}

#endif
