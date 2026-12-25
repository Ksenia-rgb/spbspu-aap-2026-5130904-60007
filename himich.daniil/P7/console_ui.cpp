#include "console_ui.hpp"
#include <iostream>

namespace
{
  const std::size_t WINDOW_SIZE = 7;
}

himich::ConsoleUI::ConsoleUI(const Database& database):
  database_(database),
  top_(0)
{
  // Как в мессенджере: сначала показываем самые новые строки
  const std::size_t count = database_.getLineCount();
  if (count > WINDOW_SIZE)
  {
    top_ = count - WINDOW_SIZE;
  }
}

void himich::ConsoleUI::run(std::istream& in, std::ostream& out)
{
  out << "Commands: u - up, d - down, q - quit\n";
  show(out);

  char command = '\0';
  while (in >> command)
  {
    switch (command)
    {
    case 'u':
      scrollUp();
      show(out);
      break;
    case 'd':
      scrollDown();
      show(out);
      break;
    case 'q':
      return;
    default:
      out << "Unknown command. Use u, d or q\n";
      break;
    }
  }
}

void himich::ConsoleUI::show(std::ostream& out) const
{
  const std::size_t count = database_.getLineCount();
  out << "----------------------------------------\n";
  for (std::size_t i = top_; i < count && i < top_ + WINDOW_SIZE; ++i)
  {
    const Line line = database_.getLine(i);
    out << (line.isMine ? "<<< " : ">>> ") << line.text << '\n';
  }
  out << "----------------------------------------\n";
}

void himich::ConsoleUI::scrollUp()
{
  if (top_ > 0)
  {
    --top_;
  }
}

void himich::ConsoleUI::scrollDown()
{
  if (top_ + WINDOW_SIZE < database_.getLineCount())
  {
    ++top_;
  }
}
