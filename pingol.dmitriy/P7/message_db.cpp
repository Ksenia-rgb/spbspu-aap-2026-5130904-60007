#include "message_db.hpp"

pingol::MessageDb::MessageDb():
  messages_{
    {true, "Hi! Look at the snow outside\nHow is your day going?\nWhat are your plans for tonight?"},
    {false, "Good morning!\nI am doing great\nI plan to go skiing and shopping\nand then clean my room"},
    {true, "Great! Wish you every success!"},
    {true, "I will drive to the forest\nto take some photos\nand then go to band rehearsal"},
    {false, "Have a nice trip\nBe careful on the roads"},
    {false, "By the way, did you find\na drummer for your band?"},
    {true, "Not yet\nWe will use tracks\nsynthesized in the studio"},
    {false, "Sounds really good!"},
    {false, "Good luck with rehearsal!\nStay in touch"},
    {true, "Thanks a lot!\nSee you soon\nI will write in the evening"}
  },
  lines_(nullptr),
  line_count_(0)
{
  buildLines();
}

pingol::MessageDb::~MessageDb()
{
  delete[] lines_;
}

void pingol::MessageDb::buildLines()
{
  std::size_t total = 0;
  for (std::size_t i = 0; i < msg_count_; ++i)
  {
    const char * ptr = messages_[i].text;
    std::size_t idx = 0;
    while (ptr[idx] != '\0')
    {
      if (ptr[idx] == '\n')
      {
        ++total;
      }
      ++idx;
    }
    ++total;
  }

  lines_ = new DisplayLine[total];
  line_count_ = total;

  std::size_t write_idx = 0;
  for (std::size_t i = 0; i < msg_count_; ++i)
  {
    const char * start = messages_[i].text;
    const char * curr = start;
    while (*curr != '\0')
    {
      if (*curr == '\n')
      {
        lines_[write_idx] = {messages_[i].is_mine, start, static_cast< std::size_t >(curr - start)};
        ++write_idx;
        start = curr + 1;
      }
      ++curr;
    }
    lines_[write_idx] = {messages_[i].is_mine, start, static_cast< std::size_t >(curr - start)};
    ++write_idx;
  }
}

std::size_t pingol::MessageDb::lineCount() const noexcept
{
  return line_count_;
}

const pingol::DisplayLine & pingol::MessageDb::getLine(std::size_t index) const noexcept
{
  return lines_[index];
}
