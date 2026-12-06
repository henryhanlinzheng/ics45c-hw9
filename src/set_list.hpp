#ifndef SET_LIST_HPP
#define SET_LIST_HPP

#include <algorithm>
#include <functional>
#include <iterator>
#include <memory>
#include <ranges>

template <typename T>
class SetList {
    struct ListNode {
        T data;
        std::shared_ptr<ListNode> next;
    };

public:
    class ListIterator {
    public:
        // Iterator traits - think carefully about what each one should be:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        explicit ListIterator(std::shared_ptr<ListNode> ptr = nullptr) : ptr{std::move(ptr)} {}

        ListIterator& operator++() {       // pre-increment
            ptr = ptr->next;
            return *this;
        }
        ListIterator operator++(int) {     // post-increment
            ListIterator old = *this;
            ++*this;
            return old;
        }

        T& operator*() const { return ptr->data; }
        T* operator->() const { return &ptr->data; }

        bool operator==(const ListIterator& other) const = default;

    private:
        std::shared_ptr<ListNode> ptr;
    };

    // Container traits:
    using value_type = T;
    using iterator = ListIterator;
    // Normally there would be a const_iterator too

    SetList() = default;

    // construct from any input range, inserting each element
    template <std::ranges::input_range Rng>
    explicit SetList(Rng&& rng);

    ListIterator begin() { return ListIterator{head}; }
    ListIterator end() { return ListIterator{}; }

    // true iff value is in this SetList
    bool contains(const T& value);

    // inserts value at the front if it is not already here;
    // returns an iterator to the value
    ListIterator insert(T value);

private:
    std::shared_ptr<ListNode> head = nullptr;
};

#endif