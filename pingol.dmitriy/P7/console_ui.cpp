#include "console_ui.hpp"

pingol::ConsoleUi::ConsoleUi(const MessageDb & db, std::size_t window_size):
  db_(db),
  window_size_(window_size),
  top_index_(0)
{
  if (db_.lineCount() > window_size_)
  {
    top_index_ = db_.lineCount() - window_size_;
  }
}

void pingol::ConsoleUi::scrollUp()
{
  if (top_index_ > 0)
  {
    --top_index_;
  }
}

void pingol::ConsoleUi::scrollDown()
{
  if (db_.lineCount() > window_size_ && top_index_ + window_size_ < db_.lineCount())
  {
    ++top_index_;
  }
}

void pingol::ConsoleUi::render(std::ostream & out) const
{
  const std::size_t total = db_.lineCount();
  const std::size_t end = (top_index_ + window_size_ < total) ? (top_index_ + window_size_) : total;

  out << "----------------------------------------\n";
  for (std::size_t i = top_index_; i < end; ++i)
  {
    const DisplayLine & line = db_.getLine(i);
    out << (line.is_mine ? "<<< " : ">>> ");
    out.write(line.begin, static_cast< std::streamsize >(line.length));
    out << "\n";
  }
  out << "----------------------------------------\n";
  out << "Commands: u (up), d (down), q (quit): ";
}
