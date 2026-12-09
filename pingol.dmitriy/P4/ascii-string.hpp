#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>
#include <iosfwd>

namespace pingol
{
  class AsciiString
  {
  public:
    AsciiString();
    AsciiString(const char * str);
    AsciiString(const AsciiString & other);
    AsciiString(AsciiString && other) noexcept;
    ~AsciiString();

    AsciiString & operator=(const AsciiString & other);
    AsciiString & operator=(AsciiString && other) noexcept;

    void pushBack(char ch);
    void insert(size_t pos, char ch);
    void erase(size_t pos);

    char & operator[](size_t index) noexcept;
    const char & operator[](size_t index) const noexcept;

    const char * cStr() const noexcept;
    char * data() noexcept;
    const char * data() const noexcept;

    size_t size() const noexcept;
    size_t capacity() const noexcept;
    bool empty() const noexcept;

  private:
    char * data_;
    size_t size_;
    size_t capacity_;

    void grow();
  };

  using DelimPred = bool (*)(char);

  bool isSpaceDelim(char ch);
  std::istream & readWord(std::istream & in, AsciiString & out_word, DelimPred is_delim);
  AsciiString * readWords(std::istream & in, size_t & out_count, DelimPred is_delim);
}

#endif
