#include <iostream>
#include <windows.h> 


using namespace std;

void runFileManager();
void runHangman();

int main() 
{
    SetConsoleOutputCP(65001);
    while (true) 
    {
        cout << "\n МЕНЮ" << endl;
        cout << "1 - Файловый менеджер (Задание 1)" << endl;
        cout << "2 - Виселица (Задание 4)" << endl;
        cout << "0 - Выход" << endl;
        cout << "> ";

        int choice;
        cin >> choice;

        if (choice == 0) 
        {
            break; 
        }
        else if (choice == 1) 
        {
            runFileManager(); 
        }
        else if (choice == 2) 
        {
            runHangman();     
        }
        else {
            cout << "Нет такого пункта." << endl;
        }
    }
    return 0;
}