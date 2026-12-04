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
#include <sstream>
#include <locale>

using namespace std;

class ArExpression {

  string expr;
  vector<Token*> tokens;

  string GetOperandsToken(int& ,const string&);
  double GetConstantsToken(int& , const string& );
  void Tokenization(const string&);

  void Vector_Filling(vector<pair<string, double>>&) const;
  bool Mathematically_Correct() const;
  void Unique_Variables(set<string>&) const;

public:
  explicit ArExpression(const string&);
  ~ArExpression();
  ArExpression(const ArExpression&) = delete;
  ArExpression(ArExpression&&) noexcept;
  ArExpression& operator=(const ArExpression&) = delete;
  ArExpression& operator=(ArExpression&&) noexcept;

  vector<const Token*> GetPostfix() const;
  void PrintPostfix() const;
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
    //out << ae.expr;
    for (int i = 0; i < ae.tokens.size(); i++) {
      out << ae.tokens[i]->GetText();
    }
    return out;
  };
};

#endif