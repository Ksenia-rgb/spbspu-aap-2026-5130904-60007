#include "chat_view.hpp"

namespace sapozhkov
{
  ChatView::ChatView(const MessageBase& base, size_t height) noexcept:
    base_(base),
    height_(height),
    top_(base.lineCount() > height ? base.lineCount() - height : 0)
  {}

  void ChatView::scrollUp() noexcept
  {
    if (top_ > 0)
    {
      --top_;
    }
  }

  void ChatView::scrollDown() noexcept
  {
    if (top_ + height_ < base_.lineCount())
    {
      ++top_;
    }
  }

  void ChatView::show(std::ostream& out) const
  {
    const size_t total = base_.lineCount();
    const size_t bottom = top_ + height_ < total ? top_ + height_ : total;
    out << "---------- lines " << top_ + 1 << "-" << bottom << " of " << total << " ----------\n";
    for (size_t i = top_; i < bottom; ++i)
    {
      const line_t& current = base_.line(i);
      out << (current.mine ? "<<< " : ">>> ");
      out.write(current.begin, static_cast< std::streamsize >(current.length));
      out << '\n';
    }
  }
}
