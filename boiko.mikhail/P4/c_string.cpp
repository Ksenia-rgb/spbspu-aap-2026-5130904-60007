#include "c_string.hpp"

#include <sys/mman.h> // mmap, mremap, MREMAP_MAYMOVE
#include <climits>    // MB_LEN_MAX
#include <cstring>    // memcpy
#include <cstdio>     // fprintf, fwrite, fputc, fflush, stderr, stdout
#include <cstdlib>    // exit

namespace cstring_ {
    const size_t PAGE_SIZE = []() {
        long v = sysconf(_SC_PAGE_SIZE);
        return v > 0 ? static_cast<size_t>(v) : static_cast<size_t>(4096);
    }();

    const size_t CACHE_LINE_SIZE = []() {
        long v = sysconf(_SC_LEVEL1_DCACHE_LINESIZE);
        return v > 0 ? static_cast<size_t>(v) : static_cast<size_t>(64);
    }();

    [[noreturn]] void fatal_alloc() noexcept {
        fprintf(stderr, "cstring_: cannot allocate memory\n");
        exit(1);
    }

    template<typename T>
    Allocator<T>::Allocator() noexcept
        : mem_(nullptr), capacity_(0), used_(0),
          free_list_(nullptr), read_pos_(0) {}

    template<typename T>
    Allocator<T>::~Allocator() noexcept {
        if (mem_) munmap(mem_, capacity_);
    }

    template<typename T>
    T* Allocator<T>::allocate() noexcept {
        // freelist reuse
        if (free_list_) {
            FreeNode* n = free_list_;
            free_list_  = n->next;
            return reinterpret_cast<T*>(n);
        }
        if (used_ + sizeof(T) > capacity_) {
            if (!grow()) return nullptr;
        }
        void* p = static_cast<char*>(mem_) + used_;
        used_ += sizeof(T);
        return reinterpret_cast<T*>(p);
    }

    template<typename T>
    void Allocator<T>::deallocate(T* ptr) noexcept {
        if (!ptr) return;
        // free list mark
        FreeNode* n = reinterpret_cast<FreeNode*>(ptr);
        n->next    = free_list_;
        free_list_ = n;
    }

    template<typename T>
    T* Allocator<T>::read() noexcept {
        T* r = pget();
        if (r) ++read_pos_;
        return r;
    }

    template<typename T>
    T* Allocator<T>::pget() noexcept {
        size_t off = read_pos_ * sizeof(T);
        if (off >= used_) return nullptr;
        return reinterpret_cast<T*>(static_cast<char*>(mem_) + off);
    }

    template<typename T>
    void Allocator<T>::reset_read() noexcept { read_pos_ = 0; }

    template<typename T>
    T* Allocator<T>::base() noexcept {
        return reinterpret_cast<T*>(mem_);
    }

    template<typename T>
    const T* Allocator<T>::base() const noexcept {
        return reinterpret_cast<const T*>(mem_);
    }

    template<typename T>
    bool Allocator<T>::grow() noexcept {
        const size_t unit = static_cast<size_t>(STR_BUFFSIZE) * sizeof(T);
        size_t new_cap    = capacity_ ? (capacity_ * 3) / 2 : unit; // 1.5x
        if (new_cap <= capacity_) new_cap = capacity_ + unit;
        new_cap = ((new_cap + PAGE_SIZE - 1) / PAGE_SIZE) * PAGE_SIZE;

        void* new_mem = nullptr;
        if (mem_) {
            new_mem = mremap(mem_, capacity_, new_cap, MREMAP_MAYMOVE); // mremap kerel`ll do it for us :-)
        } else {
            new_mem = mmap(nullptr, new_cap,
                           PROT_READ | PROT_WRITE,
                           MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        }
        if (new_mem == MAP_FAILED) return false;

        // 1.5 * n free null allocs, kernel`ll do it for us
        mem_      = new_mem;
        capacity_ = new_cap;
        return true;
    }

    template<typename T>
    int remove_latin_letters(T* buf, size_t n) noexcept {
        size_t write = 0;
        for (size_t i = 0; i < n; ++i) {
            T c = buf[i];
            // std::iswalpha ловит зависит от локали, поэтому рукаами
            const int is_latin = ((c >= T('a') && c <= T('z')) ||
                                  (c >= T('A') && c <= T('Z')));
            if (!is_latin) {
                buf[write++] = c;
            }
        }
        buf[write] = T(0); // null terminated
        return static_cast<int>(write);
    }

    template<typename T>
    BaseStrings<T>::BaseStrings() noexcept : arr_size_(0) {
        // blank str only nullptr
        T* s = allocator_.allocate();
        if (!s) fatal_alloc();
        *s = T(0);
    }

    template<typename T>
    BaseStrings<T>::~BaseStrings() noexcept {}

    template<typename T>
    const T BaseStrings<T>::push_back(T c) noexcept {
        T* sentinel = allocator_.allocate();
        if (!sentinel) fatal_alloc();
        *sentinel = T(0);

        allocator_.base()[arr_size_] = c;
        ++arr_size_;
        return c;
    }

    template<typename T>
    size_t BaseStrings<T>::size() const noexcept { return arr_size_; }

    template<typename T>
    T* BaseStrings<T>::read() noexcept { return allocator_.read(); }

    template<typename T>
    T* BaseStrings<T>::pget() noexcept { return allocator_.pget(); }

    template<typename T>
    T& BaseStrings<T>::operator[](size_t i) noexcept {
        return allocator_.base()[i];
    }

    template<typename T>
    const T& BaseStrings<T>::operator[](size_t i) const noexcept {
        return allocator_.base()[i];
    }

    template<typename T>
    CStrings<T>& CStrings<T>::remove_latin() noexcept {
        const int new_size = remove_latin_letters<T>(
            this->allocator_.base(), this->arr_size_);
        this->arr_size_ = static_cast<size_t>(new_size);
        return *this;
    }

    template<typename T>
    void CStrings<T>::stdout_() noexcept {
        T*     base  = this->allocator_.base();
        size_t n     = this->arr_size_;
        size_t chunk = CACHE_LINE_SIZE / sizeof(T); // Block aligned to L1-cache-line
        if (chunk == 0) chunk = 1;

        mbstate_t state {};
        char mb_buf[512];
        size_t mb_pos = 0;

        size_t off = 0;
        while (off < n) {
            size_t len = (n - off > chunk) ? chunk : (n - off);
            for (size_t i = 0; i < len; ++i) { // wcrtomb -> UTF-8
                char   tmp[MB_LEN_MAX];
                size_t r = wcrtomb(tmp, static_cast<wchar_t>(base[off + i]), &state);
                if (r == static_cast<size_t>(-1)) {
                    state = mbstate_t{};
                    continue;
                }
                if (mb_pos + r > sizeof(mb_buf)) {
                    fwrite(mb_buf, 1, mb_pos, stdout);
                    mb_pos = 0;
                }
                memcpy(mb_buf + mb_pos, tmp, r);
                mb_pos += r;
            }
            off += len;
        }
        if (mb_pos > 0) fwrite(mb_buf, 1, mb_pos, stdout);
        fputc('\n', stdout);
        fflush(stdout);
    }

    template class Allocator<wchar_t>;
    template class BaseStrings<wchar_t>;
    template class CStrings<wchar_t>;
    template int remove_latin_letters<wchar_t>(wchar_t*, size_t) noexcept;

} // namespace cstring_
