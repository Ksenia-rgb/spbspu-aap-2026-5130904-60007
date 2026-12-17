#include "ascii-string.hpp"
#include <cstring>
#include <stdexcept>
#include <utility>
#include "expand.hpp"

namespace sapozhkov
{
  AsciiString::AsciiString() noexcept:
    data_(nullptr),
    size_(0)
  {}

  AsciiString::AsciiString(const char* str):
    AsciiString()
  {
    insert(0, str);
  }

  AsciiString::AsciiString(const AsciiString& other):
    AsciiString()
  {
    insert(0, other.cStr());
  }

  AsciiString::AsciiString(AsciiString&& other) noexcept:
    data_(other.data_),
    size_(other.size_)
  {
    other.data_ = nullptr;
    other.size_ = 0;
  }

  AsciiString& AsciiString::operator=(const AsciiString& other)
  {
    AsciiString copy(other);
    swap(copy);
    return *this;
  }

  AsciiString& AsciiString::operator=(AsciiString&& other) noexcept
  {
    swap(other);
    return *this;
  }

  AsciiString::~AsciiString()
  {
    delete[] data_;
  }

  void AsciiString::swap(AsciiString& other) noexcept
  {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
  }

  void AsciiString::insert(size_t pos, const char* str)
  {
    if (pos > size_)
    {
      throw std::out_of_range("position out of range");
    }
    const size_t count = std::strlen(str);
    char* const result = expand(data_, pos, size_ + count + 1);
    for (size_t i = 0; i < count; ++i)
    {
      result[pos + i] = str[i];
    }
    for (size_t i = pos; i < size_; ++i)
    {
      result[i + count] = data_[i];
    }
    result[size_ + count] = '\0';
    delete[] data_;
    data_ = result;
    size_ += count;
  }

  void AsciiString::insert(size_t pos, char c)
  {
    const char str[] = {c, '\0'};
    insert(pos, str);
  }

  void AsciiString::pushBack(char c)
  {
    insert(size_, c);
  }

  void AsciiString::erase(size_t pos, size_t count)
  {
    if (pos > size_)
    {
      throw std::out_of_range("position out of range");
    }
    const size_t removed = count < size_ - pos ? count : size_ - pos;
    if (removed == 0)
    {
      return;
    }
    for (size_t i = pos + removed; i <= size_; ++i)
    {
      data_[i - removed] = data_[i];
    }
    size_ -= removed;
  }

  void AsciiString::clear() noexcept
  {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
  }

  char& AsciiString::operator[](size_t index)
  {
    return data_[index];
  }

  const char& AsciiString::operator[](size_t index) const
  {
    return data_[index];
  }

  char* AsciiString::data() noexcept
  {
    return data_;
  }

  const char* AsciiString::data() const noexcept
  {
    return data_;
  }

  const char* AsciiString::cStr() const noexcept
  {
    return data_ != nullptr ? data_ : "";
  }

  size_t AsciiString::size() const noexcept
  {
    return size_;
  }

  bool AsciiString::empty() const noexcept
  {
    return size_ == 0;
  }
}
