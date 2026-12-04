#include <cctype>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <new>
#include <stdexcept>
#include <utility>

namespace tsvetkov
{
  class String
  {
  public:
    String();
    String(std::size_t n, char c);
    String(const String& other);
    String(String&& other) noexcept;
    String& operator=(const String& other);
    String& operator=(String&& other) noexcept;
    ~String();

    void insert(std::size_t pos, char c);
    void insert(std::size_t pos, const char* str);
    void erase(std::size_t pos, std::size_t n);
    void pushBack(char c);
    void clear() noexcept;
    void reserve(std::size_t cap);
    std::size_t capacity() const noexcept;

    char& operator[](std::size_t i);
    const char& operator[](std::size_t i) const;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    const char* cStr() const noexcept;
    char* data() noexcept;
    const char* data() const noexcept;

  private:
    char* data_;
    std::size_t size_;
    std::size_t cap_;
  };

  std::istream& getline(std::istream& in, String& str);
  String* readWords(std::istream& in, std::size_t& n, int (*sep)(int));
  char* removeLatin(const char* src, char* dst) noexcept;
}

namespace
{
  int isSpace(int c)
  {
    return std::isspace(c);
  }
}

int main()
{
  std::size_t n = 0;
  tsvetkov::String* words = nullptr;
  try
  {
    words = tsvetkov::readWords(std::cin, n, isSpace);
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Недостаточно памяти\n";
    return 1;
  }
  if (n == 0 && std::cin.eof() && std::cin.gcount() == 0)
  {
    delete[] words;
    std::cerr << "Нет входных данных\n";
    return 3;
  }

  int code = 0;
  try
  {
    for (std::size_t i = 0; i < n; ++i)
    {
      tsvetkov::String result(words[i].size(), '\0');
      if (tsvetkov::removeLatin(words[i].cStr(), result.data()) == nullptr)
      {
        std::cerr << "Некорректный аргумент\n";
        code = 2;
        break;
      }
      std::cout << result.cStr() << "\n";
    }
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Недостаточно памяти\n";
    code = 1;
  }
  delete[] words;
  return code;
}

tsvetkov::String::String():
  data_(new char[1]),
  size_(0),
  cap_(1)
{
  data_[0] = '\0';
}

tsvetkov::String::String(std::size_t n, char c):
  data_(new char[n + 1]),
  size_(n),
  cap_(n + 1)
{
  for (std::size_t i = 0; i < n; ++i)
  {
    data_[i] = c;
  }
  data_[size_] = '\0';
}

tsvetkov::String::String(const String& other):
  data_(new char[other.size_ + 1]),
  size_(other.size_),
  cap_(other.size_ + 1)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    data_[i] = other.data_[i];
  }
  data_[size_] = '\0';
}

tsvetkov::String::String(String&& other) noexcept:
  data_(other.data_),
  size_(other.size_),
  cap_(other.cap_)
{
  other.data_ = nullptr;
  other.size_ = 0;
  other.cap_ = 0;
}

tsvetkov::String& tsvetkov::String::operator=(const String& other)
{
  if (this != &other)
  {
    String copy(other);
    *this = std::move(copy);
  }
  return *this;
}

tsvetkov::String& tsvetkov::String::operator=(String&& other) noexcept
{
  if (this != &other)
  {
    delete[] data_;
    data_ = other.data_;
    size_ = other.size_;
    cap_ = other.cap_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.cap_ = 0;
  }
  return *this;
}

tsvetkov::String::~String()
{
  delete[] data_;
}

void tsvetkov::String::reserve(std::size_t cap)
{
  if (cap <= cap_)
  {
    return;
  }
  char* const buf = new char[cap];
  for (std::size_t i = 0; i < size_; ++i)
  {
    buf[i] = data_[i];
  }
  buf[size_] = '\0';
  delete[] data_;
  data_ = buf;
  cap_ = cap;
}

