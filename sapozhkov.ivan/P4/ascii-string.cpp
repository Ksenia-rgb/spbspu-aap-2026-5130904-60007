#include "ascii-string.hpp"
#include <cstring>
#include <functional>
#include <stdexcept>
#include <utility>
#include "expand.hpp"

namespace sapozhkov
{
  AsciiString::AsciiString() noexcept:
    data_(nullptr),
    size_(0),
    capacity_(0)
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
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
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
    std::swap(capacity_, other.capacity_);
  }

  void AsciiString::grow(size_t required)
  {
    if (required <= capacity_)
    {
      return;
    }
    const size_t doubled = capacity_ * 2;
    const size_t capacity = doubled > required ? doubled : required;
    char* const result = expand(data_, size_, capacity);
    delete[] data_;
    data_ = result;
    capacity_ = capacity;
  }

  void AsciiString::insert(size_t pos, const char* str)
  {
    if (pos > size_)
    {
      throw std::out_of_range("position out of range");
    }
    const std::less< const char* > less;
    if (data_ != nullptr && !less(str, data_) && less(str, data_ + capacity_))
    {
      const AsciiString copy(str);
      insert(pos, copy.cStr());
      return;
    }
    const size_t count = std::strlen(str);
    grow(size_ + count + 1);
    for (size_t i = size_; i > pos; --i)
    {
      data_[i - 1 + count] = data_[i - 1];
    }
    for (size_t i = 0; i < count; ++i)
    {
      data_[pos + i] = str[i];
    }
    size_ += count;
    data_[size_] = '\0';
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
    size_ = 0;
    if (data_ != nullptr)
    {
      data_[0] = '\0';
    }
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

  size_t AsciiString::capacity() const noexcept
  {
    return capacity_;
  }

  bool AsciiString::empty() const noexcept
  {
    return size_ == 0;
  }
}
