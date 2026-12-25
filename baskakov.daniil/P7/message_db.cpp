#include "message_db.hpp"
#include <stdexcept>

const baskakov::Message baskakov::MessageDb::messages_[message_count_] = {
    {true, "Hey, are you ready for the golf round today?\nThe course looks dry and fast.\nWant to tee off at eight?\n"},
    {false,
        "Morning! Yes, I packed my bag last night.\nI spent an hour putting on the mat.\nEight works great for me.\n"},
    {true, "Nice, let us warm up on the range first.\n"},
    {true, "My driver kept slicing right last week.\nI need to check my grip before hole one.\n"},
    {false, "Try slowing down your backswing.\nThat helped me keep the ball in the fairway."},
    {false, "Also, are we walking all eighteen holes?\n"},
    {true,
        "Yes, the weather is perfect for walking.\nOnly a light breeze on the back nine.\nWe should finish before "
        "noon.\n"},
    {false, "Awesome, let us keep score on the card.\nWatch out for the water on hole twelve.\n"},
    {false, "Winner buys coffee at the clubhouse.\n"},
    {true, "Deal!\nI am grabbing my wedges now.\nSee you at the first tee!\n"}};

baskakov::MessageDb::MessageDb() noexcept:
  lines_{},
  line_count_(0)
{
  for (std::size_t i = 0; i < message_count_; ++i) {
    appendMessage(messages_[i]);
  }
}

std::size_t baskakov::MessageDb::lineCount() const noexcept
{
  return line_count_;
}

const baskakov::MessageLine& baskakov::MessageDb::getLine(std::size_t index) const
{
  if (index >= line_count_) {
    throw std::out_of_range("Line index out of range");
  }
  return lines_[index];
}

void baskakov::MessageDb::appendMessage(const Message& message) noexcept
{
  if (message.text == nullptr) {
    return;
  }

  const char* const text = message.text;
  std::size_t start = 0;
  std::size_t i = 0;

  while (text[i] != '\0') {
    if (text[i] == '\n') {
      if (line_count_ < max_lines_) {
        lines_[line_count_] = {message.is_mine, &text[start], i - start};
        ++line_count_;
      }
      start = i + 1;
    }
    ++i;
  }

  if ((i > start) && (line_count_ < max_lines_)) {
    lines_[line_count_] = {message.is_mine, &text[start], i - start};
    ++line_count_;
  }
}