std::size_t tsvetkov::String::capacity() const noexcept
{
  return cap_;
}

void tsvetkov::String::insert(std::size_t pos, const char* str)
{
  if (pos > size_)
  {
    throw std::out_of_range("Позиция за пределами строки");
  }
  const std::size_t n = std::strlen(str);
  if (size_ + n + 1 > cap_)
  {
    std::size_t cap = cap_ + cap_ / 2 + 1;
    if (cap < size_ + n + 1)
    {
      cap = size_ + n + 1;
    }
    reserve(cap);
  }
  for (std::size_t i = size_; i > pos; --i)
  {
    data_[i - 1 + n] = data_[i - 1];
  }
  for (std::size_t i = 0; i < n; ++i)
  {
    data_[pos + i] = str[i];
  }
  size_ += n;
  data_[size_] = '\0';
}

void tsvetkov::String::insert(std::size_t pos, char c)
{
  const char str[2] = {c, '\0'};
  insert(pos, str);
}

void tsvetkov::String::erase(std::size_t pos, std::size_t n)
{
  if (pos > size_)
  {
    throw std::out_of_range("Позиция за пределами строки");
  }
  if (n > size_ - pos)
  {
    n = size_ - pos;
  }
  for (std::size_t i = pos; i + n < size_; ++i)
  {
    data_[i] = data_[i + n];
  }
  size_ -= n;
  if (data_ != nullptr)
  {
    data_[size_] = '\0';
  }
}

void tsvetkov::String::pushBack(char c)
{
  insert(size_, c);
}

void tsvetkov::String::clear() noexcept
{
  size_ = 0;
  if (data_ != nullptr)
  {
    data_[0] = '\0';
  }
}

char& tsvetkov::String::operator[](std::size_t i)
{
  return data_[i];
}

const char& tsvetkov::String::operator[](std::size_t i) const
{
  return data_[i];
}

std::size_t tsvetkov::String::size() const noexcept
{
  return size_;
}

bool tsvetkov::String::empty() const noexcept
{
  return size_ == 0;
}

const char* tsvetkov::String::cStr() const noexcept
{
  return data_ != nullptr ? data_ : "";
}

char* tsvetkov::String::data() noexcept
{
  return data_;
}

const char* tsvetkov::String::data() const noexcept
{
  return data_;
}

std::istream& tsvetkov::getline(std::istream& in, String& str)
{
  str.clear();
  char c = 0;
  bool read = false;
  while (in.get(c))
  {
    read = true;
    if (c == '\n')
    {
      break;
    }
    str.pushBack(c);
  }
  if (read && in.eof())
  {
    in.clear(std::ios::eofbit);
  }
  return in;
}

tsvetkov::String* tsvetkov::readWords(std::istream& in, std::size_t& n, int (*sep)(int))
{
  n = 0;
  String* words = nullptr;
  String word;
  char c = 0;
  bool more = true;
  try
  {
    while (more)
    {
      more = static_cast< bool >(in.get(c)) && c != '\n';
      if (more && sep(static_cast< unsigned char >(c)) == 0)
      {
        word.pushBack(c);
      }
      else if (!word.empty())
      {
        String* const buf = new String[n + 1];
        for (std::size_t i = 0; i < n; ++i)
        {
          buf[i] = std::move(words[i]);
        }
        delete[] words;
        words = buf;
        words[n] = std::move(word);
        word = String();
        ++n;
      }
    }
  }
  catch (...)
  {
    delete[] words;
    throw;
  }
  return words;
}

char* tsvetkov::removeLatin(const char* src, char* dst) noexcept
{
  if (src == nullptr || dst == nullptr)
  {
    return nullptr;
  }
  std::size_t j = 0;
  for (std::size_t i = 0; src[i] != '\0'; ++i)
  {
    if (!std::isalpha(static_cast< unsigned char >(src[i])))
    {
      dst[j] = src[i];
      ++j;
    }
  }
  dst[j] = '\0';
  return dst;
}
