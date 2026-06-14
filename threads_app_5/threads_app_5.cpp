#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
using namespace std;

class CarAssemblyLine {
private:
    queue<int> orders;
    mutex mtx;
    condition_variable cv;
    atomic<bool> working{ true };

public:
    void add_order(int car_id) {
        lock_guard<mutex> lock(mtx);
        orders.push(car_id);
        cv.notify_one();
    }

    void worker(string worker_name, string task) {
        while (working) {
            unique_lock<mutex> lock(mtx);
            cv.wait(lock, [this] { return !orders.empty() || !working; });

            if (!working && orders.empty()) break;

            int car_id = orders.front();
            orders.pop();
            lock.unlock();

            // Виконуємо роботу
            cout << worker_name << ": працюю над авто #" << car_id
                << " (" << task << ")" << endl;
            this_thread::sleep_for(chrono::milliseconds(300));
            cout << worker_name << ": завершив(ла) роботу над авто #" << car_id << endl;
        }
    }

    void stop() {
        working = false;
        cv.notify_all();
    }
};

int main() {
    cout << "\n🏭 КОНВЕЄР: Автоматизована лінія виробництва" << endl;
    cout << "=============================================" << endl;

    CarAssemblyLine line;

    // Запускаємо робітників на конвеєрі
    thread worker1(&CarAssemblyLine::worker, &line, "Встановлювач двигунів", "встановлення двигуна");
    thread worker2(&CarAssemblyLine::worker, &line, "Маляр", "фарбування");
    thread worker3(&CarAssemblyLine::worker, &line, "Монтажник коліс", "встановлення коліс");

    // Додаємо замовлення на виробництво
    for (int i = 1; i <= 5; i++) {
        line.add_order(i);
        this_thread::sleep_for(chrono::milliseconds(100));
    }

    // Даємо час завершити всі замовлення
    this_thread::sleep_for(chrono::seconds(2));
    line.stop();

    worker1.join();
    worker2.join();
    worker3.join();

    cout << "\n🎉 Всі замовлення виконано!" << endl;

    return 0;
}