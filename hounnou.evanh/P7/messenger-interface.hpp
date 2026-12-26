#ifndef MESSENGER_INTERFACE_HPP
#define MESSENGER_INTERFACE_HPP

#include "message-database.hpp"

namespace messenger {
  class MessengerInterface {
  public:
    explicit MessengerInterface(const MessageDatabase& database);

    void run();

  private:
    static const int visible_lines = 7;

    const MessageDatabase& database_;
    int first_visible_line_;

    void display() const;
    void scrollUp();
    void scrollDown();
  };
}

#endif
