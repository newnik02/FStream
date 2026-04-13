#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

struct Person {
	char name[50];
	int pol;
};

void saveBin(const char* f, Person* arr, int n) {
	ofstream out(f, ios::binary);
	out.write((char*)arr, n * sizeof(Person));
	out.close();
}

void loadBin(const char* f, Person* arr, int n) {
	ifstream in(f, ios::binary);
	in.read((char*)arr, n * sizeof(Person));
	in.close();
}


void main()
{
	setlocale(LC_ALL, "");
	Person group[] = { {"Ivanov", -1}, {"Ivanova", -1}, {"Petrov", -1}, {"Sidorova", -1}, {"Makarov", -1} };
	int n = 5;

	ifstream fin;
	string str;
	fin.open("data.txt");

	char name[50];
	int p;
	while (!fin.eof()) {
		fin >> name;
		fin >> p;
		for (int i = 0; i < n; i++) {
			if (strcmp(group[i].name, name) == 0) { group[i].pol = p; }
		}
	}
	fin.close();

	cout << "Заполненное значение pol:\n";
	for (int i = 0; i < n; i++) { cout << group[i].name << " " << group[i].pol << endl; }

	saveBin("data.bin", group, n);
	Person newGroup[5];
	loadBin("data.bin", newGroup, n);

	cout << "\nЧтение и запись из бинарного файла в новую группу:\n";
	for (int i = 0; i < n; i++) { cout << newGroup[i].name << " " << newGroup[i].pol << endl; }
}
