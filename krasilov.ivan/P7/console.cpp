#include "console.hpp"
#include <algorithm>
#include <istream>
#include <ostream>
#include "message_database.hpp"

namespace
{
  constexpr std::size_t screen_rows{6};

  std::size_t lastPosition()
  {
    const std::size_t count = krasilov::MessageDatabase::lineCount();
    return count > screen_rows ? count - screen_rows : 0;
  }
}

krasilov::Console::Console():
  first_{lastPosition()}
{}

void krasilov::Console::display(std::ostream& output) const
{
  const std::size_t count = MessageDatabase::lineCount();
  const std::size_t end = std::min(first_ + screen_rows, count);
  output << "[" << first_ + 1 << "-" << end << "/" << count << "]  u: up  d: down  q: quit\n";
  for (std::size_t i{first_}; i < end; ++i)
  {
    const Line& line = MessageDatabase::at(i);
    output << (line.mine ? "<<< " : ">>> ");
    output.write(line.text, static_cast< std::streamsize >(line.length));
    output << '\n';
  }
}

void krasilov::Console::run(std::istream& input, std::ostream& output)
{
  display(output);
  char command{};
  while (input >> command)
  {
    switch (command)
    {
    case 'u':
      if (first_ > 0)
      {
        --first_;
      }
      break;
    case 'd':
      if (first_ < lastPosition())
      {
        ++first_;
      }
      break;
    case 'q':
      return;
    default:
      continue;
    }
    display(output);
  }
}
