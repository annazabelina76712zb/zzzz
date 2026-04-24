#include <windows.h>
#include <iostream>
using namespace std;
int main() {
    setlocale(LC_ALL, "RU");
    HANDLE hSem = CreateSemaphoreA(NULL, 3, 3, "Global\\WorkerSemaphore");
    HANDLE processes[6];
    for (int i = 0; i < 6; i++) {
        STARTUPINFOA si = { sizeof(si) };
        PROCESS_INFORMATION pi;
        char s[] = "Worker.exe";

        if (CreateProcessA(NULL, s, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi)) {
            processes[i] = pi.hProcess;
            cout << "Рабочий " << (i + 1) << " запущен" << endl;
            CloseHandle(pi.hThread);
        }
    }
    WaitForMultipleObjects(6, processes, TRUE, INFINITE);
    cout << "Все рабочие завершены" << endl;
    for (int i = 0; i < 6; i++) {
        if (processes[i]) CloseHandle(processes[i]);
    }
    CloseHandle(hSem);
    return 0;
}
//Вариант 3.(билет 19)
//Реализовать систему "диспетчер - исполнители".
//Диспетчер создает именованный семафор с максимальным значением 3 и запускает 6 дочерних процессов - исполнителей.Каждый исполнитель ожидает доступ к семафору, после получения доступа выполняет работу в течении 4 секунд(имитация через Sleep), затем освобождает семафор и завершается.
//Диспетчер должен вывести сообщение о запуске и завершении каждого процесса.
//Обеспечить корректность освобождение всех дескрипторов.