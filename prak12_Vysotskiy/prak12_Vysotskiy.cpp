#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <string>

using namespace std;
struct Process
{
    PROCESS_INFORMATION info;
    string name;
};

Process processes[100];
int processCount = 0;

bool ParseNumber(char text[], int& number)
{
    number = 0;
    int sign = 1;
    int i = 0;

    if (text[0] == '-')
    {
        sign = -1;
        i++;
    }

    if (text[i] == '\0')
    {
        return false;
    }

    for (;text[i] != '\0'; i++)
    {
        if (text[i] < '0' || text[i] > '9')
        {
            return false;
        }

        number = number * 10 + (text[i] - '0');
    }

    number *= sign;

    return true;
}


void CalculateSum(int a, int b)
{
    if (a > b)
    {
        int temp = a;
        a = b;
        b = temp;
    }

    int maxNumber = a;
    int maxSum = -1;

    cout << "Сумма цифр: " << endl;

    for (int i = a; i <= b; i++)
    {
        int number = i;

        if (number < 0)
        {
            number = -number;
        }

        int sum = 0;

        while (number > 0)
        {
            sum += number % 10;
            number /= 10;
        }

        cout << i << " -> " << sum << endl;

        if (sum > maxSum)
        {
            maxSum = sum;
            maxNumber = i;
        }
    }

    cout << "Число с максимальной суммы: " << maxNumber << endl;
    cout << "Максимальная сумма: " << maxSum << endl;

    cin.get();

    return;
}

void CreateMyProcess(string command, string name)
{
    if (processCount >= 100)
    {
        cout << "ЛИмит процессов" << endl;
        return;
    }

    STARTUPINFOA si = {};
    PROCESS_INFORMATION pi = {};

    si.cb = sizeof(si);

    char cmd[2000];

    strcpy_s(cmd, sizeof(cmd), command.c_str());

    if (CreateProcessA(NULL, cmd, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi))
    {
        CloseHandle(pi.hThread);

        processes[processCount].info = pi;
        processes[processCount].name = name;

        processCount++;

        cout << "Запущен" << endl;
        cout << "ID процесса: " << pi.dwProcessId << endl;

    }
    else
    {
        cout << "Ошибка создания, код: " << GetLastError() << endl;;
    }


}

void ShowProcesses()
{
    int count = 0;

    cout << "Список процессов: " << endl;

    for (int i = 0; i < processCount; i++)
    {
        DWORD exitCode;

        cout << "Номер: " << i + 1 << endl;
        cout << "Название: " << processes[i].name << endl;

        cout << "ID процесса: " << processes[i].info.dwProcessId << endl;

        if (GetExitCodeProcess(processes[i].info.hProcess, &exitCode))
        {
            if (exitCode == STILL_ACTIVE)
            {
                cout << "Работает" << endl;
                count++;
            }
            else
            {
                cout << "Завершен" << endl;
            }
        }
        else
        {
            cout << "Не удалось выявить состояние" << endl;
        }
    }

    cout << "Количество работающих процессов: " << count << endl;
}

void FinishProcess()
{
    if (processCount == 0)
    {
        cout << "Список пустой" << endl;
        return;
    }

    ShowProcesses();

    int number;

    cout << "Введите номер процесса: ";
    cin >> number;

    if (number < 1 || number > processCount)
    {
        cout << "Невернйы номер" << endl;
        return;
    }

    DWORD exitCode;

    if (!GetExitCodeProcess(processes[number - 1].info.hProcess, &exitCode))
    {
        cout << "Ошибка получения состояния" << endl;
        return;
    }

    if (exitCode != STILL_ACTIVE)
    {
        cout << "Процесс уже завершён" << endl;
        return;
    }

    if (TerminateProcess(processes[number - 1].info.hProcess, 0))
    {
        cout << "Процесс завершён" << endl;
    }
    else
    {
        cout << "Ошибка завершения" << endl;
        cout << "Код ошибки: " << GetLastError() << endl;
    }
}

int main(int argc, char* argv[])
{

    setlocale(LC_ALL, "Ru");

    if (argc == 4 && strcmp(argv[1], "--CalculateSum") == 0)
    {
        int a, b;

        if (!ParseNumber(argv[2], a) || !ParseNumber(argv[3], b))
        {
            cout << "Неверные аргументы" << endl;
            return 1;
        }

        CalculateSum(a, b);
        return 0;
    }

    char path[MAX_PATH];

    GetModuleFileNameA(NULL, path, MAX_PATH);

    int choice;

    do
    {
        cout << "1. Запуск taskmgr.exe" << endl;
        cout << "2. Запуск ping.exe" << endl;
        cout << "3. Запуск функции" << endl;
        cout << "4. Показать список" << endl;
        cout << "5. Завершить процессы" << endl;
        cout << "0. Выход" << endl;

        cout << "Выберите действие: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            CreateMyProcess("taskmgr.exe", "taskmgr.exe");
            break;

        case 2:
        {
            string arguments;

            cout << "Введите команду: ";
            cin.ignore();
            getline(cin, arguments);

            string cmnd = "cmd.exe /k ping " + arguments;

            /*arguments = "-n 4 youtube.com";*/

            CreateMyProcess(cmnd, "ping.exe");
            break;
        }

        case 3:
        {
            int a, b;

            cout << "Начало диапазона: ";
            cin >> a;

            cout << "Конец диапазона: ";
            cin >> b;

            string cmnd = "\"" + string(path) + "\" --CalculateSum " + to_string(a) + " " + to_string(b);

            CreateMyProcess(cmnd, "CalculateSum");

            break;
        }

        case 4:
            ShowProcesses();
            break;

        case 5:
            FinishProcess();
            break;

        case 0:
            cout << "Завершение программы" << endl;
            break;

        default:
            cout << "Неверный пункт меню" << endl;
        }

    } while (choice != 0);

    for (int i = 0; i < processCount; i++)
    {
        CloseHandle(processes[i].info.hProcess);
    }

    return 0;
}
