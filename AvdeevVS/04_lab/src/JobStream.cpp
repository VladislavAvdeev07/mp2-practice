#include "JobStream.h"

TJobStream::TJobStream(double in) {
  if (in<LOWER_LIMIT || in>UPPER_LIMIT)
    throw out_of_range("incorrect generation frequency");
  this->intensity = in;
  this->next_id = 0;
}

int TJobStream::GetNewJob() {
  double random = (double)rand() / RAND_MAX;
  if (random < intensity) {
    next_id++;
    return next_id;
  }
  else {
    return -1;
  }
}