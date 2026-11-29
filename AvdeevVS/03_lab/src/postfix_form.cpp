#include "postfix_form.h"

ArExpression::~ArExpression() {
  for (int i = 0; i < tokens.size(); i++) {
    delete tokens[i];
  }
}

ArExpression::ArExpression(ArExpression&& ae) noexcept {
  this->expr = ae.expr;
  for (int i = 0; i < ae.tokens.size(); i++) {
    tokens.push_back(ae.tokens[i]);
  }
  ae.tokens.clear();
  ae.expr.clear();
}

ArExpression& ArExpression::operator=(ArExpression&& ae) noexcept {
  if (this == &ae) return *this;
  this->expr = ae.expr;
  for (int i = 0; i < tokens.size(); i++) {
    delete tokens[i];
  }
  this->tokens.clear();
  for (int i = 0; i < ae.tokens.size(); i++) {
    tokens.push_back(ae.tokens[i]);
  }
  ae.tokens.clear();
  ae.expr.clear();
  return *this;
}

void ArExpression::Tokenization(const string& s) {
  string op_and_br = "+-*/()";
  for (int i = 0; i < s.size(); i++) {
    if (s[i] == '(') {
      tokens.push_back(new TokenOpenBracket()); 
      continue;
    }
    if (s[i] == ')') {
      tokens.push_back(new TokenCloseBracket()); 
      continue;
    }

    if (s[i] == '*' || s[i] == '/') {
      tokens.push_back(new TokenOperation(s[i], High));
      continue;
    }
    if ((i == 0 || s[i - 1] == '(') && s[i] == '-') {
      tokens.push_back(new TokenOperation(s[i], Unary));
      continue;
    }
    else if (s[i] == '+' || s[i] == '-') {
      tokens.push_back(new TokenOperation(s[i], Low));
      continue;
    }

    if (isalpha(s[i]) || s[i] == '_') {
      string support;
      string op = "+-*/";
      support += s[i];
      while (i + 1 < s.size() && op.find(s[i + 1]) == string::npos && s[i + 1]!=')') {
        i++;
        if (isdigit(s[i]) || s[i] == '_' || isalpha(s[i])) support += s[i];
        else throw invalid_argument("The expression have invalid identifier");
      }
      tokens.push_back(new TokenOperand(support));
      continue;
    }

    if (isdigit(s[i])) {
      int number_of_points = 0;
      string support;
      string op = "+-*/";
      support += s[i];
      while (i + 1 < s.size() && op.find(s[i + 1]) == string::npos && s[i + 1] != ')') {
        i++;
        if (s[i] == '.') number_of_points++;
        if (number_of_points > 1) throw invalid_argument("The expression have invalid constant");
        if (isdigit(s[i]) || s[i] == '.') support += s[i];
        else throw invalid_argument("The expression have invalid constant");
      }
      //tokens.push_back(new TokenConstant(stod(support)));
      istringstream iss(support);
      iss.imbue(std::locale::classic()); 
      double val;
      iss >> val;
      tokens.push_back(new TokenConstant(val));
      continue;
    }

    if(op_and_br.find(s[i]) == string::npos&&(!isalpha(s[i]))&&(!isdigit(s[i])))
      throw invalid_argument("The expression is lexically incorrect");
  }
}

void ArExpression::Unique_Variables(set<string>& vars) const {
  for (int i = 0; i < tokens.size(); i++) {
    if (tokens[i]->isOperand())  
      vars.insert(static_cast<const TokenOperand*>(tokens[i])->operand);
  }
}

bool ArExpression::Mathematically_Correct()  const{
  if (tokens.empty()) return false;
  if (tokens.size() == 1 && !(tokens[0]->isOperand()||tokens[0]->isConstant())) return false;
  TStack<char> bracket(tokens.size());
  string br = "()";
  for (int i = 0; i < tokens.size(); i++) {      //bracketed sequence
    if (tokens[i]->isOpenBracket()) bracket.push('(');
    if (tokens[i]->isCloseBracket()) {
      if (bracket.is_empty()) return false;
      bracket.pop();
    }
  }
  if (!bracket.is_empty()) return false;
  //------------------------------------
  for (int i = 0; i < tokens.size()-1; i++) { 
    Token* curr = tokens[i], *next = tokens[i+1];
    if (curr->isOperation() && next->isOperation()) return false;
    if (curr->isOpenBracket() && next->isCloseBracket()) return false;
    if (curr->isOperation() && next->isCloseBracket()) return false;
    if (curr->isOpenBracket() && next->isOperation()
      && static_cast<TokenOperation*>(next)->operation != '-') return false;
    if ((curr->isConstant() || curr->isOperand() || curr->isCloseBracket())
      && next->isOpenBracket()) return false;
    if (curr->isCloseBracket() && (next->isConstant() 
      ||next->isOperand())) return false;
   }
  //------------------------------------
  if (tokens[0]->isOperation() 
    && static_cast<TokenOperation*>(tokens[0])->operation != '-') return false; //front and back of tokens
  if (tokens[tokens.size()-1]->isOperation()) return false;
  return true;
}

