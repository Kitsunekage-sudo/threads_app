/*
    Реалізуйте завдання "Виробник-Споживач" з використанням безпечної черги. 
    Виробник повинен додавати завдання у чергу, 
    а споживачі витягувати їх та обробляти.
*/
#include <iostream>
#include <chrono>
#include <thread>
#include <mutex>
#include <vector>
#include <string>

using namespace std;
using namespace std::chrono_literals;

vector<string> tasks;

void manufacturer(string task) {
    mutex m;
    this_thread::sleep_for(5000ms);
    m.lock();
    tasks.push_back(task);
    m.unlock();
    cout << "Task push_back ..." << endl;
}

void client() {
    mutex m;
    this_thread::sleep_for(2000ms);
    m.lock();
    if (tasks.size() > 0) {
        tasks.pop_back();
    }
    m.unlock();
    cout << "Task pop_back ..." << endl;
}

void print_tasks() {
    mutex m;
    m.lock();
    for (auto& task : tasks)
    {
        this_thread::sleep_for(5000ms);
        cout << task << endl;
    }
    m.unlock();
}

int main()
{
    vector<string> tasks;
    thread thread_manufacturer_1(manufacturer, "A new task 1");
    thread thread_manufacturer_2(manufacturer, "A new task 2");

    thread thread_client_1(client);
    thread thread_client_2(client);
    thread thread_client_3(client);
    thread thread_client_4(client);
    thread thread_client_5(client);
    thread thread_print_task(print_tasks);



    thread_manufacturer_1.join();
    thread_manufacturer_2.join();
    thread_client_1.join();
    thread_client_2.join();
    thread_client_3.join();
    thread_client_4.join();
    thread_client_5.join();
    thread_print_task.join();
    return 0;
}

