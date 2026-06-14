#include <iostream>
#include <thread>
#include <chrono>
using namespace std;
using namespace std::chrono_literals;

void function()
{
	for (int i = 0; i < 100; i++)
	{
		this_thread::sleep_for(3000ms);
		cout << "i: " << i << endl;
	}
}

int main() //1 thread
{
	cout << "Start Program ..." << endl;
	thread th1(function); //2 thread
	thread th2(function); //3 thread
	thread th3(function); //4 thread
	cout << "End Program ..." << endl;

	th1.join();
	th2.join();
	th3.join();
    return 0;
}