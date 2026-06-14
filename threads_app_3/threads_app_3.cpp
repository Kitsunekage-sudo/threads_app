#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
#include <random>
#include <windows.h>

using namespace std;

const int finishLine = 50;
bool raceOver = false;
mutex locker;

void SetCursor(short x, short y)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = { x, y };
    SetConsoleCursorPosition(hConsole, pos);
}

void SetColor(WORD color)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void RunRace(int racerNumber, WORD color)
{
    int position = 0;

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(100, 300);

    while (position < finishLine && !raceOver)
    {
        this_thread::sleep_for(
            chrono::milliseconds(dist(gen))
        );

        position++;

        lock_guard<mutex> lock(locker);

        SetCursor(0, racerNumber - 1);
        SetColor(color);

        cout << string(position, '-')
            << racerNumber
            << string(finishLine - position, ' ')
            << " FINISH";
    }

    lock_guard<mutex> lock(locker);

    if (!raceOver)
    {
        raceOver = true;

        SetCursor(0, 4);
        SetColor(color);
        cout << "Win player №" << racerNumber << "!";
    }
}

int main()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    // Ховаємо курсор
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    system("cls");

    thread car1(RunRace, 1, FOREGROUND_RED | FOREGROUND_INTENSITY);
    thread car2(RunRace, 2, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    thread car3(RunRace, 3, FOREGROUND_BLUE | FOREGROUND_INTENSITY);

    car1.join();
    car2.join();
    car3.join();

    SetCursor(0, 6);
    SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

    cout << "Race ended!" << endl;

    return 0;
}