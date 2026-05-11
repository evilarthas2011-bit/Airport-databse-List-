#include "Searcher.h"
#include "File.h"
#include <iostream>
#include <iomanip>


long long getTimeWeight(Time t) {
    return t.min + t.hour * 60LL + t.day * 1440LL + t.month * 44640LL + (long long)t.year * 535680LL;
}

int calculateFlightTime(Airport data) {
    return static_cast<int>(getTimeWeight(data.timei) - getTimeWeight(data.timeo));
}

string toLowerManual(string s) {
    string result = s;
    for (int i = 0; i < result.length(); i++) {
        unsigned char c = (unsigned char)result[i];

        if (c >= 'A' && c <= 'Z') {
            result[i] = c + 32;
        }

        else if (c >= 192 && c <= 223) {
            result[i] = c + 32; 
        }
        //  Ё
        else if (c == 168) {
            result[i] = (unsigned char)184;
        }
    }
    return result;
}

void filterByTime(List& list) {
    if (list.head == nullptr) {
        cout << "Список пуст." << endl;
        return;
    }

    long long minW = getTimeWeight(list.head->data.timeo);
    long long maxW = minW;

    Node* curr = list.head;

    while (curr != nullptr) {
        long long w = getTimeWeight(curr->data.timeo);
        if (w < minW) {
            minW = w;
        }
        if (w > maxW) {
            maxW = w;
        }
        curr = curr->next;
    }

    cout << "\n--- Фильтр по времени вылета ---" << endl;
    cout << "Введите начальную дату (ГГГГ ММ ДД), или '0 0 0' для MIN: ";
    int y1, m1, d1;
    cin >> y1 >> m1 >> d1;
    long long startR = (y1 == 0) ? minW : getTimeWeight({ y1, m1, d1, 0, 0 });

    cout << "Введите конечную дату (ГГГГ ММ ДД), или '0 0 0' для MAX: ";
    int y2, m2, d2;
    cin >> y2 >> m2 >> d2;
    long long endR = (y2 == 0) ? maxW : getTimeWeight({ y2, m2, d2, 23, 59 });

    List filteredList;
    curr = list.head;
    while (curr != nullptr) {
        long long curW = getTimeWeight(curr->data.timeo);
        if (curW >= startR && curW <= endR) {
            pushBack(filteredList, curr->data);
        }
        curr = curr->next;
    }

    if (filteredList.count == 0) {
        cout << "В данном диапазоне рейсов не найдено." << endl;
    }
    else {
        cout << "\nНайдено рейсов: " << filteredList.count << endl;
        printTable(filteredList);

        cout << "\nДействия с найденными записями:";
        cout << "\n1. Сохранить в новый файл";
        cout << "\n2. Удалить эти записи из основной базы";
        cout << "\n0. Вернуться в меню";
        int act = getSafeInt("\nВыбор: ");

        if (act == 1) {
            string name = getSafeString("Имя файла: ");
            save_DB_List(name, filteredList, false, false);
            cout << "Сохранено.";
        }
        else if (act == 2) {
          
            Node* fCurr = filteredList.head;
            while (fCurr != nullptr) {
                Node* mainCurr = list.head;
                while (mainCurr != nullptr) {
                    if (mainCurr->data.number == fCurr->data.number) {
                        Node* toDel = mainCurr;
                        mainCurr = mainCurr->next;
                        removeNode(list, toDel);
                    }
                    else {
                        mainCurr = mainCurr->next;
                    }
                }
                fCurr = fCurr->next;
            }
            cout << "Записи удалены из основной базы.";
        }
    }
    clearList(filteredList);
}

void linearSearchAndEdit(List& list) {
    if (list.head == nullptr) {
        cout << "Список пуст." << endl;
        return;
    }

    string query = getSafeString("Введите часть названия города для поиска: ");
    string target = toLowerManual(query);

    Node* curr = list.head;
    bool found = false;

    while (curr != nullptr) {

        if (toLowerManual(curr->data.destination).find(target) != string::npos) {
            found = true;
            cout << "\n--- Найдено совпадение ---" << endl;

            printSingleAirport(curr->data);

            cout << "Действие: 1. Изменить, 2. Удалить, 0. Пропустить: ";
            int act = getSafeInt("");

            if (act == 1) {
                Enter(&(curr->data)); 
                cout << "Запись успешно обновлена.\n";
            }
            else if (act == 2) {
                Node* toDelete = curr;
                curr = curr->next; 
                removeNode(list, toDelete);
                cout << "Узел удален.\n";
                continue;
            }
        }
        curr = curr->next;
    }

    if (!found) cout << "Совпадений с '" << query << "' не найдено.\n";
}

