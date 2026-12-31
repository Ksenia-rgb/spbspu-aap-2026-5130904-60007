#include <iostream>
#include <new>
#include <stdexcept>
#include <cctype>
#include <utility>

namespace volkova
{
  class String
  {
  public:
    String();
    String(const char* str);
    String(const String& other);
    String(String&& other) noexcept;
    ~String();

    String& operator=(const String& other);
    String& operator=(String&& other) noexcept;

    void insert(size_t pos, char ch);
    void erase(size_t pos);
    char& operator[](size_t index);
    const char& operator[](size_t index) const;

    const char* cStr() const noexcept;
    const char* data() const noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    char* data_;
    size_t size_;
    size_t capacity_;

    void expand();
    void free();
  };

  bool isSpace(char ch);
  std::istream& readWords(std::istream& in, String*& words, size_t& count, bool (*is_delim)(char));
}

namespace volkova
{
  String::String():
    data_(new char[1]{'\0'}),
    size_(0),
    capacity_(1)
  {}

  String::String(const char* str):
    data_(nullptr),
    size_(0),
    capacity_(0)
  {
    if (str == nullptr)
    {
      data_ = new char[1]{'\0'};
      size_ = 0;
      capacity_ = 1;
      return;
    }

    size_t len = 0;
    while (str[len] != '\0')
    {
      ++len;
    }

    data_ = new char[len + 1];
    for (size_t i = 0; i < len; ++i)
    {
      data_[i] = str[i];
    }
    data_[len] = '\0';
    size_ = len;
    capacity_ = len + 1;
  }

  String::String(const String& other):
    data_(new char[other.capacity_]),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    for (size_t i = 0; i <= size_; ++i)
    {
      data_[i] = other.data_[i];
    }
  }

  String::String(String&& other) noexcept:
    data_(other.data_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  String::~String()
  {
    free();
  }

  String& String::operator=(const String& other)
  {
    if (this != &other)
    {
      String temp(other);
      *this = std::move(temp);
    }
    return *this;
  }

  String& String::operator=(String&& other) noexcept
  {
    if (this != &other)
    {
      free();
      data_ = other.data_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.data_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  void String::insert(size_t pos, char ch)
  {
    if (pos > size_)
    {
      throw std::out_of_range("Position is out of range");
    }
    if (size_ + 1 >= capacity_)
    {
      expand();
    }
    for (size_t i = size_; i > pos; --i)
    {
      data_[i] = data_[i - 1];
    }
    data_[pos] = ch;
    ++size_;
    data_[size_] = '\0';
  }

  void String::erase(size_t pos)
  {
    if (pos >= size_)
    {
      throw std::out_of_range("Position is out of range");
    }
    for (size_t i = pos; i < size_; ++i)
    {
      data_[i] = data_[i + 1];
    }
    --size_;
  }

  char& String::operator[](size_t index)
  {
    return data_[index];
  }

  const char& String::operator[](size_t index) const
  {
    return data_[index];
  }

  const char* String::cStr() const noexcept
  {
    return data_;
  }

  const char* String::data() const noexcept
  {
    return data_;
  }

  size_t String::size() const noexcept
  {
    return size_;
  }

  bool String::empty() const noexcept
  {
    return size_ == 0;
  }

  void String::expand()
  {
    const size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
    char* const new_data = new char[new_capacity];
    for (size_t i = 0; i <= size_; ++i)
    {
      new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
  }

  void String::free()
  {
    delete[] data_;
    data_ = nullptr;
  }

  bool isSpace(char ch)
  {
    return std::isspace(static_cast< unsigned char >(ch)) != 0;
  }

  std::istream& readWords(std::istream& in, String*& words, size_t& count, bool (*is_delim)(char))
  {
    count = 0;
    size_t capacity = 4;
    words = new String[capacity];

    String current;
    char ch = '\0';
    bool in_word = false;

    while (in.get(ch))
    {
      if (ch == '\n')
      {
        break;
      }

      if (is_delim(ch))
      {
        if (in_word)
        {
          if (count >= capacity)
          {
            capacity *= 2;
            String* const new_words = new String[capacity];
            for (size_t i = 0; i < count; ++i)
            {
              new_words[i] = std::move(words[i]);
            }
            delete[] words;
            words = new_words;
          }
          words[count++] = std::move(current);
          current = String();
          in_word = false;
        }
      }
      else
      {
        current.insert(current.size(), ch);
        in_word = true;
      }
    }

    if (in_word)
    {
      if (count >= capacity)
      {
        capacity *= 2;
        String* const new_words = new String[capacity];
        for (size_t i = 0; i < count; ++i)
        {
          new_words[i] = std::move(words[i]);
        }
        delete[] words;
        words = new_words;
      }
      words[count++] = std::move(current);
    }

    return in;
  }
}

int main()
{
  const char* const second = "g1h2k";

  volkova::String* words = nullptr;
  size_t word_count = 0;

  try
  {
    volkova::readWords(std::cin, words, word_count, volkova::isSpace);

    if (word_count == 0)
    {
      std::cerr << "Empty input\n";
      delete[] words;
      return 1;
    }

    for (size_t w = 0; w < word_count; ++w)
    {
      volkova::String result(words[w]);

      for (size_t i = 0; second[i] != '\0'; ++i)
      {
        if (second[i] >= '0' && second[i] <= '9')
        {
          result.insert(result.size(), second[i]);
        }
      }

      std::cout << result.cStr();
      if (w + 1 < word_count)
      {
        std::cout << ' ';
      }
    }
    std::cout << '\n';

    delete[] words;
    return 0;
  }
  catch (const std::bad_alloc&)
  {
    delete[] words;
    std::cerr << "Unable to allocate dynamic memory\n";
    return 1;
  }
  catch (const std::exception& e)
  {
    delete[] words;
    std::cerr << e.what() << '\n';
    return 1;
  }
}
