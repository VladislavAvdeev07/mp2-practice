#include "TJobStream.h"

#include <gtest/gtest.h>

TEST(TJobStream, can_create_jobstream_with_positive_intensity)
{
  ASSERT_NO_THROW(TJobStream js(0.3));
}

TEST(TJobStream, can_create_jobstream_with_intensity_below_limit)
{
  ASSERT_ANY_THROW(TJobStream js(-0.1));
}

TEST(TJobStream, can_create_jobstream_with_intensity_higher_limit)
{
  ASSERT_ANY_THROW(TJobStream js(1.5));
}

TEST(TJobStream, can_get_new_job)
{
  TJobStream js(0.1);
  ASSERT_NO_THROW(js.GetNewJob());
}

TEST(TJobStream, new_job_identify_is_correct) {
  TJobStream js(0.1);
  int job = js.GetNewJob();
  ASSERT_TRUE(job == -1 || job >= 1);
}