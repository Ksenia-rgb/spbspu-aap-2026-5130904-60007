#include <iostream>

#include "console_ui.hpp"
#include "message_db.hpp"

int main()
{
  const messenger::MessageDatabase db;
  messenger::ConsoleUi ui(db);
  ui.run(std::cin, std::cout);
  return 0;
}