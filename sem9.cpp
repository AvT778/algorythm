#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <stdexcept>

template <std::size_t N, class IsActive>
void print_cells(const std::array<int, N>& data, IsActive active) {
    for (std::size_t i = 0; i < N; ++i) {
        if (active(i)) std::cout << data[i];
        else std::cout << '-';
        std::cout << '|';
    }
}
template <std::size_t N>
struct TwoStacks {
    std::array<int, N> data{};
    std::size_t left = 0, right = N;
    void push_left(int x) {
        if (left == right) throw std::overflow_error("array");
        data[left++] = x;
    }
    void push_right(int x) {
        if (left == right) throw std::overflow_error("array");
        data[--right] = x;
    }
    int pop_left() {
        if (left == 0) throw std::underflow_error("left");
        return data[--left];
    }
    int pop_right() {
        if (right == N) throw std::underflow_error("right");
        return data[right++];
    }
};
template <std::size_t N>
struct Queue {
    static_assert(N > 0);
    std::array<int, N> data{};
    std::size_t head = 0, tail = 0, count = 0;
    void enqueue(int x) {
        if (count == N) throw std::overflow_error("queue");
        data[tail] = x;
        tail = (tail + 1) % N;
        ++count;
    }
    int dequeue() {
        if (count == 0) throw std::underflow_error("queue");
        int x = data[head];
        head = (head + 1) % N;
        --count;
        return x;
    }
};
template <std::size_t N>
struct Deque {
    static_assert(N > 0);
    std::array<int, N> data{};
    std::size_t head = 0, count = 0;
    void push_front(int x) {
        if (count == N) throw std::overflow_error("deque");
        head = (head + N - 1) % N;
        data[head] = x;
        ++count;
    }
    void push_back(int x) {
        if (count == N) throw std::overflow_error("deque");
        data[(head + count) % N] = x;
        ++count;
    }
    int pop_front() {
        if (count == 0) throw std::underflow_error("deque");
        int x = data[head];
        head = (head + 1) % N;
        --count;
        return x;
    }
    int pop_back() {
        if (count == 0) throw std::underflow_error("deque");
        --count;
        return data[(head + count) % N];
    }
};

// 10.1.1
void test_stack() {
    std::array<int, 6> data{};
    std::size_t top = 0;
    auto push = [&](int x) {
        if (top == data.size()) throw std::overflow_error("stack");
        data[top++] = x;
    };
    auto pop = [&]() {
        if (top == 0) throw std::underflow_error("stack");
        return data[--top];
    };
    auto show = [&](const char* op, bool removed = false, int result = 0) {
        std::cout << "S|" << op << '|';
        print_cells(data, [&](std::size_t i) { return i < top; });
        std::cout << top << '|';
        if (removed) std::cout << result;
        else std::cout << '-';
        std::cout << '\n';
    };
    show("Start");
    push(4); show("PUSH(4)");
    push(1); show("PUSH(1)");
    push(3); show("PUSH(3)");
    int first = pop();
    show("POP", true, first);
    push(8); show("PUSH(8)");
    int second = pop();
    show("POP", true, second);
    assert(first == 3 && second == 8 && top == 2);
    assert(data[0] == 4 && data[1] == 1);
}

// 10.1.2
void test_two() {
    TwoStacks<4> s;
    s.push_left(4); s.push_right(8);
    s.push_left(1); s.push_left(3);
    bool full = false;
    try { s.push_right(9); }
    catch (const std::overflow_error&) { full = true; }
    int first = s.pop_right();
    s.push_left(9);
    int second = s.pop_left();
    assert(full && first == 8 && second == 9);
    assert(s.left == 3 && s.right == 4);
    std::cout << "T|" << full << '|' << first << '|' << second 
                << '|' << s.left << '\n';
}

// 10.1.3
void test_queue_trace() {
    Queue<6> q;
    auto show = [&](const char* op, bool removed = false, int x = 0) {
        std::cout << "Q|" << op << '|';
        print_cells(q.data, [&](std::size_t i) {
            return (i + q.data.size() - q.head) % q.data.size() < q.count;
        });
        std::cout << q.head + 1 << '|' << q.tail + 1 << '|';
        if (removed) std::cout << x;
        else std::cout << '-';
        std::cout << '\n';
    };
    show("Start");
    q.enqueue(4); show("ENQUEUE(4)");
    q.enqueue(1); show("ENQUEUE(1)");
    q.enqueue(3); show("ENQUEUE(3)");
    int first = q.dequeue();
    show("DEQUEUE", true, first);
    q.enqueue(8); show("ENQUEUE(8)");
    int second = q.dequeue();
    show("DEQUEUE", true, second);
    assert(first == 4 && second == 1 && q.count == 2);
    assert(q.data[2] == 3 && q.data[3] == 8);
}

// 10.1.4
void test_queue_errors() {
    Queue<2> q;
    bool full = false, empty = false;
    q.enqueue(10); q.enqueue(20);
    try { q.enqueue(30); }
    catch (const std::overflow_error&) { full = true; }
    int a = q.dequeue();
    q.enqueue(30);
    int b = q.dequeue(), c = q.dequeue();
    try { q.dequeue(); }
    catch (const std::underflow_error&) { empty = true; }
    assert(full && empty && a == 10 && b == 20 && c == 30);
    std::cout << "E|" << full << '|' << a << '|' << b << '|' << c 
                << '|' << empty << '\n';
}

void test_deque() {
    Deque<3> d;
    bool full = false, empty = false;
    d.push_back(4); d.push_front(1); d.push_back(8);
    try { d.push_front(3); }
    catch (const std::overflow_error&) { full = true; }
    int a = d.pop_back(), b = d.pop_front(), c = d.pop_front();
    try { d.pop_back(); }
    catch (const std::underflow_error&) { empty = true; }
    assert(full && empty && a == 8 && b == 1 && c == 4);
    std::cout << "D|" << full << '|' << a << '|' << b << '|' << c
                << '|' << empty << '\n';
}

int main() {
    test_stack();
    test_two();
    test_queue_trace();
    test_queue_errors();
    test_deque();
    return 0;
}