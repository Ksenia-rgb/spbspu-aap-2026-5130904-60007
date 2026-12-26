#include "ascii-string.hpp"
#include <new>

std::size_t pingol::getStrLength(const char * str) noexcept
{
  std::size_t len = 0;
  while (str[len] != '\0')
  {
    ++len;
  }
  return len;
}

char * pingol::readLine(std::istream & in)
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
