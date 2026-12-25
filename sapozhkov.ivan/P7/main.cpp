#include <iostream>
#include <stdexcept>
#include "chat_view.hpp"
#include "message_base.hpp"

int main()
{
  const size_t height = 7;
  try
  {
    const sapozhkov::MessageBase base;
    sapozhkov::ChatView view(base, height);
    view.show(std::cout);
    char command = 0;
    std::cout << "command (u - up, d - down, q - quit): ";
    while (std::cin >> command && command != 'q')
    {
      if (command == 'u')
      {
        view.scrollUp();
        view.show(std::cout);
      }
      else if (command == 'd')
      {
        view.scrollDown();
        view.show(std::cout);
      }
      else
      {
        std::cerr << "Unknown command: " << command << '\n';
      }
      std::cout << "command (u - up, d - down, q - quit): ";
    }
    std::cout << '\n';
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
  return 0;
}
