#ifndef C_STRINGS
#define C_STRINGS
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <unistd.h> // PAGE_SIZE
#include <stddef.h> // size_t
#include <stdint.h>
#include <cwchar>   // wcrtomb, mbstate_t

// without realloc page includes sizeof(wchar) * 8 * 1024 bits: 1024 wchart elements
namespace cstring_ {

    extern const size_t PAGE_SIZE;       // bytes
    extern const size_t CACHE_LINE_SIZE; // bytes
    static constexpr unsigned short STR_BUFFSIZE { 1024 };

    [[noreturn]] void fatal_alloc() noexcept; // не влезло в память -> stderr + exit(1)

    template<typename T>
    class Allocator {
    public:
        Allocator() noexcept;
        ~Allocator() noexcept;
        Allocator(const Allocator&)            = delete;
        Allocator& operator=(const Allocator&) = delete;

        T*   allocate()   noexcept;
        void deallocate(T* ptr) noexcept;
        T*   read()       noexcept; // вернуть и сдвинуть read_pos_
        T*   pget()       noexcept; // вернуть не сдвигая
        void reset_read() noexcept;

        T*       base()       noexcept;
        const T* base() const noexcept;

    private:
        struct FreeNode { FreeNode* next; };

        bool grow() noexcept;

        void*     mem_;
        size_t    capacity_;
        size_t    used_;
        FreeNode* free_list_;
        size_t    read_pos_;
    };

    template<typename T>
    int remove_latin_letters(T* buf, size_t n) noexcept; // в сигнатуре, только встроенные типы. Возвращает новую длину.

    template<typename T>
    class BaseStrings {
    public:
        BaseStrings() noexcept;
        ~BaseStrings() noexcept;
        BaseStrings(const BaseStrings&)            = delete;
        BaseStrings& operator=(const BaseStrings&) = delete;

        const T push_back(T c) noexcept;
        size_t  size() const noexcept;
        T*      read()  noexcept;
        T*      pget()  noexcept;

        T&       operator[](size_t i)       noexcept; // O(1), contiguous
        const T& operator[](size_t i) const noexcept;

    protected:
        Allocator<T> allocator_;
        size_t       arr_size_;
    };

    template<typename T>
    class CStrings : public BaseStrings<T> {
    public:
        CStrings& remove_latin() noexcept;
        void      stdout_()      noexcept;
    };

} // namespace cstring_
#endif // C_STRINGS
