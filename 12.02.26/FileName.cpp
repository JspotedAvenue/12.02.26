
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <fstream>
#include <windows.h>

using namespace std;

mutex mtx;
condition_variable cv;
bool start = false;

string filename = "data.txt";



void waitingThread()
{
    unique_lock<mutex> lock(mtx);

    cout << "Ожидающий поток: жду сигнал..." << endl;

    while (start)
    {
        cv.wait(lock);
    }

    cout << "Ожидающий поток: сигнал получен! Читаю файл..." << endl;

    ifstream file(filename);

    if (file.is_open())
    {
        string line;
        while (getline(file, line))
        {
            cout << line << endl;
        }
        file.close();
    }
}



void signalingThread()
{
    Sleep(1000); 

    {
        lock_guard<mutex> lock(mtx);

        ofstream file(filename);

        if (file.is_open())
        {
            cout << "Сигналящий поток: " << endl;

            for (int i = 1; i <= 10; i++)
            {
                file << "Строка номер " << i << endl;
                Sleep(300);
            }

            file.close();
        }

        start = true;
    }

    cout << "Сигналящий поток: запись завершена, отправляю сигнал!" << endl;

    cv.notify_one();
}


int main()
{
    setlocale(0, "ru");

    thread t1(waitingThread);
    thread t2(signalingThread);

    t1.join();
    t2.join();

    cout << "Готово." << endl;

    return 0;
}




