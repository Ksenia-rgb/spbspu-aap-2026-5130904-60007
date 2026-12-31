#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include "c_string.hpp"

#include <unistd.h>
#include <sys/mman.h>
#include <climits>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <cwchar>

namespace cstring_ {
  constexpr size_t DEFAULT_PAGE_SIZE{4096};
  constexpr size_t DEFAULT_CACHE_LINE_SIZE{64};

  const size_t PAGE_SIZE = []()
  {
    const long v = sysconf(_SC_PAGE_SIZE);
    return v > 0 ? static_cast< size_t >(v) : DEFAULT_PAGE_SIZE;
  }();

  const size_t CACHE_LINE_SIZE = []()
  {
    const long v = sysconf(_SC_LEVEL1_DCACHE_LINESIZE);
    return v > 0 ? static_cast< size_t >(v) : DEFAULT_CACHE_LINE_SIZE;
  }();

  [[noreturn]] void fatalAlloc() noexcept
  {
    fprintf(stderr, "cstring_: cannot allocate memory\n");
    exit(1);
  }

  template< typename T >
  Allocator< T >::Allocator() noexcept:
    mem_(nullptr),
    capacity_(0),
    used_(0),
    free_list_(nullptr),
    read_pos_(0)
  {}

  template< typename T >
  Allocator< T >::~Allocator() noexcept
  {
    if (mem_) {
      munmap(mem_, capacity_);
    }
  }

  template< typename T >
  T* Allocator< T >::allocate() noexcept
  {
    if (free_list_) {
      FreeNode* const n = free_list_;
      free_list_ = n->next;
      return reinterpret_cast< T* >(n);
    }
    if (used_ + sizeof(T) > capacity_) {
      if (!grow()) {
        return nullptr;
      }
    }
    void* const p = static_cast< char* >(mem_) + used_;
    used_ += sizeof(T);
    return reinterpret_cast< T* >(p);
  }

  template< typename T >
  void Allocator< T >::deallocate(T* ptr) noexcept
  {
    if (!ptr) {
      return;
    }
    FreeNode* const n = reinterpret_cast< FreeNode* >(ptr);
    n->next = free_list_;
    free_list_ = n;
  }

  template< typename T >
  T* Allocator< T >::read() noexcept
  {
    T* const r = pget();
    if (r) {
      ++read_pos_;
    }
    return r;
  }

  template< typename T >
  T* Allocator< T >::pget() noexcept
  {
    const size_t off = read_pos_ * sizeof(T);
    if (off >= used_) {
      return nullptr;
    }
    return reinterpret_cast< T* >(static_cast< char* >(mem_) + off);
  }

  template< typename T >
  void Allocator< T >::resetRead() noexcept
  {
    read_pos_ = 0;
  }

  template< typename T >
  T* Allocator< T >::base() noexcept
  {
    return reinterpret_cast< T* >(mem_);
  }

  template< typename T >
  const T* Allocator< T >::base() const noexcept
  {
    return reinterpret_cast< const T* >(mem_);
  }

  template< typename T >
  bool Allocator< T >::grow() noexcept
  {
    const size_t unit = static_cast< size_t >(STR_BUFFSIZE) * sizeof(T);
    size_t new_cap = capacity_ ? (capacity_ * 3) / 2 : unit;
    if (new_cap <= capacity_) {
      new_cap = capacity_ + unit;
    }
    new_cap = ((new_cap + PAGE_SIZE - 1) / PAGE_SIZE) * PAGE_SIZE;

    void* new_mem = nullptr;
    if (mem_) {
      new_mem = mremap(mem_, capacity_, new_cap, MREMAP_MAYMOVE);
    } else {
      new_mem = mmap(nullptr, new_cap, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    }
    if (new_mem == MAP_FAILED) {
      return false;
    }

    mem_ = new_mem;
    capacity_ = new_cap;
    return true;
  }

  template< typename T >
  int removeLatinLetters(T* buf, size_t n) noexcept
  {
    size_t write = 0;
    for (size_t i = 0; i < n; ++i) {
      const T c = buf[i];
      const int isLatin = ((c >= T('a') && c <= T('z')) || (c >= T('A') && c <= T('Z')));
      if (!isLatin) {
        buf[write++] = c;
      }
    }
    buf[write] = T(0);
    return static_cast< int >(write);
  }

  template< typename T >
  BaseStrings< T >::BaseStrings() noexcept:
    arr_size_(0)
  {
    T* const s = allocator_.allocate();
    if (!s) {
      fatalAlloc();
    }
    *s = T(0);
  }

  template< typename T >
  BaseStrings< T >::~BaseStrings() noexcept
  {}

  template< typename T >
  const T BaseStrings< T >::pushBack(T c) noexcept
  {
    T* const sentinel = allocator_.allocate();
    if (!sentinel) {
      fatalAlloc();
    }
    *sentinel = T(0);

    allocator_.base()[arr_size_] = c;
    ++arr_size_;
    return c;
  }

  template< typename T >
  size_t BaseStrings< T >::size() const noexcept
  {
    return arr_size_;
  }

  template< typename T >
  T* BaseStrings< T >::read() noexcept
  {
    return allocator_.read();
  }

  template< typename T >
  T* BaseStrings< T >::pget() noexcept
  {
    return allocator_.pget();
  }

  template< typename T >
  T& BaseStrings< T >::operator[](size_t i) noexcept
  {
    return allocator_.base()[i];
  }

  template< typename T >
  const T& BaseStrings< T >::operator[](size_t i) const noexcept
  {
    return allocator_.base()[i];
  }

  template< typename T >
  CStrings< T >& CStrings< T >::removeLatin() noexcept
  {
    const int newSize = removeLatinLetters< T >(this->allocator_.base(), this->arr_size_);
    this->arr_size_ = static_cast< size_t >(newSize);
    return *this;
  }

  template< typename T >
  void CStrings< T >::writeStdout() noexcept
  {
    const T* const base = this->allocator_.base();
    const size_t n = this->arr_size_;
    size_t chunk = CACHE_LINE_SIZE / sizeof(T);
    if (chunk == 0) {
      chunk = 1;
    }

    mbstate_t state{};
    constexpr size_t mbBufSize{512};
    char mb_buf[mbBufSize];
    size_t mb_pos = 0;

    size_t off = 0;
    while (off < n) {
      const size_t len = (n - off > chunk) ? chunk : (n - off);
      for (size_t i = 0; i < len; ++i) {
        char tmp[MB_LEN_MAX];
        const size_t r = wcrtomb(tmp, static_cast< wchar_t >(base[off + i]), &state);
        if (r == static_cast< size_t >(-1)) {
          state = mbstate_t{};
          continue;
        }
        if (mb_pos + r > mbBufSize) {
          fwrite(mb_buf, 1, mb_pos, stdout);
          mb_pos = 0;
        }
        memcpy(mb_buf + mb_pos, tmp, r);
        mb_pos += r;
      }
      off += len;
    }
    if (mb_pos > 0) {
      fwrite(mb_buf, 1, mb_pos, stdout);
    }
    fputc('\n', stdout);
    fflush(stdout);
  }

  template class Allocator< wchar_t >;
  template class BaseStrings< wchar_t >;
  template class CStrings< wchar_t >;
  template int removeLatinLetters< wchar_t >(wchar_t*, size_t) noexcept;
}
