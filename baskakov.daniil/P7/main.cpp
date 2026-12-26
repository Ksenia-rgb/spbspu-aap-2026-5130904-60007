#include <exception>
#include <iostream>
#include "message_db.hpp"
#include "messenger_ui.hpp"

int main()
{
  try {
    const baskakov::MessageDb db;
    baskakov::MessengerUi ui(db);
    ui.run(std::cin, std::cout);
  } catch (const std::exception &) {
    std::cerr << "Error\n";
    return 1;
  }

  return 0;
}
