#include <windows.h>
#include <iostream>
using namespace std;
int main() {
    setlocale(LC_ALL, "RU");
    HANDLE hSem = OpenSemaphoreA(SEMAPHORE_ALL_ACCESS, FALSE, "Global\\WorkerSemaphore");
    cout << "Ожидаю семафор..." << endl;
    WaitForSingleObject(hSem, INFINITE);

    cout << "Начинаю работу на 4 сек" << endl;
    Sleep(4000);

    cout << "Завершаю работу" << endl;
    ReleaseSemaphore(hSem, 1, NULL);

    CloseHandle(hSem);
    return 0;
}