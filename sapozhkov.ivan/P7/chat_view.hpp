#ifndef CHAT_VIEW_HPP
#define CHAT_VIEW_HPP
#include <cstddef>
#include <ostream>
#include "message_base.hpp"

namespace sapozhkov
{
  class ChatView
  {
  public:
    ChatView(const MessageBase& base, size_t height) noexcept;
    void scrollUp() noexcept;
    void scrollDown() noexcept;
    void show(std::ostream& out) const;
  private:
    const MessageBase& base_;
    size_t height_;
    size_t top_;
  };
}

#endif
