#ifndef __QUEUE_H__
#define __QUEUE_H__

#include <iostream>
#include <stdexcept>

using namespace std;

const int MAX_QUEUE_SIZE = 1000000;
const int MINUS_ONE = -1;
const int ONE = 1;
const int ZERO = 0;

template<typename T>
class TQueue {
  int size, Hi, Li, count;
  T* pMem;

  int NextIndex(int i,int k) const noexcept { return (i + k) % size; }
public:
  TQueue(int sz) {
    if (sz > MAX_QUEUE_SIZE) throw length_error("The queue size is too large");
    if (sz <= 0) throw length_error("The queue size is less than zero or zero");
    this->size = sz;
    this->Hi = MINUS_ONE;
    this->Li = ZERO;
    this->count = ZERO;
    this->pMem = new T[sz];
  }
  TQueue(const TQueue<T>& q) {
    this->size = q.size;
    this->Hi = q.Hi;
    this->count = q.count;
    this->Li = q.Li;
    pMem = new T[size];
    for (int i = 0; i < count; i++)
      pMem[NextIndex(Li,i)] = q.pMem[NextIndex(Li, i)];
  }
  TQueue(TQueue<T>&& q) noexcept {
    this->size = q.size; q.size = 0;
    this->Hi = q.Hi; q.Hi = -1;
    this->count = q.count; q.count = 0;
    this->Li = q.Li; q.Li = 0;
    this->pMem = q.pMem;
    q.pMem = nullptr;
  }
  ~TQueue() { delete[] this->pMem; }
  const TQueue& operator=(const TQueue& q) {
    if (this == &q) return *this;
    if (this->size != q.size) {
      delete[] pMem;
      pMem = new T[q.size];
    }
    this->size = q.size;
    this->Hi = q.Hi;
    this->count = q.count;
    this->Li = q.Li;
    for (int i = 0; i < count; i++)
      pMem[NextIndex(Li, i)] = q.pMem[NextIndex(Li, i)];
    return *this;
  }
  TQueue& operator=(TQueue&& q) noexcept{
    if (this == &q) return *this;
    this->size = q.size; q.size = 0;
    this->Hi = q.Hi; q.Hi = -1;
    this->count = q.count; q.count = 0;
    this->Li = q.Li; q.Li = 0;
    delete[] pMem;
    this->pMem = q.pMem;
    q.pMem = nullptr;
    return *this;
  }
  bool is_full() const noexcept {return count == size;}
  bool is_empty() const noexcept {return count == 0;}
  T pop() {
    if (is_empty()) throw out_of_range("pop::The queue is empty");
    T value = pMem[Li];
    Li = NextIndex(Li,ONE);
    count--;
    return value;
  }
  void push(const T& el) {
    if (is_full()) throw out_of_range("push::The queue is full");
    Hi = NextIndex(Hi,ONE);
    pMem[Hi] = el;
    count++;
  }
  bool operator==(const TQueue<T>& q) const {
    if (size != q.size || count != q.count) return false;
    for (int i = 0; i < count; i++)
      if (pMem[NextIndex(Li, i)] != q.pMem[q.NextIndex(q.Li, i)])
        return false;
    return true;
  }
  bool operator!=(const TQueue<T>& q) const { return !(*this == q); }
  friend ostream& operator<<(ostream& out, const TQueue& q) {
    if (q.is_empty()) {
      out << "[ ]";
      return out;
    }
    out << "[ ";
    for (int i = 0; i < q.count; i++) {
      out << q.pMem[q.NextIndex(q.Li, i)] << ' ';
    }
    out << "]";
    return out;
  }
};
#endif