#ifndef UNIQUE_PTR_HPP
#define UNIQUE_PTR_HPP

#include <cassert>
#include <concepts>
#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>

template <typename T>
class UniquePtr
{
private:
    void destroy() noexcept
    {
        if (ptr_ != nullptr)
        {
            std::destroy_at(ptr_);
            allocator_.deallocate(ptr_, 1);
            ptr_ = nullptr;
        }
    }

public:
    UniquePtr() noexcept = default;

    template <typename U> requires (!std::same_as<std::remove_cvref_t<U>, UniquePtr> && std::constructible_from<T, U>)
    explicit UniquePtr(U&& value) : ptr_{allocator_.allocate(1)}
    {
        std::construct_at(ptr_, std::forward<U>(value));
    }

    ~UniquePtr() noexcept
    {
        destroy();
    }

    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    UniquePtr(UniquePtr&& other) noexcept
        : ptr_{std::exchange(other.ptr_, nullptr)}
    {
    }

    UniquePtr& operator=(UniquePtr&& other) noexcept
    {
        if (this != &other)
        {
            destroy();
            ptr_ = std::exchange(other.ptr_, nullptr);
        }
        return *this;
    }

    [[nodiscard]] T& operator*() const noexcept
    {
        assert(ptr_ != nullptr);
        return *ptr_;
    }

    [[nodiscard]] T* get() const noexcept
    {
        return ptr_;
    }

    [[nodiscard]] T* detach() noexcept
    {
        return std::exchange(ptr_, nullptr);
    }

    void reset(T* new_ptr = nullptr) noexcept
    {
        if (ptr_ != new_ptr)
        {
            destroy();
            ptr_ = new_ptr;
        }
    }

    template <typename U> requires (!std::same_as<std::remove_cvref_t<U>, T*> && !std::same_as<std::remove_cvref_t<U>, std::nullptr_t> && std::constructible_from<T, U>)
    void reset(U&& value)
    {
        T* new_ptr = allocator_.allocate(1);
        std::construct_at(new_ptr, std::forward<U>(value));
        destroy();
        ptr_ = new_ptr;
    }

private:
    [[no_unique_address]] std::allocator<T> allocator_{};
    T* ptr_{nullptr};
};

#endif
