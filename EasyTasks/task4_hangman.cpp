#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono> // Для таймера

using namespace std;

// Функция для расшифровки (сдвиг букв на 1 назад)
string decryptWord(string encrypted) 
{
    string result = "";
    for (int i = 0; i < encrypted.length(); i++) 
    {
        char c = encrypted[i];
        if (c >= 'а' && c <= 'я')
        { // Если русская буква
            c = c - 1;
            if (c < 'а') c = 'я'; // Перескок через край
        }
        result += c;
    }
    return result;
}

void runHangman() {
    // Читаем слова из файла
    vector<string> wordList;
    ifstream file("words.txt");
    string currentLine;
    while (file >> currentLine)
    {
        wordList.push_back(currentLine);
    }
    file.close();

    if (wordList.empty())
    {
        cout << "Ошибка: файл words.txt пуст или не найден!" << endl;
        return;
    }

    // Выбираем случайное слово и расшифровываем
    srand(time(0));
    int randomNum = rand() % wordList.size();
    string encryptedWord = wordList[randomNum];
    string targetWord = decryptWord(encryptedWord); // Расшифровка

    string hiddenWord(targetWord.length(), '_');
    int lives = 6;
    vector<char> guessedChars;

    cout << "\n Игра Виселица " << endl;
    cout << "Я загадал слово. В нем " << targetWord.length() << " букв." << endl;

    // Таймер
    auto startTime = chrono::steady_clock::now();

    while (lives > 0 && hiddenWord != targetWord) 
    {
        cout << "\nСлово: " << hiddenWord << endl;
        cout << "Осталось попыток: " << lives << endl;
        cout << "Введите букву: ";
        char inputChar;
        cin >> inputChar;

        bool isRepeated = false;
        for (int i = 0; i < guessedChars.size(); i++) 
        {
            if (guessedChars[i] == inputChar)
            {
                isRepeated = true;
                break;
            }
        }
        if (isRepeated) {
            cout << "Эту букву ты уже вводил!" << endl;
            continue;
        }
        guessedChars.push_back(inputChar);

        bool isMatch = false;
        for (int i = 0; i < targetWord.length(); i++)
        {
            if (targetWord[i] == inputChar)
            {
                hiddenWord[i] = inputChar;
                isMatch = true;
            }
        }

        if (isMatch) 
        {
            cout << "Есть такая буква!" << endl;
        }
        else 
        {
            lives--;
            cout << "Нет такой буквы. Минус попытка." << endl;
        }
    }

    // Останавливаем таймер
    auto endTime = chrono::steady_clock::now();
    auto duration = chrono::duration_cast<chrono::seconds>(endTime - startTime).count();

    // Итог и статистика
    if (hiddenWord == targetWord) 
    {
        cout << "\nПоздравляю! Ты угадал слово: " << targetWord << endl;
    }
    else 
    {
        cout << "\nТы проиграл. Загаданное слово было: " << targetWord << endl;
    }

    cout << "\n Статистика " << endl;
    cout << "Время игры: " << duration << " сек." << endl;
    cout << "Осталось попыток: " << lives << endl;
    cout << "Искомое слово: " << targetWord << endl;
    cout << "Твои буквы: ";
    for (char c : guessedChars)
    {
        cout << c << " ";
    }
    cout << endl;
}