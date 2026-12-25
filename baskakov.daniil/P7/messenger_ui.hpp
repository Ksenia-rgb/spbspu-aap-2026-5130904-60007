#ifndef MESSENGER_UI_HPP
#define MESSENGER_UI_HPP

#include <cstddef>
#include <istream>
#include <ostream>
#include "message_db.hpp"

namespace baskakov {
  class MessengerUi {
  public:
    explicit MessengerUi(const MessageDb& db) noexcept;

    void scrollUp() noexcept;
    void scrollDown() noexcept;
    void render(std::ostream& out) const;
    void run(std::istream& in, std::ostream& out);

  private:
    static constexpr std::size_t window_height_ = 6;

    const MessageDb& db_;
    std::size_t top_line_;

    std::size_t maxTopLine() const noexcept;
  };
}

#endif
