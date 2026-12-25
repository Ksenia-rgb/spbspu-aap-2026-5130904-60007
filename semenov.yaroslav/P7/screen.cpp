#include "screen.hpp"
#include <iostream>

semenov::Screen::Screen(const Chat& chat):
  chat_(chat),
  total_(chat.lineCount()),
  first_(total_ > HEIGHT ? total_ - HEIGHT : 0)
{}

void semenov::Screen::show() const
{
  std::cout << "------------------------\n";
  for (std::size_t i = first_; i < first_ + HEIGHT && i < total_; ++i)
  {
    std::cout << chat_.getLine(i) << '\n';
  }
  std::cout << "u - up, d - down, q - quit\n";
}

void semenov::Screen::scrollUp()
{
  if (first_ > 0)
  {
    --first_;
  }
}

void semenov::Screen::scrollDown()
{
  if (first_ + HEIGHT < total_)
  {
    ++first_;
  }
}
