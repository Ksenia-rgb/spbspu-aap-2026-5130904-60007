#include "message-database.hpp"

namespace messenger {
  MessageDatabase::MessageDatabase():
    messageCount_(0)
  {}

  bool MessageDatabase::addMessage(const std::string& text, bool isMine)
  {
    if (messageCount_ >= maxMessages) {
      return false;
    }

    messages_[messageCount_].text = text;
    messages_[messageCount_].isMine = isMine;
    ++messageCount_;

    return true;
  }

  int MessageDatabase::getLineCount() const
  {
    int totalLines = 0;

    for (int i = 0; i < messageCount_; ++i) {
      totalLines += 1;

      for (const char character : messages_[i].text) {
        if (character == '\n') {
          ++totalLines;
        }
      }
    }

    return totalLines;
  }

  bool MessageDatabase::getLineAt(int lineIndex, std::string& line, bool& isMine) const
  {
    if (lineIndex < 0) {
      return false;
    }

    int currentLine = 0;

    for (int i = 0; i < messageCount_; ++i) {
      const std::string& message = messages_[i].text;
      std::size_t start = 0;

      while (true) {
        std::size_t end = message.find('\n', start);

        if (currentLine == lineIndex) {
          line = message.substr(start, end == std::string::npos ? end : end - start);
          isMine = messages_[i].isMine;
          return true;
        }

        ++currentLine;

        if (end == std::string::npos) {
          break;
        }

        start = end + 1;
      }
    }

    return false;
  }
}
