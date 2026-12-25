#include "message_db.hpp"

#include <stdexcept>

messenger::MessageDatabase::MessageDatabase():
  message_count_(0)
{
  addMessage("hi, see the snowfall\nhow do you do?\nwhat plans for today?", true);
  addMessage("good morning!\nI am fine\nI plan skiing, shopping\nand then cleaning my room", false);
  addMessage("Great! Wish you every success!", true);
  addMessage("I will drive to the forest\nto make some photos\nthen go to rehearsal of my band", true);
  addMessage("Have a nice trip\nbe care on the roads", false);
  addMessage("BTW, did you find a drummer for your band?", false);
  addMessage("Not yet\nwe will use records synthesized in FL Studio", true);
  addMessage("Sounds good!", false);
  addMessage("Good luck!\nBe in touch", false);
  addMessage("Thanks, of course\nBye\nI'll write evening", true);
}

std::size_t messenger::MessageDatabase::getMessageCount() const
{
  return message_count_;
}

const messenger::Message& messenger::MessageDatabase::getMessage(std::size_t index) const
{
  if (index >= message_count_)
  {
    throw std::out_of_range("Message index out of range");
  }
  return messages_[index];
}

std::size_t messenger::MessageDatabase::getLineCount() const
{
  std::size_t total_lines = 0;
  for (std::size_t i = 0; i < message_count_; ++i)
  {
    const std::string& text = messages_[i].text;
    if (text.empty())
    {
      continue;
    }
    for (std::size_t pos = 0; pos < text.size(); ++pos)
    {
      if (text[pos] == '\n')
      {
        ++total_lines;
      }
    }
    if (text.back() != '\n')
    {
      ++total_lines;
    }
  }
  return total_lines;
}

void messenger::MessageDatabase::getLine(std::size_t line_index, std::string& out_text, bool& out_is_mine) const
{
  std::size_t current_line = 0;
  for (std::size_t i = 0; i < message_count_; ++i)
  {
    const std::string& text = messages_[i].text;
    std::size_t start = 0;
    while (true)
    {
      const std::size_t end = text.find('\n', start);
      const bool has_end = (end != std::string::npos);
      const std::size_t segment_len = has_end ? (end - start) : (text.size() - start);
      if (has_end || segment_len > 0)
      {
        if (current_line == line_index)
        {
          out_text = text.substr(start, segment_len);
          out_is_mine = messages_[i].is_mine;
          return;
        }
        ++current_line;
      }
      if (!has_end)
      {
        break;
      }
      start = end + 1;
    }
  }
  throw std::out_of_range("Line index out of range");
}

void messenger::MessageDatabase::addMessage(const std::string& text, bool is_mine)
{
  if (message_count_ >= MAX_MESSAGES)
  {
    throw std::out_of_range("Too many messages");
  }
  messages_[message_count_].text = text;
  messages_[message_count_].is_mine = is_mine;
  ++message_count_;
}