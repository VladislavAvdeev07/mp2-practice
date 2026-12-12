#ifndef __JOB_STREAM_H__
#define __JOB_STREAM_H__

#include <iostream>
#include <stdexcept>
#include <cstdlib>

using namespace std;

const double LOWER_LIMIT = 0.0;
const double UPPER_LIMIT = 1.0;

class TJobStream {
private:
  double intensity;
  int next_id;
public:
  TJobStream(double);
  int GetNewJob();
};
#endif