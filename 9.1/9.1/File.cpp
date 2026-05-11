#include "File.h"
#include "Dataio.h"

string postfix(string filename, bool binary) {
	string ext = binary ? ".bin" : ".txt";
	if (filename.length() < ext.length() ||
		filename.substr(filename.length() - ext.length()) != ext) {
		filename += ext;
	}
	return filename;
}

void pushBack(List& list, Airport& data) {
	Node* newNode = new Node;
	newNode->data = data;
	newNode->next = nullptr;
	newNode->prev = list.tail;

	if (list.head == nullptr) {
		list.head = list.tail = newNode;
	}
	else {
		list.tail->next = newNode;
		list.tail = newNode;
	}
	list.count++;
}

ofstream new_DB(string& filename, bool binary) {
	filename = postfix(filename, binary);
	ios_base::openmode mode = ios::out;
	if (binary) mode |= ios::binary;

	ofstream file(filename, mode);
	if (file.fail()) {
		cerr << "Ошибка: Не удалось создать файл '" << filename << "'" << endl;
	}
	else {
		cout << "Файл '" << filename << "' успешно создан." << endl;
	}
	return file;
}

bool remove_DB(string filename, bool binary) {

	filename = postfix(filename, binary);

	if (remove(filename.c_str()) == 0) {
		cout << "Файл " << filename << " успешно удален с диска." << endl;
		return true;
	}
	else {

		cerr << "Ошибка: Не удалось найти или удалить файл " << filename << endl;
		return false;
	}
}

void save_DB_List(string filename, List& list, bool binary, bool append) {
	filename = postfix(filename, binary);
	ios_base::openmode mode = ios::out;
	if (binary) mode |= ios::binary;
	if (append) mode |= ios::app;

	ofstream file(filename, mode);
	file.imbue(std::locale("rus_rus.1251"));

	if (!file.is_open()) {
		return;
	}
	Node* curr = list.head;
	while (curr != nullptr) {
		Airport& d = curr->data;
		if (binary) {
			file.write((char*)&d.number, sizeof(int));
			size_t t_len = d.type.length();
			file.write((char*)&t_len, sizeof(size_t));
			file.write(d.type.c_str(), t_len);
			size_t d_len = d.destination.length();
			file.write((char*)&d_len, sizeof(size_t));
			file.write(d.destination.c_str(), d_len);
			file.write((char*)&d.timeo, sizeof(Time));
			file.write((char*)&d.timei, sizeof(Time));
		}
		else {
			file << d.number << "\t" << d.type << "\t" << d.destination << "\t"
				<< d.timeo.year << " " << d.timeo.month << " " << d.timeo.day << " "
				<< d.timeo.hour << " " << d.timeo.min << " "
				<< d.timei.year << " " << d.timei.month << " " << d.timei.day << " "
				<< d.timei.hour << " " << d.timei.min << endl;
		}
		curr = curr->next;
	}
	file.close();
}

void save_DB_Array(string filename, Airport* data, int count, bool binary, bool append) {
	filename = postfix(filename, binary);
	ios_base::openmode mode = ios::out;
	if (binary) mode |= ios::binary;
	if (append) mode |= ios::app;

	ofstream file(filename, mode);
	file.imbue(std::locale("rus_rus.1251"));

	if (file.fail()) {
		return;
	}
	for (int i = 0; i < count; i++) {
		if (binary) {
			file.write((char*)&data[i].number, sizeof(int));
			size_t t_len = data[i].type.length();
			file.write((char*)&t_len, sizeof(size_t));
			file.write(data[i].type.c_str(), t_len);
			size_t d_len = data[i].destination.length();
			file.write((char*)&d_len, sizeof(size_t));
			file.write(data[i].destination.c_str(), d_len);
			file.write((char*)&data[i].timeo, sizeof(Time));
			file.write((char*)&data[i].timei, sizeof(Time));
		}
		else {
			file << data[i].number << "\t" << data[i].type << "\t" << data[i].destination << "\t"
				<< data[i].timeo.year << " " << data[i].timeo.month << " " << data[i].timeo.day << " "
				<< data[i].timeo.hour << " " << data[i].timeo.min << " "
				<< data[i].timei.year << " " << data[i].timei.month << " " << data[i].timei.day << " "
				<< data[i].timei.hour << " " << data[i].timei.min << endl;
		}
	}
	file.close();
}

