#include "ascii-string.hpp"

#include <cstring>
#include <utility>
#include "array-growth.hpp"

namespace kugushev {
  AString::AString(const AString& other)
  {
    if (other.size_ != 0) {
      size_ = other.size_;
      cap_ = size_ + 1;
      buf_ = new char[cap_];
      std::memcpy(buf_, other.cStr(), cap_);
    }
  }

  AString::AString(AString&& other) noexcept
  {
    swap(other);
  }

  AString::~AString()
  {
    delete[] buf_;
  }

  AString& AString::operator=(const AString& other)
  {
    if (this != &other) {
      AString copy(other);
      swap(copy);
    }
    return *this;
  }

  AString& AString::operator=(AString&& other) noexcept
  {
    if (this != &other) {
      AString moved(std::move(other));
      swap(moved);
    }
    return *this;
  }

  void AString::swap(AString& other) noexcept
  {
    std::swap(buf_, other.buf_);
    std::swap(size_, other.size_);
    std::swap(cap_, other.cap_);
  }

  int AString::insert(std::size_t index, char c)
  {
    if (index > size_) {
      return inputerr;
    }
    constexpr unsigned char max_ascii = 127;
    if (c == '\0' || static_cast< unsigned char >(c) > max_ascii) {
      return inputerr;
    }
    if (size_ + 1 >= cap_ && !growCharacters(buf_, size_, cap_)) {
      return memerr;
    }
    for (std::size_t i = size_; i > index; --i) {
      buf_[i] = buf_[i - 1];
    }
    buf_[index] = c;
    size_ = size_ + 1;
    buf_[size_] = '\0';
    return 0;
  }

  void AString::erase(std::size_t index)
  {
    if (index >= size_) {
      return;
    }
    for (std::size_t i = index; i < size_; ++i) {
      buf_[i] = buf_[i + 1];
    }
    size_ = size_ - 1;
  }

  char& AString::operator[](std::size_t index) noexcept
  {
    return data()[index];
  }

  const char& AString::operator[](std::size_t index) const noexcept
  {
    return data()[index];
  }

  char* AString::data() noexcept
  {
    return buf_ ? buf_ : empty_;
  }

  const char* AString::data() const noexcept
  {
    return buf_ ? buf_ : empty_;
  }

  const char* AString::cStr() const noexcept
  {
    return data();
  }

  std::size_t AString::size() const noexcept
  {
    return size_;
  }
}
