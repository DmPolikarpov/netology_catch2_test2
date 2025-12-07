#include <iostream>

//подключаем макросы catch2
#include <catch2/catch_test_macros.hpp>

#include <cstdint>

struct ListNode
{
public:
    ListNode(int value, ListNode* prev = nullptr, ListNode* next = nullptr)
        : value(value), prev(prev), next(next)
    {
        if (prev != nullptr) prev->next = this;
        if (next != nullptr) next->prev = this;
    }

public:
    int value;
    ListNode* prev;
    ListNode* next;
};


class List
{
public:
    List()
        : m_head(new ListNode(static_cast<int>(0))), m_size(0),
        m_tail(new ListNode(0, m_head))
    {
    }

    virtual ~List()
    {
        Clear();
        delete m_head;
        delete m_tail;
    }

    bool Empty() { return m_size == 0; }

    unsigned long Size() { return m_size; }

    void PushFront(int value)
    {
        new ListNode(value, m_head, m_head->next);
        ++m_size;
    }

    void PushBack(int value)
    {
        new ListNode(value, m_tail->prev, m_tail);
        ++m_size;
    }

    int PopFront()
    {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_head->next->next);
        int ret = node->value;
        delete node;
        return ret;
    }

    int PopBack()
    {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_tail);
        int ret = node->value;
        delete node;
        return ret;
    }

    void Clear()
    {
        auto current = m_head->next;
        while (current != m_tail)
        {
            current = current->next;
            delete extractPrev(current);
        }
    }

private:
    ListNode* extractPrev(ListNode* node)
    {
        auto target = node->prev;
        target->prev->next = target->next;
        target->next->prev = target->prev;
        --m_size;
        return target;
    }

private:
    ListNode* m_head;
    ListNode* m_tail;
    unsigned long m_size;
};

TEST_CASE("List: method PushBack", "[PushBack]") {
    List list;

    list.PushBack(5);

    SECTION("with items") {
        REQUIRE(list.Size() == 1);
    }
}

TEST_CASE("List: method PushFront", "[PushFront]") {
    List list;

    list.PushFront(5);

    SECTION("with items") {
        REQUIRE(list.Size() == 1);
    }
}

TEST_CASE("List: method PopBack", "[PopBack]") {
    List list;

    SECTION("without items") {
        REQUIRE_THROWS_AS(list.PopBack(), std::runtime_error);
    }
}

TEST_CASE("List: method PopFront", "[PopFront]") {
    List list;

    SECTION("without items") {
        REQUIRE_THROWS_AS(list.PopFront(), std::runtime_error);
    }
}

TEST_CASE("List: combine methods", "[all methods]") {
    List list;

    SECTION("without items") {
        REQUIRE_THROWS_AS(list.PopFront(), std::runtime_error);
    }

    list.PushFront(5);
    SECTION("add 5 to front") {
        REQUIRE(list.Size() == 1);
    }

    list.PushBack(1);
    SECTION("add 1 to back") {
        REQUIRE(list.Size() == 2);
    }

    SECTION("pop one item from back") {
        REQUIRE(list.PopBack() == 1);
    }
}