#include <iostream>
#include <chrono>
#include <thread>
#include <mutex>
using namespace std;
using namespace std::chrono_literals;

int counter = 0;

void increment_1() {
	mutex m;
	while (true)
	{
		m.lock();
		counter++; //unsafe code
		m.unlock();
		this_thread::sleep_for(2000ms);
		cout << "Increment_1 counter: " << counter << endl;
	}
}

void increment_2() {
	mutex m;
	while (true)
	{
		m.lock();
		counter++; //unsafe code
		m.unlock();
		this_thread::sleep_for(2000ms);
		cout << "Increment_2 counter: " << counter << endl;
	}
}

void increment_3() {
	mutex m;
	while (true)
	{
		m.lock();
		counter++; //unsafe code
		m.unlock();
		this_thread::sleep_for(2000ms);
		cout << "Increment_3 counter: " << counter << endl;
	}
}

int main()
{
	thread th1(increment_1);
	thread th2(increment_2);
	thread th3(increment_3);

	th1.join();
	th2.join();
	th3.join();
    return 0;
}