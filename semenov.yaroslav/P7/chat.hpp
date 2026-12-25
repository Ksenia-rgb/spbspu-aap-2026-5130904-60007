#ifndef CHAT_HPP
#define CHAT_HPP

#include <cstddef>
#include <string>

namespace semenov
{
  struct Message
  {
    bool mine;
    std::string text;
  };

  class Chat
  {
  public:
    Chat(const Message* messages, std::size_t count);
    std::size_t lineCount() const;
    std::string getLine(std::size_t index) const;

  private:
    const Message* messages_;
    std::size_t count_;
  };
}

#endif
