#include <iostream>
#include <fstream>   // Чтобы читать файл
#include <string>
#include <vector>
#include <cstdlib>   
#include <ctime>     

using namespace std;

void runHangman() 
{
    // Читаем слова из файла
    vector<string> wordList;       // Список всех слов из файла
    ifstream file("words.txt");
    string currentLine;

    // Пока есть слова в файле - кидаем их в список
    while (file >> currentLine) 
    {
        wordList.push_back(currentLine);
    }
    file.close();

    // Если файл пустой или его нет - выходим
    if (wordList.empty()) 
    {
        cout << "Ошибка: файл words.txt пуст или не найден!" << endl;
        return;
    }

    // Выбираем случайное слово
    srand(time(0));
    int randomNum = rand() % wordList.size(); // Случайный номер
    string targetWord = wordList[randomNum];  // Загаданное слово

    // Готовим слово из подчеркиваний (например, "_ _ _")
    string hiddenWord(targetWord.length(), '_');

    int lives = 6;                 // Сколько раз можно ошибиться
    vector<char> guessedChars;     // Какие буквы уже вводили

    cout << "\n Игра Виселица " << endl;
    cout << "Я загадал слово. В нем " << targetWord.length() << " букв." << endl;

    // Основной цикл: пока есть попытки и слово не угадано
    while (lives > 0 && hiddenWord != targetWord)
    {
        cout << "\nСлово: " << hiddenWord << endl;
        cout << "Осталось попыток: " << lives << endl;
        cout << "Введите букву: ";

        char inputChar;
        cin >> inputChar;

        // Проверяем, не вводил ли игрок эту букву раньше
        bool isRepeated = false;
        for (int i = 0; i < guessedChars.size(); i++) 
        {
            if (guessedChars[i] == inputChar) 
            {
                isRepeated = true;
                break;
            }
        }

        // Если буква уже была - ругаемся и начинаем заново
        if (isRepeated) 
        {
            cout << "Эту букву ты уже вводил!" << endl;
            continue;
        }
        guessedChars.push_back(inputChar); // Запоминаем новую букву

        // Ищем букву в слове
        bool isMatch = false;
        for (int i = 0; i < targetWord.length(); i++) 
        {
            if (targetWord[i] == inputChar) 
            {
                hiddenWord[i] = inputChar; // Открываем букву
                isMatch = true;
            }
        }

        if (isMatch) 
        {
            cout << "Есть такая буква!" << endl;
        }
        else 
        {
            lives--; // Буквы нет - минус попытка
            cout << "Нет такой буквы. Минус попытка." << endl;
        }
    }

    // Итог игры
    if (hiddenWord == targetWord)
    {
        cout << "\nПоздравляю! Ты угадал слово: " << targetWord << endl;
    }
    else
    {
        cout << "\nТы проиграл. Загаданное слово было: " << targetWord << endl;
    }
}