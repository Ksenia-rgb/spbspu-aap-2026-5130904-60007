#include "messenger-interface.hpp"

#include <iostream>
#include <string>

namespace messenger {
  MessengerInterface::MessengerInterface(const MessageDatabase& database):
    database_(database),
    first_visible_line_(0)
  {
    const int total_lines = database_.getLineCount();

    if (total_lines > visible_lines) {
      first_visible_line_ = total_lines - visible_lines;
    }
  }

  void MessengerInterface::display() const
  {
    std::cout << "\n========== MESSENGER ==========\n";

    const int total_lines = database_.getLineCount();
    int end_line = first_visible_line_ + visible_lines;

    if (end_line > total_lines) {
      end_line = total_lines;
    }

    for (int i = first_visible_line_; i < end_line; ++i) {
      std::string line;
      bool is_mine = false;

      if (database_.getLineAt(i, line, is_mine)) {
        std::cout << (is_mine ? "<<< " : ">>> ") << line << '\n';
      }
    }

    std::cout << "===============================\n";
    std::cout << "u - up | d - down | q - quit\n";
  }

  void MessengerInterface::scrollUp()
  {
    if (first_visible_line_ > 0) {
      --first_visible_line_;
    }
  }

  void MessengerInterface::scrollDown()
  {
    const int total_lines = database_.getLineCount();

    if (first_visible_line_ + visible_lines < total_lines) {
      ++first_visible_line_;
    }
  }

  int MessengerInterface::run()
  {
    char command = '\0';

    display();

    while (std::cin >> command) {
      if (command == 'q') {
        return 0;
      }

      if (command == 'u') {
        scrollUp();
      } else if (command == 'd') {
        scrollDown();
      } else {
        std::cerr << "Unknown command.\n";
        return 1;
      }

      display();
    }

    std::cerr << "Input error: end of input before quit command.\n";
    return 1;
  }
}
