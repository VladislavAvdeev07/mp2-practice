#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include "queue.h"
#include "JobStream.h"
#include "processor.h"

using namespace std;

const int FLOW_TASKS_DIM = 100;

double GetPercent(int a,int b) {
  if (b == 0) return 0.0;//throw domain_error("division by zero");
  return((static_cast<double>(a) / static_cast<double>(b)) * 100.0);
}
double ArithmeticMean(const vector<int>& v) {
  double sum = accumulate(v.begin(), v.end(), 0.0);
  if(v.size() == 0) return 0.0;//throw domain_error("division by zero");
  return sum / static_cast<double>(v.size());
}
void Input(double& generation_frequency,
  double& processor_performance, int& ticks, bool& flag2) {
  cout << " Введи частоту генерации (от 0.0 до 1.0) --> ";
  cin >> generation_frequency;
  cout << endl << " Введи производительность процессора (от 0.0 до 1.0) --> ";
  cin >> processor_performance;
  cout << endl << " Введи число тактов имитации (>=1) --> ";
  cin >> ticks;
  cout << endl << " Хотим ли видеть имитацию потактово?(1-да,0-нет) --> ";
  cin >> flag2;
  cout << endl;
}
void OutputOnTick(int ticks, int ticks_for_cycle,
   int task, const TQueue<int>& flow_task, const TProcessor& processor) {
  cout << " Такт: " << ticks - ticks_for_cycle + 1 << endl;
  cout << " выданная инструкция --> " << (task == -1 ? "нет" : to_string(task)) << endl;
  cout << " поток инструкций --> " << flow_task << endl;
  cout << " Процессор занят? --> " << boolalpha << processor.is_busy() << endl;
  cout << " Исполняемая инструкция --> " << processor.GetCurrId() << endl;
  cout << "------------------------------------------------" << endl << endl;
}
void FinalOutput(int instructions_issued, const vector<int>& perform_ticks, int ref_provide_service,
  int idle_ticks, int ticks) {
  cout << endl << " Размер очереди потока инструкций --> " << FLOW_TASKS_DIM << endl;
  cout << " Выданных инструкций --> " << instructions_issued << endl;
  cout << " Выполнено инструкций --> " << perform_ticks.size() << endl;
  cout << " Число отказов в обслуживании --> " << ref_provide_service << endl;
  cout << " Процент отказов в обслуживании -->" << GetPercent(ref_provide_service, instructions_issued)
    << "%" << endl;
  cout << " Число тактов простоя процессора --> " << idle_ticks << endl;
  cout << " Процент тактов простоя --> " << GetPercent(idle_ticks, ticks) << "%" << endl;
  cout << " Среднее число тактов на инструкцию --> " << ArithmeticMean(perform_ticks) << endl << endl;
}
int main()
{
  try {
    system("color F1"); //5-violet 0-black 1-indigo
    setlocale(LC_ALL, "Russian");

    cout << " Имитационное моделирование системы обслуживания потока заданий на ЭВМ " << endl << endl;
    double generation_frequency, processor_performance;
    int ticks;
    int ticks_for_cycle;
    bool flag1 = true;
    bool flag2 = true;
    while (flag1) {
      int ref_provide_service = 0;
      int idle_ticks = 0;
      int instructions_issued = 0;
      vector<int> perform_ticks;
      int per_ticks=0;
      Input(generation_frequency,processor_performance, ticks,flag2);
      if (ticks <= 0) throw invalid_argument("invalid number of operating tacts");
      ticks_for_cycle = ticks;
      TQueue<int> flow_task(FLOW_TASKS_DIM);
      TProcessor processor(processor_performance);
      TJobStream generator(generation_frequency);
      while (ticks_for_cycle) {
        int task = generator.GetNewJob();
        if (task != -1) {
          instructions_issued++;
          if (!flow_task.is_full()) flow_task.push(task);
          else ref_provide_service++;
        }
        if (!processor.is_busy()) {
          if (per_ticks > 0) perform_ticks.push_back(per_ticks);
          per_ticks = 0;
          if (flow_task.is_empty()) idle_ticks++;
          else processor.RunNewJob(flow_task.pop());
        }
        else {
          per_ticks++;
          processor.tick();
        } 
        if (flag2) 
          OutputOnTick(ticks, ticks_for_cycle, task, flow_task, processor);
        ticks_for_cycle--;
      }
      FinalOutput(instructions_issued, perform_ticks, ref_provide_service, idle_ticks, ticks);
      cout << " Повторим для других параметров? (1 - да, 0 - нет) --> ";
      cin >> flag1;
    }
    cout << endl << endl << "=============Имитация завершена===============" << endl;;
  }
  catch (const exception& e) {
    cerr << "Fatal --> " << e.what() << endl;
  }
  return 0; 
}
