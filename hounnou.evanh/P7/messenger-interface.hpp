#ifndef MESSENGER_INTERFACE_HPP
#define MESSENGER_INTERFACE_HPP

#include "message-database.hpp"

namespace messenger {
  class MessengerInterface {
  public:
    explicit MessengerInterface(const MessageDatabase& database);

    void run();

  private:
    static const int visibleLines = 7;

    const MessageDatabase& database_;
    int firstVisibleLine_;

    void display() const;
    void scrollUp();
    void scrollDown();
  };
}

#endif
