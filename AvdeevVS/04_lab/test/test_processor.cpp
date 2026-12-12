#include "processor.h"

#include <gtest/gtest.h>

TEST(TProcessor, can_create_processor_with_valid_rate)
{
  ASSERT_NO_THROW(TProcessor p(0.5));
}

TEST(TProcessor, can_create_processor_with_rate_zero)
{
  ASSERT_NO_THROW(TProcessor p(0.0));
}

TEST(TProcessor, can_create_processor_with_rate_one)
{
  ASSERT_NO_THROW(TProcessor p(1.0));
}

TEST(TProcessor, throws_when_rate_below_limit)
{
  ASSERT_ANY_THROW(TProcessor p(-0.1));
}

TEST(TProcessor, throws_when_rate_above_limit)
{
  ASSERT_ANY_THROW(TProcessor p(1.5));
}

TEST(TProcessor, new_processor_is_free)
{
  TProcessor p(0.5);
  ASSERT_FALSE(p.is_busy());
}

TEST(TProcessor, can_get_current_job_identify)
{
  TProcessor p(0.5);
  p.RunNewJob(42);
  ASSERT_NO_THROW(p.GetCurrId());
}

TEST(TProcessor, new_processor_has_no_current_job)
{
  TProcessor p(0.5);
  ASSERT_EQ(-1, p.GetCurrId());
}

TEST(TProcessor, run_new_job_makes_processor_busy)
{
  TProcessor p(0.5);
  p.RunNewJob(42);
  ASSERT_TRUE(p.is_busy());
}

TEST(TProcessor, run_new_job_sets_current_id)
{
  TProcessor p(0.5);
  p.RunNewJob(42);
  ASSERT_EQ(42, p.GetCurrId());
}

TEST(TProcessor, run_new_job_on_busy_processor_does_not_overwrite)
{
  TProcessor p(0.5);
  p.RunNewJob(42);
  p.RunNewJob(99);
  ASSERT_EQ(42, p.GetCurrId());
}

TEST(TProcessor, tick_on_free_processor_does_nothing)
{
  TProcessor p(1.0);
  p.tick(); 
  ASSERT_EQ(-1, p.GetCurrId());
}

TEST(TProcessor, tick_on_free_processor_does_not_crash)
{
  TProcessor p(0.5);
  p.tick();   
  ASSERT_FALSE(p.is_busy());
}