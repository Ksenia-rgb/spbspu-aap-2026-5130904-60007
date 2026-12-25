#include "ascii_string.hpp"

#include <new>
#include <stdexcept>
#include <utility>

#include "array_utils.hpp"

namespace chinikov
{
  namespace detail
  {
    constexpr std::size_t default_initial_capacity = 16;

    std::size_t rawLength(const char* str) noexcept
    {
      if (!str)
      {
        return 0;
      }
      std::size_t len = 0;
      while (str[len] != '\0')
      {
        ++len;
      }
      return len;
    }
  }

  AsciiString::AsciiString():
    data_{new char[detail::default_initial_capacity]},
    size_{0},
    capacity_{detail::default_initial_capacity}
  {
    data_[0] = '\0';
  }

  AsciiString::AsciiString(const char* str):
    data_{nullptr},
    size_{detail::rawLength(str)},
    capacity_{size_ + 1 > detail::default_initial_capacity ? size_ + 1 : detail::default_initial_capacity}
  {
    data_ = new char[capacity_];
    for (std::size_t i = 0; i < size_; ++i)
    {
      data_[i] = str[i];
    }
    data_[size_] = '\0';
  }

  AsciiString::AsciiString(const AsciiString& other):
    data_{new char[other.capacity_ > 0 ? other.capacity_ : detail::default_initial_capacity]},
    size_{other.size_},
    capacity_{other.capacity_ > 0 ? other.capacity_ : detail::default_initial_capacity}
  {
    if (other.data_)
    {
      for (std::size_t i = 0; i <= size_; ++i)
      {
        data_[i] = other.data_[i];
      }
    }
    else
    {
      data_[0] = '\0';
    }
  }

  AsciiString::AsciiString(AsciiString&& other) noexcept:
    data_{other.data_},
    size_{other.size_},
    capacity_{other.capacity_}
  {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  AsciiString& AsciiString::operator=(const AsciiString& other)
  {
    if (this != &other)
    {
      AsciiString temp(other);
      std::swap(data_, temp.data_);
      std::swap(size_, temp.size_);
      std::swap(capacity_, temp.capacity_);
    }
    return *this;
  }

  AsciiString& AsciiString::operator=(AsciiString&& other) noexcept
  {
    if (this != &other)
    {
      delete[] data_;
      data_ = other.data_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.data_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  AsciiString::~AsciiString()
  {
    delete[] data_;
  }

  void AsciiString::ensureCapacity(std::size_t min_capacity)
  {
    if (min_capacity <= capacity_)
    {
      return;
    }
    std::size_t new_capacity = capacity_ == 0 ? detail::default_initial_capacity : capacity_;
    while (new_capacity < min_capacity)
    {
      new_capacity *= 2;
    }
    char* const new_data = expandCharBuffer(data_, size_, new_capacity);
    if (!new_data)
    {
      throw std::bad_alloc();
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
  }

  void AsciiString::pushBack(char ch)
  {
    ensureCapacity(size_ + 2);
    data_[size_] = ch;
    ++size_;
    data_[size_] = '\0';
  }

  void AsciiString::insert(std::size_t pos, char ch)
  {
    if (pos > size_)
    {
      throw std::out_of_range("Insert position out of range");
    }
    ensureCapacity(size_ + 2);
    for (std::size_t i = size_; i > pos; --i)
    {
      data_[i] = data_[i - 1];
    }
    data_[pos] = ch;
    ++size_;
    data_[size_] = '\0';
  }

  void AsciiString::insert(std::size_t pos, const char* str)
  {
    if (pos > size_)
    {
      throw std::out_of_range("Insert position out of range");
    }
    const std::size_t add_len = detail::rawLength(str);
    if (add_len == 0)
    {
      return;
    }
    ensureCapacity(size_ + add_len + 1);
    for (std::size_t i = size_; i > pos; --i)
    {
      data_[i + add_len - 1] = data_[i - 1];
    }
    for (std::size_t i = 0; i < add_len; ++i)
    {
      data_[pos + i] = str[i];
    }
    size_ += add_len;
    data_[size_] = '\0';
  }

  void AsciiString::erase(std::size_t pos, std::size_t count)
  {
    if (pos > size_)
    {
      throw std::out_of_range("Erase position out of range");
    }
    const std::size_t actual_count = (count > size_ - pos) ? (size_ - pos) : count;
    for (std::size_t i = pos; i + actual_count <= size_; ++i)
    {
      data_[i] = data_[i + actual_count];
    }
    size_ -= actual_count;
  }

  void AsciiString::clear() noexcept
  {
    size_ = 0;
    if (data_)
    {
      data_[0] = '\0';
    }
  }

  char& AsciiString::operator[](std::size_t index)
  {
    return data_[index];
  }

  const char& AsciiString::operator[](std::size_t index) const
  {
    return data_[index];
  }

  const char* AsciiString::cStr() const noexcept
  {
    return data_ ? data_ : "";
  }

  const char* AsciiString::data() const noexcept
  {
    return data_;
  }

  char* AsciiString::data() noexcept
  {
    return data_;
  }

  std::size_t AsciiString::size() const noexcept
  {
    return size_;
  }

  std::size_t AsciiString::capacity() const noexcept
  {
    return capacity_;
  }

  bool AsciiString::empty() const noexcept
  {
    return size_ == 0;
  }
}
