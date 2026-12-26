#include "messenger-interface.hpp"

#include <iostream>
#include <string>

namespace messenger {
  MessengerInterface::MessengerInterface(const MessageDatabase& database):
    database_(database),
    firstVisibleLine_(0)
  {
    const int totalLines = database_.getLineCount();

    if (totalLines > visibleLines) {
      firstVisibleLine_ = totalLines - visibleLines;
    }
  }

  void MessengerInterface::display() const
  {
    std::cout << "\n========== MESSENGER ==========\n";

    const int totalLines = database_.getLineCount();
    int endLine = firstVisibleLine_ + visibleLines;

    if (endLine > totalLines) {
      endLine = totalLines;
    }

    for (int i = firstVisibleLine_; i < endLine; ++i) {
      std::string line;
      bool isMine = false;

      if (database_.getLineAt(i, line, isMine)) {
        std::cout << (isMine ? "<<< " : ">>> ") << line << '\n';
      }
    }

    std::cout << "===============================\n";
    std::cout << "u - up | d - down | q - quit\n";
  }

  void MessengerInterface::scrollUp()
  {
    if (firstVisibleLine_ > 0) {
      --firstVisibleLine_;
    }
  }

  void MessengerInterface::scrollDown()
  {
    const int totalLines = database_.getLineCount();

    if (firstVisibleLine_ + visibleLines < totalLines) {
      ++firstVisibleLine_;
    }
  }

  void MessengerInterface::run()
  {
    char command = '\0';

    display();

    while (std::cin >> command) {
      if (command == 'q') {
        break;
      }

      if (command == 'u') {
        scrollUp();
      } else if (command == 'd') {
        scrollDown();
      } else {
        std::cout << "Unknown command.\n";
      }

      display();
    }
  }
}
