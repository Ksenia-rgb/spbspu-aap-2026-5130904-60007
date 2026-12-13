#include "ascii-string.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace shibaev {
  AsciiString::AsciiString() noexcept:
    data_(nullptr),
    size_(0)
  {}

  AsciiString::AsciiString(const AsciiString &other):
    data_(new char[other.size_ + 1]),
    size_(other.size_)
  {
    std::copy_n(other.data(), size_ + 1, data_);
  }

  AsciiString::AsciiString(AsciiString &&other) noexcept:
    data_(other.data_),
    size_(other.size_)
  {
    other.data_ = nullptr;
    other.size_ = 0;
  }

  AsciiString::~AsciiString()
  {
    delete[] data_;
  }

  AsciiString &AsciiString::operator=(const AsciiString &other)
  {
    AsciiString temp(other);
    std::swap(data_, temp.data_);
    std::swap(size_, temp.size_);
    return *this;
  }

  AsciiString &AsciiString::operator=(AsciiString &&other) noexcept
  {
    AsciiString temp(std::move(other));
    std::swap(data_, temp.data_);
    std::swap(size_, temp.size_);
    return *this;
  }

  void AsciiString::insert(std::size_t index, char ch)
  {
    if (index > size_) {
      throw std::out_of_range("Index out of range");
    }

    char *const temp = new char[size_ + 2];
    const char *const old = data();
    std::copy_n(old, index, temp);
    temp[index] = ch;
    std::copy_n(old + index, size_ - index + 1, temp + index + 1);

    delete[] data_;
    data_ = temp;
    ++size_;
  }

  void AsciiString::erase(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }

    for (std::size_t i = index; i < size_; ++i) {
      data_[i] = data_[i + 1];
    }
    --size_;
  }

  char &AsciiString::operator[](std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return data_[index];
  }

  const char &AsciiString::operator[](std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return data_[index];
  }

  const char *AsciiString::data() const noexcept
  {
    return data_ ? data_ : "";
  }

  std::size_t AsciiString::size() const noexcept
  {
    return size_;
  }
}
