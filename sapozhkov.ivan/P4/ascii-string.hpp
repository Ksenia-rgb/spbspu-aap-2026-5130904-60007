#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP
#include <cstddef>

namespace sapozhkov
{
  class AsciiString
  {
  public:
    AsciiString() noexcept;
    explicit AsciiString(const char* str);
    AsciiString(const AsciiString& other);
    AsciiString(AsciiString&& other) noexcept;
    AsciiString& operator=(const AsciiString& other);
    AsciiString& operator=(AsciiString&& other) noexcept;
    ~AsciiString();

    void insert(size_t pos, char c);
    void insert(size_t pos, const char* str);
    void erase(size_t pos, size_t count);
    void pushBack(char c);
    void clear() noexcept;

    char& operator[](size_t index);
    const char& operator[](size_t index) const;
    char* data() noexcept;
    const char* data() const noexcept;
    const char* cStr() const noexcept;
    size_t size() const noexcept;
    size_t capacity() const noexcept;
    bool empty() const noexcept;
  private:
    char* data_;
    size_t size_;
    size_t capacity_;
    void swap(AsciiString& other) noexcept;
    void grow(size_t required);
  };
}

#endif
