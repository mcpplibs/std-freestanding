// The bodies of what std::shared_ptr counts with, and std::nothrow, which libc++ keeps in its compiled library
// (libcxx/src/memory.cpp, libcxx/src/new.cpp).
//
// The synthesised `__config_site' says that there are no threads, so the counts are plain numbers, here as in <memory>.
#include <__verbose_abort>
#include <memory>
#include <new>

const std::nothrow_t std::nothrow{};

std::__shared_count::~__shared_count() {}
std::__shared_weak_count::~__shared_weak_count() {}

void std::__shared_weak_count::__release_weak() noexcept {
    if (std::__libcpp_atomic_refcount_decrement(__shared_weak_owners_) == -1) __on_zero_shared_weak();
}

// What std::weak_ptr::lock does, where somebody still has the object.
std::__shared_weak_count* std::__shared_weak_count::lock() noexcept {
    if (__shared_owners_ == -1) return nullptr;
    std::__libcpp_atomic_refcount_increment(__shared_owners_);
    return this;
}

const void* std::__shared_weak_count::__get_deleter(const type_info&) const noexcept { return nullptr; }

// A class with a function that nobody defined, as the two above, has this in its place. Weak: a program that says what went
// wrong has its own.
extern "C" [[noreturn, gnu::weak]] void __cxa_pure_virtual() { std::__libcpp_verbose_abort("a function that nobody defined was called"); }
