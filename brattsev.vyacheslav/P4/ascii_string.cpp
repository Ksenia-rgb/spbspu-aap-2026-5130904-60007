#include "ascii_string.hpp"

#include <stdexcept>

namespace
{
  constexpr std::size_t INITIAL_CAPACITY = 16;
  constexpr std::size_t CAPACITY_MULTIPLIER = 2;
  constexpr char NULL_CHAR = '\0';
}

brattsev::AsciiString::AsciiString():
  data_(nullptr),
  size_(0),
  capacity_(0)
{}

brattsev::AsciiString::AsciiString(const char* str):
  data_(nullptr),
  size_(0),
  capacity_(0)
{
  if (str == nullptr)
  {
    return;
  }
  std::size_t len = 0;
  while (str[len] != NULL_CHAR)
  {
    ++len;
  }
  if (len > 0)
  {
    ensureCapacity(len);
    for (std::size_t i = 0; i < len; ++i)
    {
      data_[i] = str[i];
    }
    size_ = len;
    data_[size_] = NULL_CHAR;
  }
}

brattsev::AsciiString::AsciiString(const AsciiString& other):
  data_(nullptr),
  size_(0),
  capacity_(0)
{
  if (other.size_ > 0)
  {
    ensureCapacity(other.size_);
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      data_[i] = other.data_[i];
    }
    size_ = other.size_;
    data_[size_] = NULL_CHAR;
  }
}

brattsev::AsciiString::AsciiString(AsciiString&& other) noexcept:
  data_(other.data_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.data_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

brattsev::AsciiString& brattsev::AsciiString::operator=(const AsciiString& other)
{
  if (this != &other)
  {
    AsciiString temp(other);
    swap(temp);
  }
  return *this;
}

brattsev::AsciiString& brattsev::AsciiString::operator=(AsciiString&& other) noexcept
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

brattsev::AsciiString::~AsciiString()
{
  delete[] data_;
}

void brattsev::AsciiString::clear() noexcept
{
  size_ = 0;
  if (data_ != nullptr)
  {
    data_[0] = NULL_CHAR;
  }
}

void brattsev::AsciiString::insert(std::size_t pos, char ch)
{
  if (pos > size_)
  {
    throw std::out_of_range("Position out of range");
  }
  ensureCapacity(size_ + 1);
  for (std::size_t i = size_; i > pos; --i)
  {
    data_[i] = data_[i - 1];
  }
  data_[pos] = ch;
  ++size_;
  data_[size_] = NULL_CHAR;
}

void brattsev::AsciiString::insert(std::size_t pos, const char* str)
{
  if (pos > size_)
  {
    throw std::out_of_range("Position out of range");
  }
  if (str == nullptr || str[0] == NULL_CHAR)
  {
    return;
  }
  std::size_t len = 0;
  while (str[len] != NULL_CHAR)
  {
    ++len;
  }
  ensureCapacity(size_ + len);
  for (std::size_t i = size_; i > pos; --i)
  {
    data_[i + len - 1] = data_[i - 1];
  }
  for (std::size_t i = 0; i < len; ++i)
  {
    data_[pos + i] = str[i];
  }
  size_ += len;
  data_[size_] = NULL_CHAR;
}

void brattsev::AsciiString::erase(std::size_t pos, std::size_t count)
{
  if (pos > size_)
  {
    throw std::out_of_range("Position out of range");
  }
  const std::size_t available = size_ - pos;
  const std::size_t to_remove = (count < available) ? count : available;
  for (std::size_t i = pos; i + to_remove < size_; ++i)
  {
    data_[i] = data_[i + to_remove];
  }
  size_ -= to_remove;
  data_[size_] = NULL_CHAR;
}

char& brattsev::AsciiString::operator[](std::size_t index) noexcept
{
  return data_[index];
}

const char& brattsev::AsciiString::operator[](std::size_t index) const noexcept
{
  return data_[index];
}

const char* brattsev::AsciiString::cStr() const noexcept
{
  return (data_ != nullptr) ? data_ : "";
}

const char* brattsev::AsciiString::data() const noexcept
{
  return data_;
}

std::size_t brattsev::AsciiString::size() const noexcept
{
  return size_;
}

bool brattsev::AsciiString::empty() const noexcept
{
  return size_ == 0;
}

void brattsev::AsciiString::ensureCapacity(std::size_t needed)
{
  const std::size_t required = needed + 1;
  if (required <= capacity_)
  {
    return;
  }
  std::size_t new_capacity = (capacity_ == 0) ? INITIAL_CAPACITY : capacity_ * CAPACITY_MULTIPLIER;
  while (new_capacity < required)
  {
    new_capacity *= CAPACITY_MULTIPLIER;
  }
  char* const new_data = new char[new_capacity];
  for (std::size_t i = 0; i < size_; ++i)
  {
    new_data[i] = data_[i];
  }
  new_data[size_] = NULL_CHAR;
  delete[] data_;
  data_ = new_data;
  capacity_ = new_capacity;
}

void brattsev::AsciiString::swap(AsciiString& other) noexcept
{
  char* const tmp_data = data_;
  data_ = other.data_;
  other.data_ = tmp_data;
  const std::size_t tmp_size = size_;
  size_ = other.size_;
  other.size_ = tmp_size;
  const std::size_t tmp_capacity = capacity_;
  capacity_ = other.capacity_;
  other.capacity_ = tmp_capacity;
}
