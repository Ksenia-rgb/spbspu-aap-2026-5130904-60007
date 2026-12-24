#include "chat.hpp"
#include <sstream>
#include <stdexcept>

semenov::Chat::Chat(const Message* messages, std::size_t count):
  messages_(messages),
  count_(count)
{}

std::size_t semenov::Chat::lineCount() const
{
  std::size_t total = 0;
  std::string line;
  for (std::size_t i = 0; i < count_; ++i)
  {
    std::istringstream input(messages_[i].text);
    while (std::getline(input, line))
    {
      ++total;
    }
  }
  return total;
}

std::string semenov::Chat::getLine(std::size_t index) const
{
  std::string line;
  for (std::size_t i = 0; i < count_; ++i)
  {
    std::istringstream input(messages_[i].text);
    while (std::getline(input, line))
    {
      if (index == 0)
      {
        return (messages_[i].mine ? "<<< " : ">>> ") + line;
      }
      --index;
    }
  }
  throw std::out_of_range("Invalid line index");
}
