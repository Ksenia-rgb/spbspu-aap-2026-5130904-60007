#include <iostream>
#include "console_ui.hpp"
#include "database.hpp"

int main()
{
  const himich::Database database;
  himich::ConsoleUI ui(database);
  ui.run(std::cin, std::cout);
  return 0;
}
