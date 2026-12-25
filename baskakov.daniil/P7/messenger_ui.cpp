#include "messenger_ui.hpp"
#include <ios>

namespace {
  char readCommand(std::istream& in, bool& eof)
  {
    char ch = '\0';
    bool saw_any = false;
    std::size_t non_space_count = 0;
    char first_non_space = '\0';

    while (in.get(ch)) {
      saw_any = true;
      if (ch == '\n') {
        break;
      }
      if ((ch != ' ') && (ch != '\t') && (ch != '\r')) {
        if (non_space_count == 0) {
          first_non_space = ch;
        }
        ++non_space_count;
      }
    }

    if (!saw_any) {
      eof = true;
      return '\0';
    }

    eof = false;
    if (non_space_count == 1) {
      return first_non_space;
    }
    return '\0';
  }
}

baskakov::MessengerUi::MessengerUi(const MessageDb& db) noexcept:
  db_(db),
  top_line_(maxTopLine())
{}

void baskakov::MessengerUi::scrollUp() noexcept
{
  if (top_line_ > 0) {
    --top_line_;
  }
}

void baskakov::MessengerUi::scrollDown() noexcept
{
  if (top_line_ < maxTopLine()) {
    ++top_line_;
  }
}

void baskakov::MessengerUi::render(std::ostream& out) const
{
  const std::size_t total = db_.lineCount();
  const std::size_t end_line = (top_line_ + window_height_ < total) ? (top_line_ + window_height_) : total;

  out << "--------------------\n";
  for (std::size_t i = top_line_; i < end_line; ++i) {
    const MessageLine& line = db_.getLine(i);
    out << (line.is_mine ? "<<< " : ">>> ");
    out.write(line.start, static_cast< std::streamsize >(line.length));
    out << '\n';
  }
  out << "--------------------\n";
}

void baskakov::MessengerUi::run(std::istream& in, std::ostream& out)
{
  constexpr char cmd_up = 'u';
  constexpr char cmd_down = 'd';
  constexpr char cmd_quit = 'q';

  render(out);
  while (true) {
    out << "Command (u/d/q): ";
    bool eof = false;
    const char cmd = readCommand(in, eof);
    if (eof) {
      break;
    }

    if (cmd == cmd_up) {
      scrollUp();
      render(out);
    } else if (cmd == cmd_down) {
      scrollDown();
      render(out);
    } else if (cmd == cmd_quit) {
      break;
    } else {
      out << "Unknown command\n";
    }
  }
}

std::size_t baskakov::MessengerUi::maxTopLine() const noexcept
{
  const std::size_t total = db_.lineCount();
  if (total <= window_height_) {
    return 0;
  }
  return total - window_height_;
}
