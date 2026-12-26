#include <cstddef>
#include <iostream>
#include "console_ui.hpp"
#include "message_db.hpp"

int main()
{
  constexpr std::size_t visible_lines = 6;
  pingol::MessageDb db;
  pingol::ConsoleUi ui(db, visible_lines);

  ui.render(std::cout);

  char command = '\0';
  while (std::cin >> command)
  {
    if (command == 'u')
    {
      ui.scrollUp();
      ui.render(std::cout);
    }
    else if (command == 'd')
    {
      ui.scrollDown();
      ui.render(std::cout);
    }
    else if (command == 'q')
    {
      return 0;
    }
    else
    {
      std::cerr << "Unknown command. Use u, d or q.\n";
      ui.render(std::cout);
    }
  }

  return 0;
}