void sortShell(Airport* arr, int n, int criterion, bool ascending) {

    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            Airport temp = arr[i];
            int j;

            for (j = i; j >= gap; j -= gap) {
                bool condition = false;

                switch (criterion) {
                case 1: //  номер рейса
                    condition = (arr[j - gap].number > temp.number);
                    break;
                case 2: //  пункт назначения
                    condition = (toLowerManual(arr[j - gap].destination) > toLowerManual(temp.destination));
                    break;
                case 3: // тип рейса 
                    condition = (toLowerManual(arr[j - gap].type) > toLowerManual(temp.type));
                    break;
                case 4: //  в пути (длительность)
                    condition = (calculateFlightTime(arr[j - gap]) > calculateFlightTime(temp));
                    break;
                case 5: // дата вылета
                    condition = (getTimeWeight(arr[j - gap].timeo) > getTimeWeight(temp.timeo));
                    break;
                default:
                    condition = (arr[j - gap].number > temp.number);
                    break;
                }

                bool move;
                if (ascending)
                {
                    move = condition; 
                }
                else {
            
                    move = !condition;
               
                    if (criterion == 1 && arr[j - gap].number == temp.number) {
                        move = false; }
                    if (criterion == 2 && arr[j - gap].destination == temp.destination) {
                        move = false;
                    }
                    if (criterion == 3 && arr[j - gap].type == temp.type) {
                        move = false;
                    }
                    if (criterion == 4 && calculateFlightTime(arr[j - gap]) == calculateFlightTime(temp)) {
                        move = false;
                    }
                    if (criterion == 5 && getTimeWeight(arr[j - gap].timeo) == getTimeWeight(temp.timeo)) {
                        move = false;
                    }
                }

                if (move) {
                    arr[j] = arr[j - gap];
                }
                else {
                    break;
                }
            }
            arr[j] = temp;
        }
    }
}

void searchAndSortShell(List& mainList, string*& history, int& hCount, bool binary) {
    if (mainList.head == nullptr) {
        return;
    }
    cout << "\n1. Все записи\n2. Город (подстрока)\n3. Диапазон дат\nВыбор: ";
    int fChoice = getSafeInt("");
    List filteredList;

    if (fChoice == 2) {
        string target = toLowerManual(getSafeString("Введите город: "));
        Node* curr = mainList.head;
        while (curr) {
            if (toLowerManual(curr->data.destination).find(target) != string::npos)
                pushBack(filteredList, curr->data);
            curr = curr->next;
        }
    }
    else if (fChoice == 3) {

        long long absMin = getTimeWeight(mainList.head->data.timeo);
        long long absMax = absMin;

        Node* tempNode = mainList.head;
        while (tempNode) {
            long long w = getTimeWeight(tempNode->data.timeo);
            if (w < absMin) absMin = w;
            if (w > absMax) absMax = w;
            tempNode = tempNode->next;
        }

        int y1, m1, d1, y2, m2, d2;
        cout << "Начало (ГГГГ ММ ДД, '0 0 0' - по умолчанию [" << absMin << "]): ";
        cin >> y1 >> m1 >> d1;

        long long startW = (y1 == 0) ? absMin : getTimeWeight({ y1, m1, d1, 0, 0 });

        cout << "Конец (ГГГГ ММ ДД, '0 0 0' - по умолчанию [" << absMax << "]): ";
        cin >> y2 >> m2 >> d2;
  
        long long endW = (y2 == 0) ? absMax : getTimeWeight({ y2, m2, d2, 23, 59 });

    
        Node* curr = mainList.head;
        while (curr) {
            long long w = getTimeWeight(curr->data.timeo);
            if (w >= startW && w <= endW) {
                pushBack(filteredList, curr->data);
            }
            curr = curr->next;
        }
    }
    else {
        Node* curr = mainList.head;
        while (curr) { pushBack(filteredList, curr->data); curr = curr->next; }
    }

    if (filteredList.count == 0) {
        cout << "Ничего не найдено.\n"; return;
    }

    int crit = getSafeInt("Поле (1-Номер, 2-Город, 3-Тип, 4-Путь, 5-Дата): ");
    int dir = getSafeInt("1.Возр, 2.Убыв: ");
    Airport* tempArr = listToArray(filteredList);
    sortShell(tempArr, filteredList.count, crit, (dir == 1));

    List tempView;
    arrayToList(tempView, tempArr, filteredList.count);
    printTable(tempView);

    cout << "\n1. Сохранить в файл\n2. Удалить эти записи из основной базы\n3. Применить сортировку к базе\n0. Выход\n>> ";
    int act = getSafeInt("");
    if (act == 1) {
        string name = getSafeString("Введите имя файла: ");
        save_DB_List(name, tempView, binary, false);
        add_to_history(history, hCount, postfix(name, binary));
        cout << "Файл успешно сохранен в текущем режиме." << endl;
    }
    else if (act == 2) {
        Node* fCurr = tempView.head;
        while (fCurr) {
            Node* mCurr = mainList.head;
            while (mCurr) {
                if (mCurr->data.number == fCurr->data.number) {
                    Node* toDel = mCurr; mCurr = mCurr->next; removeNode(mainList, toDel);
                }
                else mCurr = mCurr->next;
            }
            fCurr = fCurr->next;
        }
    }
    else if (act == 3 && fChoice == 1) {
        arrayToList(mainList, tempArr, mainList.count);
    }

    clearList(filteredList);
    clearList(tempView);
    delete[] tempArr;
}