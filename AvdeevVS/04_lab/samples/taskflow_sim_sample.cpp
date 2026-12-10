#include <iostream>
#include "stack.h"

using namespace std;

int main()
{
  try {
    system("color F1"); //5-violet 0-black 1-indigo
    setlocale(LC_ALL, "Russian");

    cout << "Скомпилилось" << endl;
  }
  catch (const exception& e) {
    cerr << "Fatal --> " << e.what() << endl;
  }
  return 0; 
}