void load_DB_List(string filename, List& list, bool binary) {
	filename = postfix(filename, binary);
	ios_base::openmode mode = ios::in;
	if (binary) mode |= ios::binary;

	ifstream file(filename, mode);
	file.imbue(std::locale("rus_rus.1251"));

	if (!file.is_open()) {
		cerr << "Ошибка: Файл " << filename << " не найден!" << endl;
		return;
	}

	clearList(list);

	while (file.peek() != EOF) {
		Airport temp;
		bool success = false;

		if (binary) {
			if (file.read((char*)&temp.number, sizeof(int))) {
				size_t len;
		
				file.read((char*)&len, sizeof(size_t));
				temp.type.resize(len);
				if (len > 0) file.read(&temp.type[0], len);

				file.read((char*)&len, sizeof(size_t));
				temp.destination.resize(len);
				if (len > 0) file.read(&temp.destination[0], len);

				file.read((char*)&temp.timeo, sizeof(Time));
				file.read((char*)&temp.timei, sizeof(Time));
				success = true;
			}
		}
		else {
			if (file >> temp.number) {
				file.ignore(numeric_limits<streamsize>::max(), '\t');
				getline(file, temp.type, '\t');
				getline(file, temp.destination, '\t');
				file >> temp.timeo.year >> temp.timeo.month >> temp.timeo.day >> temp.timeo.hour >> temp.timeo.min;
				file >> temp.timei.year >> temp.timei.month >> temp.timei.day >> temp.timei.hour >> temp.timei.min;
				file.ignore(numeric_limits<streamsize>::max(), '\n');
				success = true;
			}
		}

		if (success) {
			pushBack(list, temp);
		}

		file.peek(); 
	}
	file.close();
	cout << "Данные загружены в список. Всего записей: " << list.count << endl;
}


void add_to_history(string*& history, int& count, string filename) {
	for (int i = 0; i < count; i++)
		if (history[i] == filename) {
			return;
		}
	string* temp = new string[count + 1];
	for (int i = 0; i < count; i++) temp[i] = history[i];
	temp[count] = filename;
	delete[] history;
	history = temp;
	count++;
}

void remove_from_history(string*& history, int& count, string filename) {
	int index = -1;
	for (int i = 0; i < count; i++)
		if (history[i] == filename)
		{
			index = i; 
			break;
		}
	if (index == -1) {
		return;
	}
	if (count == 1) { delete[] history; history = nullptr; count = 0; }
	else {
		string* temp = new string[count - 1];
		for (int i = 0, j = 0; i < count; i++) if (i != index) temp[j++] = history[i];
		delete[] history;
		history = temp;
		count--;
	}
}

void print_history(string* history, int count) {
	cout << "\n=== Список файлов сессии ===" << endl;
	if (count == 0)
	{
		cout << "Список пуст." << endl;
	}
	else {
		for (int i = 0; i < count; i++) {
			cout << i + 1 << ". " << history[i] << endl;
		}
	}


}


void save_history_to_disk(string* history, int count) {
	ofstream file("session_history.txt");
	if (file.is_open()) {
		for (int i = 0; i < count; i++) {
			file << history[i] << endl;
		}
		file.close();
	}
}

void load_history_from_disk(string*& history, int& count) {
	ifstream file("session_history.txt");
	if (!file.is_open()) {
		return;
	}
	string line;
	while (getline(file, line)) {
		if (!line.empty()) {
			add_to_history(history, count, line);
		}
	}
	file.close();
}