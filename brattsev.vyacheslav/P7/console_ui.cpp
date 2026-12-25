#include "console_ui.hpp"

#include <cstddef>
#include <iostream>
#include <string>

namespace
{
  constexpr std::size_t VISIBLE_LINES = 6;
}

messenger::ConsoleUi::ConsoleUi(const MessageDatabase& db):
  db_(db)
{
  top_line_ = 0;
}

void messenger::ConsoleUi::show(std::ostream& out) const
{
  const std::size_t total_lines = db_.getLineCount();
  std::size_t line_index = top_line_;
  std::size_t shown = 0;
  while (shown < VISIBLE_LINES && line_index < total_lines)
  {
    std::string line_text;
    bool is_mine = false;
    db_.getLine(line_index, line_text, is_mine);
    if (is_mine)
    {
      out << "<<< " << line_text << "\n";
    }
    else
    {
      out << ">>> " << line_text << "\n";
    }
    ++line_index;
    ++shown;
  }
  out << "---\n";
}

void messenger::ConsoleUi::scrollUp()
{
  if (top_line_ > 0)
  {
    --top_line_;
  }
}

void messenger::ConsoleUi::scrollDown()
{
  const std::size_t total_lines = db_.getLineCount();
  const std::size_t max_top = (total_lines > VISIBLE_LINES) ? (total_lines - VISIBLE_LINES) : 0;
  if (top_line_ < max_top)
  {
    ++top_line_;
  }
}

void messenger::ConsoleUi::run(std::istream& in, std::ostream& out)
{
  bool running = true;
  while (running)
  {
    show(out);
    out << "Enter command (u/d/q): ";
    char cmd = 'q';
    if (!(in >> cmd))
    {
      break;
    }
    if (cmd == 'u')
    {
      scrollUp();
    }
    else if (cmd == 'd')
    {
      scrollDown();
    }
    else if (cmd == 'q')
    {
      running = false;
    }
    else
    {
      out << "Unknown command\n";
    }
  }
}