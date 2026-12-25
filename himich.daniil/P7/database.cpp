#include "database.hpp"
#include <stdexcept>

namespace
{
  struct Message
  {
    const char* text;
    bool isMine;
  };

  const Message MESSAGES[] = {
    { "hi, see the snowfall\nhow do you do?\nwhat plans for today?\n", true },
    { "good morning!\nI am fine\nI plan skiing, shopping\nand then cleaning my room\n", false },
    { "Great! Wish you every success!\n", true },
    { "I will drive to the forest\nto make some photos\nthen go to rehearsal of my band\n", true },
    { "Have a nice trip\nbe careful on the roads\n", false },
    { "BTW, did you find a drummer for your band?\n", false },
    { "Not yet\nwe will use records synthesized in FL Studio\n", true },
    { "Sounds good!\n", false },
    { "Good luck!\nBe in touch\n", false },
    { "Thanks, of course\nBye\nI'll write in the evening\n", true }
  };

  const std::size_t MESSAGE_COUNT = sizeof(MESSAGES) / sizeof(MESSAGES[0]);

  // Возвращает начало следующей строки и записывает длину текущей
  const char* readLine(const char* begin, std::size_t& length)
  {
    length = 0;
    while (begin[length] != '\0' && begin[length] != '\n')
    {
      ++length;
    }
    const char* end = begin + length;
    return (*end == '\n') ? end + 1 : end;
  }
}

std::size_t himich::Database::getLineCount() const
{
  std::size_t count = 0;
  for (std::size_t i = 0; i < MESSAGE_COUNT; ++i)
  {
    const char* current = MESSAGES[i].text;
    while (*current != '\0')
    {
      std::size_t length = 0;
      current = readLine(current, length);
      ++count;
    }
  }
  return count;
}

himich::Line himich::Database::getLine(std::size_t index) const
{
  std::size_t number = 0;
  for (std::size_t i = 0; i < MESSAGE_COUNT; ++i)
  {
    const char* current = MESSAGES[i].text;
    while (*current != '\0')
    {
      std::size_t length = 0;
      const char* next = readLine(current, length);
      if (number == index)
      {
        return { std::string(current, length), MESSAGES[i].isMine };
      }
      current = next;
      ++number;
    }
  }
  throw std::out_of_range("Line index is out of range");
}
