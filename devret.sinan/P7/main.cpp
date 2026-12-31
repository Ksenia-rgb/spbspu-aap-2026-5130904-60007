#include <iostream>

#include "console_view.hpp"
#include "message_database.hpp"

int main()
{
  const devret::MessageDatabase database;
  devret::ConsoleView view(database, devret::window_size);
  view.run(std::cin, std::cout);
  return 0;
}
