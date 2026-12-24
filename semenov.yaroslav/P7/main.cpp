#include <iostream>
#include "screen.hpp"

int main()
{
  const semenov::Message messages[] = {
      {true, "Hey!\nAre we still playing today?"},
      {false, "Yeah, I booked the room.\nWe have it from 6 to 8.\n"},
      {false, "Can you bring your guitar?"},
      {true, "Sure.\nDo I need a cable too?"},
      {false, "I have two.\nOne of them is a bit noisy though."},
      {true, "I'll bring mine."},
      {true, "Where do we meet?\nI forgot the address."},
      {false, "Same place as last time.\nTake the second door on the left.\nRoom 14."},
      {true, "Got it.\nI'll be there at 5:50."},
      {false, "See you!"},
  };
  const std::size_t count = sizeof(messages) / sizeof(messages[0]);
  const semenov::Chat chat(messages, count);
  semenov::Screen screen(chat);
  screen.show();
  char command = 0;
  while (std::cin >> command && command != 'q')
  {
    if (command == 'u')
    {
      screen.scrollUp();
    }
    else if (command == 'd')
    {
      screen.scrollDown();
    }
    else
    {
      std::cout << "Unknown command\n";
      continue;
    }
    screen.show();
  }
}
