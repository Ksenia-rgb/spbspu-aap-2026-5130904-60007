#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <new>
#include <utility>

namespace kugushev {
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

  char* readline(std::size_t& length);
  int readline(std::istream& input, AString& line);
  char* uniteTwo(const char* a, const char* b, char* res) noexcept;

  constexpr int memerr = 1;
  constexpr int inputerr = 2;

  bool printResult(const AString& input)
  {
    const char* const second = "def ";
    const std::size_t extra = std::strlen(second) + 1;
    if (input.size() > std::numeric_limits< std::size_t >::max() - extra) {
      return false;
    }
    char* const result = new (std::nothrow) char[input.size() + extra];
    if (!result) {
      return false;
    }
    uniteTwo(input.cStr(), second, result);
    std::cout << result << "\n";
    delete[] result;
    return true;
  }
}

int main()
{
  kugushev::AString input;
  int error = kugushev::readline(std::cin, input);
  if (!error && !kugushev::printResult(input)) {
    error = kugushev::memerr;
  }
  if (error == kugushev::memerr) {
    std::cerr << "Not enough memory\n";
  } else if (error == kugushev::inputerr) {
    std::cerr << "Empty or invalid input\n";
  }
  return error;
}

namespace kugushev {
  constexpr std::size_t capacity = 16;
  constexpr std::size_t coef = 2;

  std::size_t nextCapacity(std::size_t cap)
  {
    if (cap > std::numeric_limits< std::size_t >::max() / coef) {
      return 0;
    }
    return cap == 0 ? capacity : cap * coef;
  }

  bool growCharacters(char*& buf, std::size_t size, std::size_t& cap)
  {
    const std::size_t next = nextCapacity(cap);
    if (next == 0) {
      return false;
    }
    char* const bigger = new (std::nothrow) char[next];
    if (!bigger) {
      return false;
    }
    for (std::size_t i = 0; i < size; ++i) {
      bigger[i] = buf[i];
    }
    delete[] buf;
    buf = bigger;
    cap = next;
    return true;
  }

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

int kugushev::readline(std::istream& input, AString& line)
{
  line = AString();
  char c = 0;
  while (input.get(c) && c != '\n') {
    const int error = line.insert(line.size(), c);
    if (error) {
      return error;
    }
  }
  if (input.bad() || line.size() == 0) {
    return inputerr;
  }
  if (input.eof()) {
    input.clear(input.rdstate() & ~std::ios::failbit);
  }
  return 0;
}

char* kugushev::readline(std::size_t& length)
{
  AString line;
  length = 0;
  if (readline(std::cin, line)) {
    return nullptr;
  }
  char* const buf = new (std::nothrow) char[line.size() + 1];
  if (buf) {
    std::memcpy(buf, line.cStr(), line.size() + 1);
    length = line.size();
  }
  return buf;
}

char* kugushev::uniteTwo(const char* a, const char* b, char* res) noexcept
{
  if (a == nullptr || b == nullptr || res == nullptr) {
    return nullptr;
  }
  std::size_t i = 0;
  std::size_t j = 0;
  std::size_t k = 0;
  while (a[i] != '\0' || b[j] != '\0') {
    if (a[i] != '\0') {
      res[k] = a[i];
      k = k + 1;
      i = i + 1;
    }
    if (b[j] != '\0') {
      res[k] = b[j];
      k = k + 1;
      j = j + 1;
    }
  }
  res[k] = '\0';
  return res;
}
