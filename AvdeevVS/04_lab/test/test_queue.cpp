#include "queue.h"

#include <gtest/gtest.h>

TEST(TQueue, can_create_queue_with_positive_length)
{
  ASSERT_NO_THROW(TQueue<int> q(5));
}

TEST(TQueue, cant_create_too_large_queue)
{
  ASSERT_ANY_THROW(TQueue<int> q(MAX_QUEUE_SIZE + 1));
}

TEST(TQueue, throws_when_create_queue_with_negative_length)
{
  ASSERT_ANY_THROW(TQueue<int> q(-5));
}

TEST(TQueue, throws_when_create_queue_with_zero_length)
{
  ASSERT_ANY_THROW(TQueue<int> q(0));
}

TEST(TQueue, can_create_copied_queue)
{
  TQueue<int> q(10);

  ASSERT_NO_THROW(TQueue<int> q1(q));
}

TEST(TQueue, copied_queue_is_equal_to_source_one)
{
  TQueue<int> q1(3);
  q1.push(0); q1.push(1); q1.push(3);
  TQueue<int> q2(q1);
  EXPECT_EQ(q1, q2);
}

TEST(TQueue, copied_queue_has_its_own_memory)
{
  TQueue<int> q1(3);
  q1.push(0); q1.push(1); q1.push(3);
  TQueue<int> q2(q1);
  q2.pop();
  EXPECT_FALSE(q1 == q2);
}

TEST(TQueue, copied_queue_keeps_logical_order_after_wraparound)
{
  TQueue<int> q1(3);
  q1.push(0); q1.push(1); q1.push(3);
  q1.pop();
  q1.push(4);
  TQueue<int> q2(q1);
  EXPECT_EQ(q1, q2);
}

TEST(TQueue, can_get_front_element)
{
  TQueue<int> q1(3);
  q1.push(0); q1.push(1); q1.push(3);
  ASSERT_NO_THROW(q1.pop());
}

TEST(TQueue, front_remove_element)
{
  TQueue<int> q1(3);
  q1.push(0); q1.push(1);
  int a = q1.pop();
  int b = q1.pop();
  EXPECT_NE(a, b);
}

TEST(TQueue, pop_returns_elements_in_fifo_order)
{
  TQueue<int> q(5);
  q.push(1); q.push(2); q.push(3);
  EXPECT_EQ(1, q.pop());
}

TEST(TQueue, push_throws_when_queue_is_full)
{
  TQueue<int> q(2);
  q.push(0); q.push(1);
  ASSERT_ANY_THROW(q.push(2));
}

TEST(TQueue, can_assign_queue_to_itself)
{
  TQueue<int> q1(3);
  q1.push(0); q1.push(1); q1.push(3);
  ASSERT_NO_THROW(q1 = q1);
}

TEST(TQueue, can_assign_queues_of_equal_size)
{
  TQueue<int> q1(3), q2(3);
  q1.push(0); q1.push(1); q1.push(3);
  q2.push(1); q2.push(2); q2.push(4);
  ASSERT_NO_THROW(q1 = q2);
}

TEST(TQueue, can_assign_queues_of_different_size)
{
  TQueue<int> q1(5), q2(2);
  ASSERT_NO_THROW(q1 = q2);
}

TEST(TQueue, assigned_queue_has_its_own_memory)
{
  TQueue<int> q1(2), q2(2);
  q2.push(1); q2.push(2);
  q1 = q2;
  q1.pop();
  EXPECT_NE(q1, q2);
}

TEST(TQueue, compare_equal_queues_return_true)
{
  TQueue<int> q1(3), q2(3);
  q1.push(0); q1.push(1); q1.push(3);
  q2.push(0); q2.push(1); q2.push(3);
  EXPECT_TRUE(q1 == q2);
}

TEST(TQueue, compare_queue_with_itself_return_true)
{
  TQueue<int> q1(3);
  q1.push(0); q1.push(1); q1.push(3);
  EXPECT_TRUE(q1 == q1);
}

TEST(TQueue, queues_with_different_size_are_not_equal)
{
  TQueue<int> q1(3), q2(4);
  EXPECT_NE(q1, q2);
}

TEST(TQueue, can_check_for_emptiness)
{
  TQueue<int> q1(3);
  EXPECT_NO_THROW(q1.is_empty());
}

TEST(TQueue, can_check_for_fullness)
{
  TQueue<int> q1(3);
  EXPECT_NO_THROW(q1.is_full());
}

TEST(TQueue, checking_queue_for_emptiness_return_true)
{
  TQueue<int> q1(3);
  EXPECT_TRUE(q1.is_empty());
}

TEST(TQueue, checking_queue_for_emptiness_return_false_after_push)
{
  TQueue<int> q1(3);
  q1.push(0);
  EXPECT_FALSE(q1.is_empty());
}

TEST(TQueue, checking_queue_for_fullness_return_true)
{
  TQueue<int> q1(3);
  q1.push(0); q1.push(1); q1.push(3);
  EXPECT_TRUE(q1.is_full());
}

TEST(TQueue, checking_queue_for_fullness_return_false_after_pop)
{
  TQueue<int> q1(3);
  q1.push(0); q1.push(1); q1.push(3);
  q1.pop();
  EXPECT_FALSE(q1.is_full());
}