#include "processor.h"

TProcessor::TProcessor(double r) {
  if (r<P_LOWER_LIMIT || r>P_UPPER_LIMIT)
    throw out_of_range("incorrect processor performance");
  this->rate = r;
  this->curr_id = -1;
}

int TProcessor::GetCurrId() const noexcept {
  return this->curr_id;
}

bool TProcessor::is_busy() const noexcept{
  return this->curr_id != -1;
}

void TProcessor::RunNewJob(int id) noexcept {
  if (is_busy()) return;
    //throw logic_error("processor is busy");
  this->curr_id = id;
}

void TProcessor::tick() {
  double random;
  if (is_busy()) {
    random = (double)rand() / RAND_MAX;
    if (random < rate) curr_id = -1;
  }
}