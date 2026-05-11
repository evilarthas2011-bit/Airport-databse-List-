#include "Dataio.h"
#include <string>
#include <iostream>
#include <iomanip> 

#include "Searcher.h"



string EnumString(int index) {
    switch (static_cast<Type>(index - 1)) {
    case Chart: return "Чартарный";
    case Reg: return "Регулярный";
    case Priam: return "Прямой";
    case Tranz: return "Транзитный";
    case Styic: return "Стыковачный";
    default: "Незвестный рейс";
    }
}

int getSafeInt(string message) {
    int value;
    while (true) {
        cout << message;

        if (cin >> value) {
            return value;
        }

        cout << "Ошибка! Введите целое число.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

int getMaxDays(int year, int month) {
    if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
    if (month == 2) {
        // Проверка на високосный год
        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) return 29;
        return 28;
    }
    return 31;
}

string getSafeString(string message) {
    string value;
    cout << message;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, value);

    while (value.empty()) {
        cout << "Строка не может быть пустой. Повторите: ";
        getline(cin, value);
    }
    return value;
}
void TmO(Airport* temp) {
    cout << "\n--- Ввод данных вылета ---" << endl;
    temp->timeo.year = getSafeInt("Год (2026-2100): ");
    while (temp->timeo.year < 2026 || temp->timeo.year > 2100) {
        temp->timeo.year = getSafeInt("Ошибка! Введите год от 2026 до 2100: ");
    }

    temp->timeo.month = getSafeInt("Месяц (1-12): ");
    while (temp->timeo.month < 1 || temp->timeo.month > 12) {
        temp->timeo.month = getSafeInt("Ошибка! Введите месяц 1-12: ");
    }

    int mDays = getMaxDays(temp->timeo.year, temp->timeo.month);
    temp->timeo.day = getSafeInt("День (1-" + to_string(mDays) + "): ");
    while (temp->timeo.day < 1 || temp->timeo.day > mDays) {
        temp->timeo.day = getSafeInt("Ошибка! В этом месяце " + to_string(mDays) + " дней. Повторите: ");
    }

    temp->timeo.hour = getSafeInt("Час (0-23): ");
    temp->timeo.min = getSafeInt("Минуты (0-59): ");
}

void TmI(Airport* temp) {
    while (true) {
        cout << "\n--- Ввод данных прибытия ---" << endl;
        temp->timei.year = getSafeInt("Год: ");
        temp->timei.month = getSafeInt("Месяц (1-12): ");
        while (temp->timei.month < 1 || temp->timei.month > 12) {
            temp->timei.month = getSafeInt("Ошибка месяца: ");
        }

        int mDays = getMaxDays(temp->timei.year, temp->timei.month);
        temp->timei.day = getSafeInt("День (1-" + to_string(mDays) + "): ");
        while (temp->timei.day < 1 || temp->timei.day > mDays) {
            temp->timei.day = getSafeInt("Ошибка дня: ");
        }

        temp->timei.hour = getSafeInt("Час (0-23): ");
        temp->timei.min = getSafeInt("Минуты (0-59): ");

        long long start = getTimeWeight(temp->timeo);
        long long end = getTimeWeight(temp->timei);
        long long diff = end - start;

        if (diff >= 60 && diff <= 1440) {
            break;
        }

        cout << "\n[ОШИБКА] Длительность полета должна быть от 1 до 24 часов!" << endl;
        cout << "Текущая разница: " << diff / 60 << "ч " << (diff > 0 ? diff % 60 : 0) << "м.\n";
    }
}


