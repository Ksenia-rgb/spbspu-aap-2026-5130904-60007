#ifndef CONSOLE_HPP
#define CONSOLE_HPP

#include <cstddef>
#include <iosfwd>

namespace krasilov
{
  class Console
  {
  public:
    Console();
    void run(std::istream& input, std::ostream& output);

  private:
    void display(std::ostream& output) const;

    std::size_t first_;
  };
}

#endif
