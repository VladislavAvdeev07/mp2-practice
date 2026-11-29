#ifndef __TOKEN_H__
#define __TOKEN_H__

#include <iostream>
#include <string>
#include <cstdio>
#include <sstream>
#include <iomanip> 
#include <locale>  

using namespace std;

struct Token {
  virtual ~Token() = default;
  virtual string GetText() const = 0;

  virtual bool isOperation()    const { return false; }
  virtual bool isOperand()      const { return false; }
  virtual bool isConstant()     const { return false; }
  virtual bool isOpenBracket()  const { return false; }
  virtual bool isCloseBracket() const { return false; }
};

struct TokenOpenBracket : Token {
  string GetText() const override { return "("; }
  bool isOpenBracket() const override { return true; }
};

struct TokenCloseBracket : Token {
  string GetText() const override { return ")"; }
  bool isCloseBracket() const override { return true; }
};

struct TokenConstant : Token {
  double value;
  explicit TokenConstant(double d) :value(d) {};
  string GetText() const override { 
    ostringstream oss;
    oss.imbue(std::locale::classic());
    oss << std::setprecision(15) << value;
    return oss.str();
  }
  bool isConstant() const override { return true; }
};

enum Priority { Low = 1, High = 2, Unary = 3 };
struct TokenOperation : Token {
  char operation;
  Priority priority;
  explicit TokenOperation(char c, Priority p) : operation(c), priority(p) {}
  string GetText() const override { return string(1, operation); }
  bool isOperation() const override { return true; }
};

struct TokenOperand : Token {
  string operand;
  explicit TokenOperand(string s) :operand(s) {};
  string GetText() const override { return operand; }
  bool isOperand() const override { return true; }
};
#endif