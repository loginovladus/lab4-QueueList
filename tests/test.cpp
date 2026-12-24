#include <gtest/gtest.h>
#include <vector>
#include <forward_list.h>

TEST(ForwardList, can_create_nullptr_list) {
    ForwardList<int> L;
    ASSERT_TRUE(L.Size() == 0);
}

TEST(ForwardList, can_create_list_from_vector) {
    std::vector<int> x = {1, 2, 3, 4, 5};
    ASSERT_NO_THROW(ForwardList<int> L(x));
}

TEST(ForwardList, can_copy_list) {
    std::vector<int> x = {1, 2, 3, 4, 5};
    ForwardList<int> L1(x);
    ASSERT_NO_THROW(ForwardList<int> L2(L1));
}

TEST(Queue, can_create_nullptr_queue) {
    Queue<int> q;
    ASSERT_TRUE(q.Empty());
    ASSERT_TRUE(q.Size() == 0);
}

TEST(Queue, can_push_and_pop) {
    Queue<int> q;
    q.Push(1);
    q.Push(2);
    q.Push(3);

    ASSERT_FALSE(q.Empty());
    ASSERT_TRUE(q.Size() == 3);
    ASSERT_TRUE(q.Front() == 1);
    ASSERT_TRUE(q.Back() == 3);

    q.Pop();
    ASSERT_TRUE(q.Size() == 2);
    ASSERT_TRUE(q.Front() == 2);

    q.Pop();
    q.Pop();
    ASSERT_TRUE(q.Empty());
    ASSERT_TRUE(q.Size() == 0);
}

TEST(Queue, throws_when_empty) {
    Queue<int> q;
    ASSERT_ANY_THROW(q.Pop());
    ASSERT_ANY_THROW(q.Front());
    ASSERT_ANY_THROW(q.Back());
}

TEST(Deque, puch_front_and_push_back) {
    Deque<int> dq;
    dq.Push_Back(2);
    dq.Push_Front(1);
    dq.Push_Back(3);

    ASSERT_TRUE(dq.Size() == 3);
    ASSERT_TRUE(dq.Front() == 1);
    ASSERT_TRUE(dq.Back() == 3);
}

TEST(Deque, pop_front_and_pop_back) {
    Deque<int> dq;
    dq.Push_Back(1);
    dq.Push_Back(2);
    dq.Push_Back(3);

    dq.Pop_Back();
    ASSERT_TRUE(dq.Size() == 2);
    ASSERT_TRUE(dq.Back() == 2);

    dq.Pop_Front();
    ASSERT_TRUE(dq.Size() == 1);
    ASSERT_TRUE(dq.Front() == 2);
    ASSERT_TRUE(dq.Back() == 2);

    dq.Pop_Back();
    ASSERT_TRUE(dq.Empty());
    ASSERT_TRUE(dq.Size() == 0);
}

TEST(Deque, assign_operator_create_copy) {
    Deque<int> dq1;
    dq1.Push_Back(1);
    dq1.Push_Back(2);

    Deque<int> dq2 = dq1;
    dq2.Pop_Front();

    ASSERT_TRUE(dq1.Size() == 2);
    ASSERT_TRUE(dq1.Front() == 1);
    ASSERT_TRUE(dq2.Size() == 1);
    ASSERT_TRUE(dq2.Front() == 2);
}

TEST(Deque, throws_when_empty) {
    Deque<int> dq;
    ASSERT_ANY_THROW(dq.Pop_Front());
    ASSERT_ANY_THROW(dq.Pop_Back());
    ASSERT_ANY_THROW(dq.Front());
    ASSERT_ANY_THROW(dq.Back());
}


