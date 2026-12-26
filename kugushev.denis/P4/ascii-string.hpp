#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>

namespace kugushev {
  constexpr int memerr = 1;
  constexpr int inputerr = 2;

  class AString {
  public:
    AString() noexcept = default;
    AString(const AString& other);
    AString(AString&& other) noexcept;
    ~AString();
    AString& operator=(const AString& other);
    AString& operator=(AString&& other) noexcept;

    int insert(std::size_t index, char c);
    void erase(std::size_t index);
    char& operator[](std::size_t index) noexcept;
    const char& operator[](std::size_t index) const noexcept;
    char* data() noexcept;
    const char* data() const noexcept;
    const char* cStr() const noexcept;
    std::size_t size() const noexcept;

  private:
    void swap(AString& other) noexcept;

    char* buf_ = nullptr;
    char empty_[1]{};
    std::size_t size_ = 0;
    std::size_t cap_ = 0;
  };
}

#endif
