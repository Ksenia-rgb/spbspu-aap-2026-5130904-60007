#include "message_database.hpp"
#include <stdexcept>

namespace
{
  struct Message
  {
    bool mine;
    const char* text;
  };

  constexpr Message messages[]{
      {true, "Are you still at the station?\nI just got off the bus.\n"},
      {true, "Which platform?"},
      {false, "Platform four.\nTake the stairs by the clock."},
      {false, "I saved you a seat.\n"},
      {true, "Thanks!\nI can see the clock now."},
      {false, "Wait!\nThey just changed the platform.\nWe need platform six.\n"},
      {true, "Good thing I packed light."},
      {true, "Do we have time for coffee?"},
      {false, "We have ten minutes.\nThe cart is by the stairs."},
      {true, "One tea for you?\n"},
      {false, "Yes, please.\nNo sugar this time."},
      {false, "I am by the first carriage.\nLook for the red scarf."},
      {true, "Found you!\nHere comes the train.\n"},
  };

  constexpr std::size_t collectLines(krasilov::Line* const output, std::size_t capacity)
  {
    std::size_t count{0};
    for (const Message& message : messages)
    {
      const char* start = message.text;
      while (*start != '\0')
      {
        const char* end = start;
        while (*end != '\0' && *end != '\n')
        {
          ++end;
        }
        if (count < capacity)
        {
          output[count] = {message.mine, start, static_cast< std::size_t >(end - start)};
        }
        ++count;
        start = (*end == '\n') ? end + 1 : end;
      }
    }
    return count;
  }

  constexpr std::size_t line_count{collectLines(nullptr, 0)};

  struct LineIndex
  {
    krasilov::Line lines[line_count];

    constexpr LineIndex():
      lines{}
    {
      collectLines(lines, line_count);
    }
  };

  constexpr LineIndex history{};
}

std::size_t krasilov::MessageDatabase::lineCount() noexcept
{
  return line_count;
}

const krasilov::Line& krasilov::MessageDatabase::at(std::size_t index)
{
  if (index >= line_count)
  {
    throw std::out_of_range("Line index out of range");
  }
  return history.lines[index];
}
