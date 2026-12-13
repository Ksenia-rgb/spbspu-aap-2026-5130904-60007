#include "ascii_string.hpp"

#include <new>

namespace krasilov
{
  namespace
  {
    constexpr std::size_t DEFAULT_CAP = 16;
  }

  AsciiString::AsciiString() :
    AsciiString(DEFAULT_CAP)
  {}

  AsciiString::AsciiString(std::size_t initial_cap) :
    data_(nullptr),
    size_(0),
    cap_(initial_cap == 0 ? DEFAULT_CAP : initial_cap)
  {
    data_ = new (std::nothrow) char[cap_];
    if (data_ != nullptr)
    {
      data_[0] = '\0';
    }
  }

  AsciiString::AsciiString(const AsciiString & other) :
    data_(nullptr),
    size_(other.size_),
    cap_(other.cap_)
  {
    if (other.data_ != nullptr && cap_ > 0)
    {
      data_ = new (std::nothrow) char[cap_];
      if (data_ != nullptr)
      {
        for (std::size_t i{0}; i <= size_; ++i)
        {
          data_[i] = other.data_[i];
        }
      }
    }
  }

  AsciiString::AsciiString(AsciiString && other) noexcept :
    data_(other.data_),
    size_(other.size_),
    cap_(other.cap_)
  {
    other.data_ = nullptr;
    other.size_ = 0;
    other.cap_ = 0;
  }

  AsciiString::~AsciiString()
  {
    delete[] data_;
  }

  AsciiString & AsciiString::operator=(const AsciiString & other)
  {
    if (this == &other)
    {
      return *this;
    }
    char * new_buf{nullptr};
    if (other.data_ != nullptr && other.cap_ > 0)
    {
      new_buf = new (std::nothrow) char[other.cap_];
      if (new_buf == nullptr)
      {
        return *this;
      }
      for (std::size_t i{0}; i <= other.size_; ++i)
      {
        new_buf[i] = other.data_[i];
      }
    }
    delete[] data_;
    data_ = new_buf;
    size_ = other.size_;
    cap_ = other.cap_;
    return *this;
  }

  AsciiString & AsciiString::operator=(AsciiString && other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }
    delete[] data_;
    data_ = other.data_;
    size_ = other.size_;
    cap_ = other.cap_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.cap_ = 0;
    return *this;
  }

  void AsciiString::grow(std::size_t min_cap)
  {
    std::size_t next_cap{cap_ == 0 ? DEFAULT_CAP : cap_};
    while (next_cap < min_cap)
    {
      next_cap *= 2;
    }
    char * const next_buf{new (std::nothrow) char[next_cap]};
    if (next_buf == nullptr)
    {
      delete[] data_;
      data_ = nullptr;
      size_ = 0;
      cap_ = 0;
      return;
    }
    if (data_ != nullptr)
    {
      for (std::size_t i{0}; i < size_; ++i)
      {
        next_buf[i] = data_[i];
      }
    }
    next_buf[size_] = '\0';
    delete[] data_;
    data_ = next_buf;
    cap_ = next_cap;
  }

  void AsciiString::pushBack(char ch)
  {
    if (data_ == nullptr)
    {
      grow(DEFAULT_CAP);
      if (data_ == nullptr)
      {
        return;
      }
    }
    if (size_ + 1 >= cap_)
    {
      grow(cap_ * 2);
      if (data_ == nullptr)
      {
        return;
      }
    }
    data_[size_] = ch;
    ++size_;
    data_[size_] = '\0';
  }

  void AsciiString::insert(std::size_t pos, char ch)
  {
    if (pos > size_)
    {
      pos = size_;
    }
    if (data_ == nullptr || size_ + 1 >= cap_)
    {
      grow(cap_ == 0 ? DEFAULT_CAP : cap_ * 2);
      if (data_ == nullptr)
      {
        return;
      }
    }
    for (std::size_t i{size_ + 1}; i > pos; --i)
    {
      data_[i] = data_[i - 1];
    }
    data_[pos] = ch;
    ++size_;
  }

  void AsciiString::erase(std::size_t pos)
  {
    if (data_ == nullptr || pos >= size_)
    {
      return;
    }
    for (std::size_t i{pos}; i < size_; ++i)
    {
      data_[i] = data_[i + 1];
    }
    --size_;
  }

  void AsciiString::clear()
  {
    size_ = 0;
    if (data_ != nullptr)
    {
      data_[0] = '\0';
    }
  }

  char & AsciiString::operator[](std::size_t idx)
  {
    return data_[idx];
  }

  const char & AsciiString::operator[](std::size_t idx) const
  {
    return data_[idx];
  }

  const char * AsciiString::c_str() const noexcept
  {
    return data_ == nullptr ? "" : data_;
  }

  const char * AsciiString::data() const noexcept
  {
    return data_;
  }

  std::size_t AsciiString::size() const noexcept
  {
    return size_;
  }

  std::size_t AsciiString::capacity() const noexcept
  {
    return cap_;
  }
}