ArExpression::ArExpression(const string& s) {
  string s_clean;
  s_clean.reserve(s.size());
  for (int i = 0; i < s.size(); i++) {
    if (s[i] != ' ') s_clean += s[i];
  }
  /*for (int i = 0; i < s_clean.size(); i++) {
    s_clean[i] = toupper(s_clean[i]);
  }*/
  Tokenization(s_clean);
  if (!Mathematically_Correct()) {
    for (int i = 0; i < tokens.size(); i++) {
      delete tokens[i];
    }
    throw invalid_argument("The expression is mathematically incorrect");
  }
  this->expr = s_clean;
}

vector<const Token*> ArExpression::GetPostfix() const {
  vector<const Token*> pf;
  TStack<const Token*> oper(tokens.size());
  for (int i = 0; i < tokens.size(); i++) {
    if (tokens[i]->isOperand() || tokens[i]->isConstant()) pf.push_back(tokens[i]);
    if (tokens[i]->isOpenBracket()) oper.push(tokens[i]);
    if (tokens[i]->isCloseBracket()) {
      while (!oper.is_empty() && !oper.top()->isOpenBracket()) {
        pf.push_back(oper.top());
        oper.pop();
      }
      if (!oper.is_empty() && oper.top()->isOpenBracket()) oper.pop();
    }
    if (tokens[i]->isOperation()) {
      Priority curr_priority = static_cast<const TokenOperation*>(tokens[i])->priority;
      if (curr_priority == Unary)  oper.push(tokens[i]);
      else {
        while (!oper.is_empty() && oper.top()->isOperation()) {
          Priority top_priority = static_cast<const TokenOperation*>(oper.top())->priority;
          if (top_priority >= curr_priority) {
            pf.push_back(oper.top());
            oper.pop();
          }
          else break;
        }
        oper.push(tokens[i]);
      }
    }
  }
  while (!oper.is_empty()) {
    pf.push_back(oper.top());
    oper.pop();
   }
  return pf;
}

void ArExpression::Vector_Filling(vector<pair<string, double>>& vp) const {
  vp.clear();
  set<string> vars;
  Unique_Variables(vars);
  for (string c : vars) {
    vp.push_back({ c , 0.0 });
  }
  double value;
  for (int i = 0; i < vp.size(); i++) {
    cout << " ¬веди переменную " << vp[i].first << " --> " << flush;;
    while (!(cin >> value)) {
      cin.clear();
      cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    vp[i].second = value;
  }
}

double ArExpression::Compute() const {
  vector<pair<string, double>> v;
  Vector_Filling(v);
  //if (v.size() == 0) throw invalid_argument("Vector of meanings is empty");
  TStack<double> st(tokens.size());
  vector<const Token*> pfex = GetPostfix();
  for (int i = 0; i < pfex.size(); i++) {
    if (pfex[i]->isConstant()) {
      st.push(static_cast<const TokenConstant*>(pfex[i])->value);
    }
    else if (pfex[i]->isOperand()) {
      bool found = false;
      for (int j = 0; j < v.size(); j++) {
        if (v[j].first == static_cast<const TokenOperand*>(pfex[i])->operand) {
          st.push(v[j].second);
          found = true;
          break;
        }
      }
      if (!found) throw invalid_argument("There is no required value");
    }
    else {
      const TokenOperation* op_token = static_cast<const TokenOperation*>(pfex[i]);
      if (op_token->priority == Unary) {
        if (st.is_empty()) throw invalid_argument("Not enough operands for unary minus");
        double arg = st.top();
        st.pop();
        st.push(-arg);
      }
      else {
        double arg1, arg2;
        if (!st.is_empty()) {
          arg2 = st.top();
          st.pop();
        }
        if (!st.is_empty()) {
          arg1 = st.top();
          st.pop();
        }
        switch (static_cast<const TokenOperation*>(pfex[i])->operation) {
        case '+':
          st.push(arg1 + arg2);
          break;
        case '-':
          st.push(arg1 - arg2);
          break;
        case '*':
          st.push(arg1 * arg2);
          break;
        case '/':
          if (arg2 == 0.0) throw domain_error("Division by zero");
          st.push(arg1 / arg2);
          break;
        default:
          throw invalid_argument("Unknown operation");
          break;
        }
      }
    }
  }
  if (st.is_empty()) throw invalid_argument("Empty result");
  return st.top();
}

void ArExpression::PrintPostfix() const {
  vector<const Token*> pf = GetPostfix();
  for (int i = 0; i < pf.size(); i++) {
    cout << pf[i]->GetText() << ' ';
  }
  cout << endl;
}