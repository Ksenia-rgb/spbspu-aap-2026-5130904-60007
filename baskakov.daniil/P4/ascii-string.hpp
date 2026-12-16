#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>
#include <istream>

namespace baskakov {
  class AsciiString {
  public:
    AsciiString();
    AsciiString(const char* str);
    AsciiString(const AsciiString& other);
    AsciiString(AsciiString&& other) noexcept;
    ~AsciiString();

    AsciiString& operator=(const AsciiString& other);
    AsciiString& operator=(AsciiString&& other) noexcept;

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;

    void reserve(std::size_t new_cap);
    void clear() noexcept;

    void insert(std::size_t pos, char ch);
    void insert(std::size_t pos, const char* str);
    void pushBack(char ch);
    void erase(std::size_t pos, std::size_t count = 1);

    char& operator[](std::size_t index) noexcept;
    const char& operator[](std::size_t index) const noexcept;
    char& at(std::size_t index);
    const char& at(std::size_t index) const;

    const char* c_str() const noexcept;
    const char* data() const noexcept;

    void swap(AsciiString& other) noexcept;

  private:
    char* data_;
    std::size_t size_;
    std::size_t capacity_;
  };

  std::istream& readLine(std::istream& in, AsciiString& str, char delim);
  std::istream& readLine(std::istream& in, AsciiString& str);
  char* readLine(std::istream& in);
}

#endif