void Enter(Airport* temp) {
    cout << "Введите номер рейса: ";
    while (1) {
        if (cin >> temp->number && temp->number >= 1) {
            break;
        }
        else {
            cout << "Ошибка! Введите число больше 1!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    cout << "Введите номер типа рейса (1-Чартарный, 2-Регулярный, 3-Прямой, 4-Транзитный, 5-Стыковачный): ";
    int x;
    while (1) {
        if (cin >> x && x >= 1 && x <= 5) {
            temp->type = EnumString(x);
            break;
        }
        else {
            cout << "Ошибка! Повторите ввод типа!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    cout << "Введите пункт назначения рейса: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (1) {
        if (getline(cin, temp->destination) && !temp->destination.empty()) {
            break;
        }
        else {
            cout << "Ошибка! Ввод пустой!\n";
            cin.clear();
        }
    }

  
    TmO(temp);
    TmI(temp);
}


void addToList(List& list) {
    Node* newNode = new Node;

    Enter(&(newNode->data));

    newNode->next = nullptr;
    newNode->prev = list.tail; 

 
    if (list.head == nullptr) {
        list.head = newNode;
        list.tail = newNode;
    }
    else {
        list.tail->next = newNode;
        list.tail = newNode; 
    }

    list.count++;

    cout << "Запись успешно добавлена в список!" << endl;
}

void printList(List& list) {
    if (list.head == nullptr) {
        cout << "Список пуст." << endl;
        return;
    }

    cout << "\n*** Список Рейсов (Связанный список) ***" << endl;

    Node* curr = list.head; 
    int i = 1;

    while (curr != nullptr) {

        Airport& data = curr->data;

        cout << "Запись №" << i++ << ":" << endl;
        cout << "Номер рейса: " << data.number << endl;
        cout << "Тип рейса: " << data.type << endl;
        cout << "Пункт назначения: " << data.destination << endl;

        cout << "Дата вылета: " << data.timeo.day << "." << data.timeo.month << "." << data.timeo.year << endl;
        cout << "Время вылета: " << setfill('0') << setw(2) << data.timeo.hour << ":" << setw(2) << data.timeo.min << endl;

        cout << "Дата прибытия: " << data.timei.day << "." << data.timei.month << "." << data.timei.year << endl;
        cout << "Время прибытия: " << setw(2) << data.timei.hour << ":" << setw(2) << data.timei.min << setfill(' ') << endl;

        cout << "*************************" << endl;

        curr = curr->next; 
    }
}


void printTable(List& list) {
    if (list.head == nullptr) {
        cout << "Таблица пуста." << endl;
        return;
    }

    cout << "\n" << setfill('*') << setw(145) << "" << setfill(' ') << endl;

    cout << "| " << setw(3) << left << "№"
        << "| " << setw(8) << "Номер"
        << "| " << setw(20) << "Тип рейса"
        << "| " << setw(20) << "Назначение"
        << "| " << setw(15) << "Дата вылета"
        << "| " << setw(15) << "Время вылета"
        << "| " << setw(15) << "Дата приб."
        << "| " << setw(15) << "Время приб."
        << "| " << setw(12) << "В пути" << " |" << endl;

    cout << setfill('-') << setw(145) << "" << setfill(' ') << endl;

    Node* curr = list.head;
    int i = 1;
    while (curr != nullptr) {
  
        Airport& d = curr->data;

        string dateOut = (d.timeo.day < 10 ? "0" : "") + to_string(d.timeo.day) + "." + (d.timeo.month < 10 ? "0" : "") + to_string(d.timeo.month) + "." + to_string(d.timeo.year);
        string timeOut = (d.timeo.hour < 10 ? "0" : "") + to_string(d.timeo.hour) + ":" + (d.timeo.min < 10 ? "0" : "") + to_string(d.timeo.min);

        string dateIn = (d.timei.day < 10 ? "0" : "") + to_string(d.timei.day) + "." + (d.timei.month < 10 ? "0" : "") + to_string(d.timei.month) + "." + to_string(d.timei.year);
        string timeIn = (d.timei.hour < 10 ? "0" : "") + to_string(d.timei.hour) + ":" + (d.timei.min < 10 ? "0" : "") + to_string(d.timei.min);

        int totalMinutes = calculateFlightTime(d);
        string duration = to_string(totalMinutes / 60) + "ч " + to_string(totalMinutes % 60) + "м";

        cout << "| " << setw(3) << left << i++ << "| " << setw(8) << d.number << "| " << setw(20) << d.type << "| " << setw(20) << d.destination << "| " << setw(15) << dateOut << "| " << setw(15) << timeOut << "| " << setw(15) << dateIn << "| " << setw(15) << timeIn << "| " << setw(12) << duration << " |" << endl;

        curr = curr->next; 
    }
    cout << setfill('*') << setw(145) << "" << setfill(' ') << endl;
}

void editAirport(List& list) {
    if (list.head == nullptr) {
        cout << "Список пуст, редактировать нечего." << endl;
        return;
    }

    int num = getSafeInt("Введите номер рейса для поиска: ");

    Node* curr = list.head;
    while (curr != nullptr) {
        if (curr->data.number == num) break;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "Рейс с таким номером не найден." << endl;
        return;
    }

    
    Airport& edit = curr->data;

    cout << "Рейс найден. Что вы хотите сделать?" << endl;
    cout << "1. Редактировать поля" << endl;
    cout << "2. Удалить этот узел" << endl;
    cout << "0. Отмена" << endl;

    int act = getSafeInt("Ваш выбор: ");
    if (act == 0) {
        return;
    }
    if (act == 2) {
        removeNode(list, curr); 
        return;
    }

    
    cout << "Что изменить?\n1. Номер\n2. Тип\n3. Назначение\n4. Вылет\n5. Прибытие\n6. Всё\n0. Отмена\n";
    int choice = getSafeInt("Выбор: ");

    switch (choice) {
    case 1: cout << "Новый номер: "; cin >> edit.number; break;
    case 2: {
        int x = getSafeInt("Новый тип (1-5): ");
        edit.type = EnumString(x);
        break;
    }
    case 3:
        cout << "Новый пункт: ";
        cin.ignore(10000, '\n');
        getline(cin, edit.destination);
        break;
    case 4: TmO(&edit);
        break; 
    case 5: TmI(&edit);
        break;
    case 6: Enter(&edit);
        break;
    default: return;
    }
    cout << "Данные в узле обновлены!" << endl;
}

void clearList(List& list) {
    Node* curr = list.head;
    while (curr) {
        Node* next = curr->next;
        delete curr;
        curr = next;
    }
    list.head = list.tail = nullptr;
    list.count = 0;
}

Airport* listToArray(List& list) {
    if (list.count == 0) {
        return nullptr;
    }
    Airport* arr = new Airport[list.count];

    Node* curr = list.head;
    for (int i = 0; i < list.count; i++) {
        arr[i] = curr->data; 
        curr = curr->next;
    }
    return arr;
}

void arrayToList(List& list, Airport* arr, int arrSize) {

    clearList(list);

    for (int i = 0; i < arrSize; i++) {
        Node* newNode = new Node;
        newNode->data = arr[i];
        newNode->next = nullptr;
        newNode->prev = list.tail;

        if (list.head == nullptr) {
            list.head = newNode;
            list.tail = newNode;
        }
        else {
            list.tail->next = newNode;
            list.tail = newNode;
        }
    }
    list.count = arrSize;
}

void removeNode(List& list, Node* target) {
    if (target == nullptr) {
    return;
    }

    if (target == list.head && target == list.tail) {
        list.head = nullptr;
        list.tail = nullptr;
    }

    else if (target == list.head) {
        list.head = target->next;
        list.head->prev = nullptr;
    }

    else if (target == list.tail) {
        list.tail = target->prev;
        list.tail->next = nullptr;
    }

    else {
        target->prev->next = target->next;
        target->next->prev = target->prev;
    }

    delete target;
    list.count--;
}

void printSingleAirport(Airport& d) {
    cout << "\n------------------------------------------" << endl;
    cout << "Номер рейса:     " << d.number << endl;
    cout << "Тип рейса:       " << d.type << endl;
    cout << "Назначение:      " << d.destination << endl;
    cout << "Вылет:           " << setfill('0') << setw(2) << d.timeo.day << "." << setw(2) << d.timeo.month << "." << d.timeo.year
        << " в " << setw(2) << d.timeo.hour << ":" << setw(2) << d.timeo.min << endl;
    cout << "Прибытие:        " << setw(2) << d.timei.day << "." << setw(2) << d.timei.month << "." << d.timei.year
        << " в " << setw(2) << d.timei.hour << ":" << setw(2) << d.timei.min << setfill(' ') << endl;

    int totalMinutes = calculateFlightTime(d);
    cout << "Время в пути:   " << totalMinutes / 60 << "ч " << totalMinutes % 60 << "м" << endl;
    cout << "------------------------------------------" << endl;
}