#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>

namespace chinikov
{
  class AsciiString
  {
  public:
    AsciiString();
    explicit AsciiString(const char* str);
    AsciiString(const AsciiString& other);
    AsciiString(AsciiString&& other) noexcept;
    AsciiString& operator=(const AsciiString& other);
    AsciiString& operator=(AsciiString&& other) noexcept;
    ~AsciiString();

    void pushBack(char ch);
    void insert(std::size_t pos, char ch);
    void insert(std::size_t pos, const char* str);
    void erase(std::size_t pos, std::size_t count = 1);
    void clear() noexcept;

    char& operator[](std::size_t index);
    const char& operator[](std::size_t index) const;

    const char* cStr() const noexcept;
    const char* data() const noexcept;
    char* data() noexcept;

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;

  private:
    char* data_;
    std::size_t size_;
    std::size_t capacity_;

    void ensureCapacity(std::size_t min_capacity);
  };
}

#endif
