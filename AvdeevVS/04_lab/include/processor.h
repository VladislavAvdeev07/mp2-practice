#ifndef __PROCESSOR_H__
#define __PROCESSOR_H__

#include <iostream>
#include <stdexcept>
#include <cstdlib>

using namespace std;

const double P_LOWER_LIMIT = 0.0;
const double P_UPPER_LIMIT = 1.0;

class TProcessor {
  double rate;
  int curr_id;
public:
  TProcessor(double);
  int GetCurrId() const noexcept;
  bool is_busy() const noexcept;
  void RunNewJob(int id) noexcept;
  void tick();
};

#endif
