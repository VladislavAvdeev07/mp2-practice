#ifndef __POSTFIX_FORM_H__
#define __POSTFIX_FORM_H__

#include "stack.h"
#include "token.h"
#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <iomanip>
#include <set>

using namespace std;

class ArExpression {

  string expr;
  vector<Token*> tokens;

  void Tokenization(const string&);
  void Vector_Filling(vector<pair<char, double>>&) const;
  bool Mathematically_Correct() const;
  void Unique_Variables(set<string>&) const;

public:
  explicit ArExpression(const string&, const vector<Token*>&);
  ~ArExpression();
  ArExpression(const ArExpression&) = delete;
  ArExpression(ArExpression&&) noexcept;
  ArExpression& operator=(const ArExpression&) = delete;
  ArExpression& operator=(ArExpression&&) noexcept;

  string GetPostfix() const;
  double Compute() const;
  friend istream& operator>>(istream& in, ArExpression& ae) {
    string s;
    if (getline(in, s)) {
      try {
        ae = ArExpression(s);
      }
      catch (const invalid_argument& e) {
        in.setstate(ios::failbit);
      }
    }
    return in;
  }
  friend ostream& operator<<(ostream& out, const ArExpression& ae) {
    out << ae.expr;
    return out;
  };
};

#endif