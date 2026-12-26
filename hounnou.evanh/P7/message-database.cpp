#include "message-database.hpp"

namespace messenger {
  MessageDatabase::MessageDatabase():
    message_count_(0)
  {}

  bool MessageDatabase::addMessage(const std::string& text, bool is_mine)
  {
    if (message_count_ >= max_messages) {
      return false;
    }

    messages_[message_count_].text = text;
    messages_[message_count_].is_mine = is_mine;
    ++message_count_;

    return true;
  }

  int MessageDatabase::getLineCount() const
  {
    int total_lines = 0;

    for (int i = 0; i < message_count_; ++i) {
      ++total_lines;

      for (const char character : messages_[i].text) {
        if (character == '\n') {
          ++total_lines;
        }
      }
    }

    return total_lines;
  }

  bool MessageDatabase::getLineAt(int line_index, std::string& line, bool& is_mine) const
  {
    if (line_index < 0) {
      return false;
    }

    int current_line = 0;

    for (int i = 0; i < message_count_; ++i) {
      const std::string& message = messages_[i].text;
      std::size_t start = 0;

      while (true) {
        const std::size_t end = message.find('\n', start);

        if (current_line == line_index) {
          line = message.substr(start, end == std::string::npos ? end : end - start);
          is_mine = messages_[i].is_mine;
          return true;
        }

        ++current_line;

        if (end == std::string::npos) {
          break;
        }

        start = end + 1;
      }
    }

    return false;
  }
}
