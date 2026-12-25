#ifndef C_STRING_HPP
#define C_STRING_HPP

#include <stddef.h>
#include <stdint.h>

namespace cstring_ {
  [[noreturn]] void fatalAlloc() noexcept;

  static constexpr unsigned short STR_BUFFSIZE{1024};

  template< typename T >
  class Allocator {
  public:
    Allocator() noexcept;
    ~Allocator() noexcept;
    Allocator(const Allocator&) = delete;
    Allocator& operator=(const Allocator&) = delete;

    T* allocate() noexcept;
    void deallocate(T* ptr) noexcept;
    void resetRead() noexcept;
    T* read() noexcept;
    T* pget() noexcept;

    T* base() noexcept;
    const T* base() const noexcept;

  private:
    struct FreeNode {
      FreeNode* next;
    };

    bool grow() noexcept;

    void* mem_;
    size_t capacity_;
    size_t used_;
    FreeNode* free_list_;
    size_t read_pos_;
  };

  template< typename T >
  class BaseStrings {
  public:
    BaseStrings() noexcept;
    ~BaseStrings() noexcept;
    BaseStrings(const BaseStrings&) = delete;
    BaseStrings& operator=(const BaseStrings&) = delete;

    const T pushBack(T c) noexcept;
    size_t size() const noexcept;
    T* read() noexcept;
    T* pget() noexcept;

    T& operator[](size_t i) noexcept;
    const T& operator[](size_t i) const noexcept;

  protected:
    Allocator< T > allocator_;
    size_t arr_size_;
  };

  template< typename T >
  class CStrings: public BaseStrings< T > {
  public:
    CStrings& removeLatin() noexcept;
    void writeStdout() noexcept;
  };
}

#endif
