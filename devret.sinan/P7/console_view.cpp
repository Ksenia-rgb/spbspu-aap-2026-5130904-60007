#include "console_view.hpp"

#include <iostream>
#include <string>

namespace devret
{
  ConsoleView::ConsoleView(const MessageDatabase &database, size_t window):
    database_(database),
    window_(window),
    top_(0)
  {
    const size_t total = database_.lineCount();
    if (window_ > total)
    {
      window_ = total;
    }
    top_ = total - window_;
  }

  void ConsoleView::show(std::ostream &out) const
  {
    out << "-----------------------------\n";
    for (size_t i = top_; i < top_ + window_; ++i)
    {
      Line line;
      if (database_.getLine(i, line))
      {
        out << (line.is_mine ? "<<< " : ">>> ") << line.text << '\n';
      }
    }
    out << "-----------------------------\n";
  }

  void ConsoleView::scrollUp()
  {
    if (top_ > 0)
    {
      --top_;
    }
  }

  void ConsoleView::scrollDown()
  {
    if (top_ + window_ < database_.lineCount())
    {
      ++top_;
    }
  }

  void ConsoleView::run(std::istream &in, std::ostream &out)
  {
    show(out);
    std::string command;
    while (true)
    {
      out << "Command (u - up, d - down, q - quit): ";
      if (!std::getline(in, command))
      {
        out << '\n';
        return;
      }
      if (!command.empty() && command[command.size() - 1] == '\r')
      {
        command.erase(command.size() - 1);
      }
      if (command.size() != 1)
      {
        out << "Unknown command\n";
        continue;
      }
      switch (command[0])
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
        out << "Unknown command\n";
        break;
      }
    }
  }
}
