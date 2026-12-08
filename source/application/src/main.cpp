#include <cassert>
#include <memory>
#include <print>
#include <type_traits>
#include <utility>

#include "unique_ptr.hpp"

struct Item
{
    inline static int live = 0;
    inline static int copies = 0;
    inline static int moves = 0;

    int value{0};

    explicit Item(int v)
        : value{v}
    {
        ++live;
    }

    Item(const Item& other)
        : value{other.value}
    {
        ++live;
        ++copies;
    }

    Item(Item&& other) noexcept
        : value{std::exchange(other.value, -1)}
    {
        ++live;
        ++moves;
    }

    Item& operator=(const Item&) = delete;
    Item& operator=(Item&&) = delete;

    ~Item()
    {
        --live;
    }

    static void reset_counts() noexcept
    {
        copies = 0;
        moves = 0;
    }
};

static_assert(!std::is_copy_constructible_v<UniquePtr<int>>);
static_assert(!std::is_copy_assignable_v<UniquePtr<int>>);
static_assert(std::is_nothrow_move_constructible_v<UniquePtr<int>>);
static_assert(std::is_nothrow_move_assignable_v<UniquePtr<int>>);

int main()
{
    UniquePtr<int> empty;
    assert(empty.get() == nullptr);
    std::println("[1] Default construction OK");

    Item::reset_counts();
    {
        Item original{10};

        UniquePtr<Item> fromLeftValue{original};
        assert((*fromLeftValue).value == 10);
        assert(Item::copies == 1 && Item::moves == 0);

        UniquePtr<Item> fromRightValue{std::move(original)};
        assert((*fromRightValue).value == 10);
        assert(original.value == -1);
        assert(Item::copies == 1 && Item::moves == 1);
    }
    assert(Item::live == 0);
    std::println("[2] Perfect forwarding OK");

    UniquePtr<int> num{5};
    assert(*num == 5);
    *num = 42;
    assert(*num.get() == 42);
    std::println("[3] operator* and get() OK");

    Item::reset_counts();
    {
        UniquePtr<Item> itemPtr{100};
        Item* addr = itemPtr.get();

        UniquePtr<Item> movedItemPtr{std::move(itemPtr)};
        assert(itemPtr.get() == nullptr);
        assert(movedItemPtr.get() == addr);
        assert(Item::live == 1 && Item::copies == 0 && Item::moves == 0);

        UniquePtr<Item> itemUniquePtr{200};
        assert(Item::live == 2);
        itemUniquePtr = std::move(movedItemPtr);
        assert(movedItemPtr.get() == nullptr);
        assert(itemUniquePtr.get() == addr);
        assert((*itemUniquePtr).value == 100);
        assert(Item::live == 1);

        UniquePtr<Item>& self = itemUniquePtr;
        itemUniquePtr = std::move(self);
        assert(itemUniquePtr.get() == addr);
        assert((*itemUniquePtr).value == 100);
    }
    assert(Item::live == 0);
    std::println("[4] Rule of Five OK");

    {
        UniquePtr<Item> itemUniquePtr{300};
        Item* raw = itemUniquePtr.detach();
        assert(itemUniquePtr.get() == nullptr);
        assert(raw != nullptr && raw->value == 300);
        assert(Item::live == 1);

        UniquePtr<Item> adopter;
        adopter.reset(raw);
        assert(adopter.get() == raw);

        Item* raw2 = adopter.detach();
        assert(adopter.get() == nullptr);
        assert(Item::live == 1);

        std::allocator<Item> alloc;
        std::destroy_at(raw2);
        alloc.deallocate(raw2, 1);
        assert(Item::live == 0);
    }
    std::println("[5] detach() OK");

    {
        UniquePtr<Item> itemUniquePtr{1};
        Item src{2};

        itemUniquePtr.reset(src);
        assert((*itemUniquePtr).value == 2);
        assert(Item::live == 2);

        itemUniquePtr.reset(Item{3});
        assert((*itemUniquePtr).value == 3);
        assert(Item::live == 2);

        itemUniquePtr.reset();
        assert(itemUniquePtr.get() == nullptr);
        assert(Item::live == 1);
    }
    assert(Item::live == 0);
    std::println("[6] reset() OK");

    std::println("All checks passed!");
    return 0;
}
