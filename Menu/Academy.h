#pragma once
#include <iostream>
#include <cstring>
#include "structs.h"
using namespace std;

enum MenuOption
{
	ADD_STUDENT = 1,
	DELETE_STUDENT,
	SHOW_ALL,
	SORT_BY_NAME,
	SORT_BY_AVERAGE,
	SEARCH_BY_NAME,    
	SHOW_BEST_STUDENT,  
	EDIT_AVERAGE,       
	DELETE_ALL,
	EXIT
};

void showMenu()
{
	cout << "\n******** Журнал студентiв ********\n";
	cout << ADD_STUDENT << " - Додати студента\n";
	cout << DELETE_STUDENT << " - Видалити студента (за ID)\n";
	cout << SHOW_ALL << " - Показати всiх студентiв\n";
	cout << SORT_BY_NAME << " - Сортувати за iменем\n";
	cout << SORT_BY_AVERAGE << " - Сортувати за середнiм балом\n";
	cout << SEARCH_BY_NAME << " - Знайти студента за iменем\n";
	cout << SHOW_BEST_STUDENT << " - Показати вiдмiнника\n";
	cout << EDIT_AVERAGE << " - Змінити середнiй бал\n";
	cout << DELETE_ALL << " - Видалити всiх студентiв\n";
	cout << EXIT << " - Вихiд\n";
	cout << "**********************************\n";
}

static uint nextId = 1;

char* copyStr(const char* src)
{
	char* dst = new char[strlen(src) + 1];
	strcpy_s(dst, strlen(src) + 1, src);
	return dst;
}

Student inputStudent()
{
	Student s{};
	s.id = nextId++;

	char buf[64];
	cout << "  Iм'я: ";
	cin.ignore();
	cin.getline(buf, 64);
	s.name = copyStr(buf);

	cout << "  Середній бал: ";
	cin >> s.average;

	cout << "  Дата народження (день мiсяць рiк): ";
	cin >> s.birthday.day >> s.birthday.month >> s.birthday.year;

	return s;
}

void printStudent(const Student& s)
{
	cout << "  [" << s.id << "] "
		<< s.name << "  |  бал: " << s.average
		<< "  |  д/н: "
		<< s.birthday.day << "."
		<< s.birthday.month << "."
		<< s.birthday.year << "\n";
}

void showAll(Student* arr, uint n)
{
	if (n == 0) { cout << "  Список порожнiй.\n"; return; }
	cout << "\n--- Список студентiв (" << n << ") ---\n";
	for (uint i = 0; i < n; i++)
		printStudent(arr[i]);
}

void addStudent(Student*& arr, uint& n)
{
	Student* tmp = new Student[n + 1];
	for (uint i = 0; i < n; i++)
		tmp[i] = arr[i];

	tmp[n] = inputStudent();
	delete[] arr;
	arr = tmp;
	n++;
	cout << "  Студента додано.\n";
}

void deleteById(Student*& arr, uint& n)
{
	if (n == 0) { cout << "  Список порожнiй.\n"; return; }

	uint id;
	cout << "  Введiть ID для видалення: ";
	cin >> id;

	
	int idx = -1;
	for (uint i = 0; i < n; i++)
		if (arr[i].id == id) { idx = (int)i; break; }

	if (idx == -1) { cout << "  Студента з таким ID не знайдено.\n"; return; }

	delete[] arr[idx].name;         

	Student* tmp = new Student[n - 1];
	for (uint i = 0, k = 0; i < n; i++)
		if ((int)i != idx) tmp[k++] = arr[i];

	delete[] arr;
	arr = tmp;
	n--;
	cout << "  Студента видалено.\n";
}

void deleteAll(Student*& arr, uint& n)
{
	for (uint i = 0; i < n; i++)
		delete[] arr[i].name;
	delete[] arr;
	arr = nullptr;
	n = 0;
	cout << "  Всiх студентiв видалено.\n";
}

void sortByName(Student* arr, uint n)
{
	for (uint i = 0; i < n - 1; i++)
		for (uint j = 0; j < n - 1 - i; j++)
			if (strcmp(arr[j].name, arr[j + 1].name) > 0)
				swap(arr[j], arr[j + 1]);
	cout << "  Вiдсортовано за iменем.\n";
}

void sortByAverage(Student* arr, uint n)
{
	for (uint i = 0; i < n - 1; i++)
		for (uint j = 0; j < n - 1 - i; j++)
			if (arr[j].average < arr[j + 1].average)   
				swap(arr[j], arr[j + 1]);
	cout << "  Вiдсортовано за середнiм балом (спадання).\n";
}

void searchByName(Student* arr, uint n)
{
	if (n == 0) { cout << "  Список порожнiй.\n"; return; }

	char buf[64];
	cout << "  Введiть iм'я для пошуку: ";
	cin.ignore();
	cin.getline(buf, 64);

	bool found = false;
	for (uint i = 0; i < n; i++)
	{
		if (strcmp(arr[i].name, buf) == 0)
		{
			printStudent(arr[i]);
			found = true;
		}
	}
	if (!found) cout << "  Нiкого не знайдено.\n";
}

void showBest(Student* arr, uint n)
{
	if (n == 0) { cout << "  Список порожнiй.\n"; return; }

	uint best = 0;
	for (uint i = 1; i < n; i++)
		if (arr[i].average > arr[best].average)
			best = i;

	cout << "  Вiдмiнник:\n";
	printStudent(arr[best]);
}

void editAverage(Student* arr, uint n)
{
	if (n == 0) { cout << "  Список порожнiй.\n"; return; }

	uint id;
	cout << "  Введiть ID студента: ";
	cin >> id;

	for (uint i = 0; i < n; i++)
	{
		if (arr[i].id == id)
		{
			cout << "  Поточний бал: " << arr[i].average << "\n";
			cout << "  Новий бал: ";
			cin >> arr[i].average;
			cout << "  Бал оновлено.\n";
			return;
		}
	}
	cout << "  Студента з таким ID не знайдено.\n";
}

void run()
{
	Student* students = nullptr;
	uint size = 0;
	int choice;

	do
	{
		showMenu();
		cout << "Ваш вибiр: ";
		cin >> choice;

		switch (choice)
		{
		case ADD_STUDENT:      addStudent(students, size);      break;
		case DELETE_STUDENT:   deleteById(students, size);      break;
		case SHOW_ALL:         showAll(students, size);         break;
		case SORT_BY_NAME:     sortByName(students, size);      break;
		case SORT_BY_AVERAGE:  sortByAverage(students, size);   break;
		case SEARCH_BY_NAME:   searchByName(students, size);    break;
		case SHOW_BEST_STUDENT:showBest(students, size);        break;
		case EDIT_AVERAGE:     editAverage(students, size);     break;
		case DELETE_ALL:       deleteAll(students, size);       break;
		case EXIT:             deleteAll(students, size); cout << "Бувай!\n"; break;
		default:               cout << "  Невiрний вибiр, спробуй ще.\n"; break;
		}

	} while (choice != EXIT);
}