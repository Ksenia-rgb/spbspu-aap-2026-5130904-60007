#include "message_base.hpp"
#include <stdexcept>

namespace
{
  const sapozhkov::message_t chat[] = {
      {"hi, see the snowfall\nhow do you do?\nwhat plans for today?\n", true},
      {"good morning!\nI am fine\nI plan skiing, shopping\nand then cleaning my room", false},
      {"Great! Wish you every success!\n", true},
      {"I will drive to the forest\nto make some photos\nthen go to rehearsal of my band\n", true},
      {"Have a nice trip\nbe careful on the roads\n", false},
      {"BTW, did you find a drummer for your band?", false},
      {"Not yet\nwe will use records synthesized in FL Studio\n", true},
      {"Sounds good!", false},
      {"Good luck!\nBe in touch\n", false},
      {"Thanks, of course\nBye\nI will write in the evening\n", true},
  };
}

namespace sapozhkov
{
  MessageBase::MessageBase():
    MessageBase(chat, sizeof(chat) / sizeof(chat[0]))
  {}

  MessageBase::MessageBase(const message_t* messages, size_t count):
    lines_{},
    count_(0)
  {
    for (size_t i = 0; i < count; ++i)
    {
      addMessage(messages[i]);
    }
  }

  void MessageBase::addMessage(const message_t& message)
  {
    const char* begin = message.text;
    while (*begin != '\0')
    {
      const char* end = begin;
      while (*end != '\0' && *end != '\n')
      {
        ++end;
      }
      if (count_ == capacity)
      {
        throw std::length_error("too many lines in message base");
      }
      lines_[count_] = {begin, static_cast< size_t >(end - begin), message.mine};
      ++count_;
      begin = (*end == '\n') ? end + 1 : end;
    }
  }

  size_t MessageBase::lineCount() const noexcept
  {
    return count_;
  }

  const line_t& MessageBase::line(size_t index) const
  {
    if (index >= count_)
    {
      throw std::out_of_range("line index out of range");
    }
    return lines_[index];
  }
}
