#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>

namespace brattsev
{
  class AsciiString
  {
  public:
    AsciiString();
    AsciiString(const char* str);
    AsciiString(const AsciiString& other);
    AsciiString(AsciiString&& other) noexcept;
    AsciiString& operator=(const AsciiString& other);
    AsciiString& operator=(AsciiString&& other) noexcept;
    ~AsciiString();

    void clear() noexcept;
    void insert(std::size_t pos, char ch);
    void insert(std::size_t pos, const char* str);
    void erase(std::size_t pos, std::size_t count);
    char& operator[](std::size_t index) noexcept;
    const char& operator[](std::size_t index) const noexcept;
    const char* c_str() const noexcept;
    const char* data() const noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    void ensureCapacity(std::size_t needed);
    void swap(AsciiString& other) noexcept;

    char* data_;
    std::size_t size_;
    std::size_t capacity_;
  };
}

#endif
