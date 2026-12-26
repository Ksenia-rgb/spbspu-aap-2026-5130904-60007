#include <cstddef>
#include <iostream>
#include <new>

namespace pingol
{
  int containsChar(const char * str, char ch) noexcept
  {
    for (std::size_t i = 0; str[i] != '\0'; ++i)
    {
      if (str[i] == ch)
      {
        return 1;
      }
    }
    return 0;
  }

  char * excludeChars(char * dest, const char * src1, const char * src2) noexcept
  {
    std::size_t write_idx = 0;
    for (std::size_t read_idx = 0; src1[read_idx] != '\0'; ++read_idx)
    {
      if (containsChar(src2, src1[read_idx]) == 0)
      {
        dest[write_idx] = src1[read_idx];
        ++write_idx;
      }
    }
    dest[write_idx] = '\0';
    return dest;
  }

  std::size_t getStrLength(const char * str) noexcept
  {
    std::size_t len = 0;
    while (str[len] != '\0')
    {
      ++len;
    }
    return len;
  }

  char * readLine(std::istream & in)
  {
    std::size_t capacity = 16;
    std::size_t length = 0;
    char * buffer = new char[capacity];

    in >> std::noskipws;
    char ch = '\0';
    while ((in >> ch) && (ch != '\n'))
    {
      if (length + 1 >= capacity)
      {
        const std::size_t new_capacity = capacity * 2;
        char * new_buffer = nullptr;
        try
        {
          new_buffer = new char[new_capacity];
        }
        catch (const std::bad_alloc &)
        {
          delete[] buffer;
          in >> std::skipws;
          throw;
        }

        for (std::size_t i = 0; i < length; ++i)
        {
          new_buffer[i] = buffer[i];
        }
        delete[] buffer;
        buffer = new_buffer;
        capacity = new_capacity;
      }

      buffer[length] = ch;
      ++length;
    }
    in >> std::skipws;

    if (length == 0 && !in)
    {
      delete[] buffer;
      return nullptr;
    }

    buffer[length] = '\0';
    return buffer;
  }
}

int main()
{
  char * input_str = nullptr;
  try
  {
    input_str = pingol::readLine(std::cin);
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "Error: memory allocation failed while reading input\n";
    return 1;
  }

  if (input_str == nullptr)
  {
    std::cerr << "Error: empty or invalid input\n";
    return 1;
  }

  const std::size_t input_len = pingol::getStrLength(input_str);
  char * result_str = nullptr;
  try
  {
    result_str = new char[input_len + 1];
  }
  catch (const std::bad_alloc &)
  {
    delete[] input_str;
    std::cerr << "Error: memory allocation failed for result buffer\n";
    return 1;
  }

  const char * excluded_chars = "abc";
  pingol::excludeChars(result_str, input_str, excluded_chars);

  std::cout << result_str << "\n";

  delete[] input_str;
  delete[] result_str;
  return 0;
}
