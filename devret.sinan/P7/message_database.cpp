#include "message_database.hpp"

namespace devret
{
  namespace
  {
    const Message stored_messages[] = {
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
        {"Ok, see you\nhave a good day\n", false},
        {"You too!\n", true},
    };

    const size_t stored_count = sizeof(stored_messages) / sizeof(stored_messages[0]);

    size_t countLines(const char *text)
    {
      size_t lines = 0;
      size_t i = 0;
      while (text[i] != '\0')
      {
        if (text[i] == '\n')
        {
          ++lines;
        }
        else if (text[i + 1] == '\0')
        {
          ++lines;
        }
        ++i;
      }
      return lines;
    }

    std::string extractLine(const char *text, size_t number)
    {
      size_t current = 0;
      size_t i = 0;
      while (current < number)
      {
        if (text[i] == '\n')
        {
          ++current;
        }
        ++i;
      }
      std::string result;
      while (text[i] != '\0' && text[i] != '\n')
      {
        result += text[i];
        ++i;
      }
      return result;
    }
  }

  MessageDatabase::MessageDatabase():
    messages_(stored_messages),
    message_count_(stored_count),
    line_count_(0)
  {
    for (size_t i = 0; i < message_count_; ++i)
    {
      line_count_ += countLines(messages_[i].text);
    }
  }

  size_t MessageDatabase::lineCount() const
  {
    return line_count_;
  }

  bool MessageDatabase::getLine(size_t index, Line &line) const
  {
    if (index >= line_count_)
    {
      return false;
    }
    size_t rest = index;
    for (size_t i = 0; i < message_count_; ++i)
    {
      const size_t lines = countLines(messages_[i].text);
      if (rest < lines)
      {
        line.text = extractLine(messages_[i].text, rest);
        line.is_mine = messages_[i].is_mine;
        return true;
      }
      rest -= lines;
    }
    return false;
  }
}
