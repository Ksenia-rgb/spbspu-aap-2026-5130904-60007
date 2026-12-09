#include "ascii-string.hpp"
#include <cctype>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <utility>

pingol::AsciiString::AsciiString():
  data_(new char[16]),
  size_(0),
  capacity_(16)
{
  data_[0] = '\0';
}

pingol::AsciiString::AsciiString(const char * str):
  data_(nullptr),
  size_(0),
  capacity_(0)
{
  size_t len = (str != nullptr) ? std::strlen(str) : 0;
  capacity_ = (len + 1 > 16) ? (len + 1) : 16;
  data_ = new char[capacity_];
  if (len > 0)
  {
    std::memcpy(data_, str, len);
  }
  size_ = len;
  data_[size_] = '\0';
}

pingol::AsciiString::AsciiString(const AsciiString & other):
  data_(new char[other.capacity_]),
  size_(other.size_),
  capacity_(other.capacity_)
{
  std::memcpy(data_, other.data_, size_ + 1);
}

pingol::AsciiString::AsciiString(AsciiString && other) noexcept:
  data_(other.data_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.data_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

pingol::AsciiString::~AsciiString()
{
  delete[] data_;
}

pingol::AsciiString & pingol::AsciiString::operator=(const AsciiString & other)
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

pingol::AsciiString & pingol::AsciiString::operator=(AsciiString && other) noexcept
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

void pingol::AsciiString::grow()
{
  size_t new_cap = (capacity_ > 0) ? (capacity_ * 2) : 16;
  char * new_data = new char[new_cap];
  if (size_ > 0 && data_ != nullptr)
  {
    std::memcpy(new_data, data_, size_);
  }
  new_data[size_] = '\0';
  delete[] data_;
  data_ = new_data;
  capacity_ = new_cap;
}

void pingol::AsciiString::pushBack(char ch)
{
  if (size_ + 1 >= capacity_)
  {
    grow();
  }
  data_[size_] = ch;
  ++size_;
  data_[size_] = '\0';
}

void pingol::AsciiString::insert(size_t pos, char ch)
{
  if (pos > size_)
  {
    throw std::out_of_range("Insert position out of range");
  }
  if (size_ + 1 >= capacity_)
  {
    grow();
  }
  for (size_t i = size_ + 1; i > pos; --i)
  {
    data_[i] = data_[i - 1];
  }
  data_[pos] = ch;
  ++size_;
}

void pingol::AsciiString::erase(size_t pos)
{
  if (pos >= size_)
  {
    throw std::out_of_range("Erase position out of range");
  }
  for (size_t i = pos; i < size_; ++i)
  {
    data_[i] = data_[i + 1];
  }
  --size_;
}

char & pingol::AsciiString::operator[](size_t index) noexcept
{
  return data_[index];
}

const char & pingol::AsciiString::operator[](size_t index) const noexcept
{
  return data_[index];
}

const char * pingol::AsciiString::cStr() const noexcept
{
  return (data_ != nullptr) ? data_ : "";
}

char * pingol::AsciiString::data() noexcept
{
  return data_;
}

const char * pingol::AsciiString::data() const noexcept
{
  return data_;
}

size_t pingol::AsciiString::size() const noexcept
{
  return size_;
}

size_t pingol::AsciiString::capacity() const noexcept
{
  return capacity_;
}

bool pingol::AsciiString::empty() const noexcept
{
  return size_ == 0;
}

bool pingol::isSpaceDelim(char ch)
{
  unsigned char uch = static_cast< unsigned char >(ch);
  return std::isspace(uch) != 0 && ch != '\n';
}

std::istream & pingol::readWord(std::istream & in, AsciiString & out_word, DelimPred is_delim)
{
  out_word = AsciiString();
  char ch = '\0';
  in >> std::noskipws;

  while (in.get(ch))
  {
    if (ch == '\n')
    {
      in.unget();
      break;
    }
    if (!is_delim(ch))
    {
      out_word.pushBack(ch);
      break;
    }
  }

  while (in.get(ch))
  {
    if (ch == '\n')
    {
      in.unget();
      break;
    }
    if (is_delim(ch))
    {
      break;
    }
    out_word.pushBack(ch);
  }

  return in;
}

pingol::AsciiString * pingol::readWords(std::istream & in, size_t & out_count, DelimPred is_delim)
{
  out_count = 0;
  AsciiString * words = nullptr;
  char ch = '\0';
  in >> std::noskipws;

  while (in.peek() != std::char_traits< char >::eof())
  {
    if (in.peek() == '\n')
    {
      in.get(ch);
      break;
    }

    AsciiString word;
    readWord(in, word, is_delim);
    if (!word.empty())
    {
      AsciiString * next_words = nullptr;
      try
      {
        next_words = new AsciiString[out_count + 1];
        for (size_t i = 0; i < out_count; ++i)
        {
          next_words[i] = std::move(words[i]);
        }
        next_words[out_count] = std::move(word);
      }
      catch (...)
      {
        delete[] next_words;
        delete[] words;
        throw;
      }
      delete[] words;
      words = next_words;
      ++out_count;
    }
  }

  return words;
}
