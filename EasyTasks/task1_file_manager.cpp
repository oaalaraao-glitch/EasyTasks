#include <iostream>   
#include <filesystem> // Для работы с папками (создание, удаление, просмотр)
#include <fstream>    // Для работы с файлами (создание)
#include <string>    


using namespace std;
namespace fs = filesystem; // Сокращаем, чтобы не писать filesystem:: каждый раз

void runFileManager()
{
   
    cout << "Файловый менеджер запущен" << endl;
    cout << "Текущая папка: " << fs::current_path() << endl;

    // Бесконечный цикл, чтобы меню показывалось снова и снова
    while (true)
    {
        // Выводим меню
        cout << "\nЧто делаем?" << endl;
        cout << "1 - посмотреть файлы" << endl;
        cout << "2 - создать папку" << endl;
        cout << "3 - создать файл" << endl;
        cout << "4 - удалить" << endl;
        cout << "5 - переименовать" << endl;
        cout << "0 - выйти" << endl;
        cout << "> ";

        // Считываем выбор пользователя
        int choice;
        cin >> choice;

        // Если ввели 0, выходим из цикла (программа завершится)
        if (choice == 0)
        {
            break;
        }

        // Если выбрали 1 - показываем файлы
        if (choice == 1)
        {
            cout << "\nВот что лежит в папке:" << endl;
            // Проходим по всем элементам в текущей папке
            for (auto& f : fs::directory_iterator(fs::current_path()))
            {
                // Если это папка - пишем "папка", иначе "файл"
                if (f.is_directory())
                {
                    cout << "папка: " << f.path().filename() << endl;
                }
                else {
                    cout << "файл: " << f.path().filename() << endl;
                }
            }
        }
        // Если выбрали 2 - создаем папку
        else if (choice == 2)
        {
            string name;
            cout << "Имя папки: ";
            cin >> name;

            // Пытаемся создать. Если получилось - пишем "Ок", если нет - "Не вышло"
            if (fs::create_directory(name))
            {
                cout << "Ок, папка создана" << endl;
            }
            else
            {
                cout << "Не вышло, может такая уже есть" << endl;
            }
        }
        // Если выбрали 3 - создаем файл
        else if (choice == 3)
        {
            string name;
            cout << "Имя файла (с расширением, например test.txt): ";
            cin >> name;

            // Создаем файл (ofstream). Если он открылся - значит, файл создан
            ofstream f(name);
            if (f.is_open())
            {
                cout << "Файл создан" << endl;
                f.close(); // Закрываем файл после создания
            }
            else
            {
                cout << "Не смог создать файл" << endl;
            }
        }
        // Если выбрали 4 - удаляем файл или папку
        else if (choice == 4)
        {
            string name;
            cout << "Что удалить? ";
            cin >> name;

            // remove_all удаляет всё (и файлы, и папки, даже непустые)
            if (fs::remove_all(name))
            {
                cout << "Удалил" << endl;
            }
            else
            {
                cout << "Не нашел такое" << endl;
            }
        }
        // Если выбрали 5 - переименовываем
        else if (choice == 5)
        {
            string oldName, newName;
            cout << "Старое имя: ";
            cin >> oldName;
            cout << "Новое имя: ";
            cin >> newName;

            // Проверяем, есть ли такой файл/папка
            if (fs::exists(oldName))
            {
                fs::rename(oldName, newName);
                cout << "Переименовал" << endl;
            }
            else
            {
                cout << "Ошибка: такого файла или папки нет" << endl;
            }
        }
        // Если ввели что-то другое - говорим, что не так
        else
        {
            cout << "Нет такого пункта" << endl;
        }
    }
}