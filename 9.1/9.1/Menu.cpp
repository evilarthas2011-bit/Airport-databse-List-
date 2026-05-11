#include "Dataio.h"
#include "File.h"
#include "Searcher.h"
#include <iostream>
#include <string>

using namespace std;
void showMenu() {
    cout << "\n========= УПРАВЛЕНИЕ АЭРОПОРТОМ =========" << endl;
    cout << "   --- Работа с записями ---" << endl;
    cout << "1. Добавить новый рейс" << endl;
    cout << "2. Вывести все рейсы списком" << endl;
    cout << "3. Вывести все рейсы таблицей" << endl;
    cout << "4. Редактировать / Удалить запись по номеру" << endl;

    cout << "\n   --- Поиск и Аналитика ---" << endl;
    cout << "5. Линейный поиск по подстроке" << endl;
    cout << "6. Сортировка Шелла (с фильтрацией и сохранением)" << endl;

    cout << "\n   --- Работа с файлами ---" << endl;
    cout << "7. Создать новую базу данных (файл)" << endl;
    cout << "8. Загрузить базу из файла" << endl;
    cout << "9. Сохранить текущую базу в файл" << endl;
    cout << "10. Удалить файл БД с диска" << endl;
    cout << "11. История сессии (список файлов)" << endl;
    cout << "12. Переключить режим (Текст/Бинарный)" << endl;

    cout << "\n   --- Система ---" << endl;
    cout << "13. Очистить оперативную память" << endl;
    cout << "0. Выход (Автосохранение)" << endl;
    cout << "==========================================" << endl;
}

void Menu() {
    setlocale(LC_ALL, "RU");
    List Flights;
    string* history = nullptr;
    int history_count = 0;
    bool isBinary = false;
    string currentFile = "database";

    load_history_from_disk(history, history_count);

    while (true) {
        showMenu();
        cout << "Статус: " << (isBinary ? "[БИНАРНЫЙ]" : "[ТЕКСТОВЫЙ]")
            << " | Записей: " << Flights.count << " | Файл: " << currentFile << endl;

        int choice = getSafeInt(">> ");

        if (choice == 0) {
            string finalName = postfix(currentFile, isBinary);
            save_DB_List(finalName, Flights, isBinary, false);
            cout << "Данные сохранены в " << finalName << "! Выход..." << endl;
            break;
        }

        switch (choice) {
        case 1: addToList(Flights); break;
        case 2: printList(Flights); break;
        case 3: printTable(Flights); break;
        case 4:
            if (Flights.count == 0) cout << "База пуста!" << endl;
            else editAirport(Flights);
            break;
        case 5: linearSearchAndEdit(Flights); break;
        case 6: searchAndSortShell(Flights, history, history_count, isBinary); break;
        case 7: {
            string name = getSafeString("Имя нового файла: ");
            ofstream file = new_DB(name, isBinary);
            if (file.is_open()) {
                add_to_history(history, history_count, postfix(name, isBinary));
                currentFile = name;
                file.close();
            }
            break;
        }
        case 8: {
            string name = getSafeString("Имя файла для загрузки: ");
            load_DB_List(name, Flights, isBinary);
            if (Flights.count > 0) {
                add_to_history(history, history_count, postfix(name, isBinary));
                currentFile = name;
            }
            break;
        }
        case 9: {
            string name = getSafeString("Имя файла для сохранения: ");
            int mode = getSafeInt("0 - Перезаписать, 1 - Дописать: ");
            save_DB_List(name, Flights, isBinary, (mode == 1));
            add_to_history(history, history_count, postfix(name, isBinary));
            currentFile = name;
            break;
        }
        case 10: {
            string name = getSafeString("Имя файла для удаления с диска: ");
            if (remove_DB(name, isBinary)) {
                remove_from_history(history, history_count, postfix(name, isBinary));
                cout << "Файл удален.\n";
            }
            else cout << "Ошибка удаления.\n";
            break;
        }
        case 11: print_history(history, history_count); break;
        case 12: isBinary = !isBinary; cout << "Режим изменен.\n"; break;
        case 13: clearList(Flights); cout << "Память очищена.\n"; break;
        default: cout << "Неверный пункт меню.\n";
        }
    }

    save_history_to_disk(history, history_count);
    clearList(Flights);
    if (history) delete[] history;
}
