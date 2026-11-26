#define NOMINMAX
#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

enum Spec { KN, INF, ME, FI, TN };

struct Student
{
	string prizv;
	unsigned kurs = 0;
	Spec spec = KN;
	int fizyka = 0;
	int matematyka = 0;
	union
	{
		int prohramuvannia = 0;
		int chyselniMetody;
		int pedahohika;
	};
};

void Create(Student* p, const int N);
int Utf8Length(const string& s);
void Print(const Student* p, const int N);
void PrintStudentsWithoutThrees(const Student* p, const int N);
int CountPhysicsFive(const Student* p, const int N);

int main()
{
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	int N;
	cout << "Введіть кількість студентів: ";
	while (!(cin >> N) || N <= 0)
	{
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Помилка! Введіть додатне ціле число: ";
	}

	Student* p = new Student[N];

	Create(p, N);
	Print(p, N);

	cout << "Студенти, які вчаться без трійок (на \"відмінно\" і \"добре\"):" << endl;
	PrintStudentsWithoutThrees(p, N);

	int countPhys5 = CountPhysicsFive(p, N);
	cout << "Кількість студентів, які отримали з фізики оцінку \"5\": " << countPhys5 << endl;

	delete[] p;
	return 0;
}

void Create(Student* p, const int N)
{
	int spec;
	for (int i = 0; i < N; i++)
	{
		cout << "Студент № " << i + 1 << ":" << endl;
		cin.ignore(10000, '\n');

		cout << " прізвище: ";
		getline(cin, p[i].prizv);

		cout << " курс: ";
		while (!(cin >> p[i].kurs) || p[i].kurs < 1 || p[i].kurs > 6)
		{
			cin.clear();
			cin.ignore(10000, '\n');
			cout << " Помилка! Введіть курс (1-6): ";
		}

		cout << " спеціальність (0 - Комп'ютерні науки, 1 - Інформатика, 2 - Математика та економіка, 3 - Фізика та інформатика, 4 - Трудове навчання): ";
		while (!(cin >> spec) || spec < 0 || spec > 4)
		{
			cin.clear();
			cin.ignore(10000, '\n');
			cout << " Помилка! Введіть число від 0 до 4: ";
		}
		p[i].spec = (Spec)spec;

		cout << " оцінка з фізики: ";
		while (!(cin >> p[i].fizyka) || p[i].fizyka < 1 || p[i].fizyka > 5)
		{
			cin.clear();
			cin.ignore(10000, '\n');
			cout << " Помилка! Введіть оцінку (1-5): ";
		}

		cout << " оцінка з математики: ";
		while (!(cin >> p[i].matematyka) || p[i].matematyka < 1 || p[i].matematyka > 5)
		{
			cin.clear();
			cin.ignore(10000, '\n');
			cout << " Помилка! Введіть оцінку (1-5): ";
		}

		switch (p[i].spec)
		{
		case KN:
			cout << " оцінка з програмування: ";
			while (!(cin >> p[i].prohramuvannia) || p[i].prohramuvannia < 1 || p[i].prohramuvannia > 5)
			{
				cin.clear();
				cin.ignore(10000, '\n');
				cout << " Помилка! Введіть оцінку (1-5): ";
			}
			break;
		case INF:
			cout << " оцінка з чисельних методів: ";
			while (!(cin >> p[i].chyselniMetody) || p[i].chyselniMetody < 1 || p[i].chyselniMetody > 5)
			{
				cin.clear();
				cin.ignore(10000, '\n');
				cout << " Помилка! Введіть оцінку (1-5): ";
			}
			break;
		case ME:
		case FI:
		case TN:
			cout << " оцінка з педагогіки: ";
			while (!(cin >> p[i].pedahohika) || p[i].pedahohika < 1 || p[i].pedahohika > 5)
			{
				cin.clear();
				cin.ignore(10000, '\n');
				cout << " Помилка! Введіть оцінку (1-5): ";
			}
			break;
		}
		cout << endl;
	}
}

int Utf8Length(const string& s)
{
	int len = 0;
	for (unsigned char c : s)
	{
		if ((c & 0xC0) != 0x80)
			len++;
	}
	return len;
}

void Print(const Student* p, const int N)
{
	const string specStr[] = {
		"Комп'ютерні науки",
		"Інформатика",
		"Математика та економіка",
		"Фізика та інформатика",
		"Трудове навчання"
	};

	cout << "Таблиця успішності студентів" << endl;
	cout << "============================================================================================================================" << endl;
	cout << "| №  | Прізвище      | Курс | Спеціальність           | Фізика | Математика | Програмування | Чисельні методи | Педагогіка |" << endl;
	cout << "----------------------------------------------------------------------------------------------------------------------------" << endl;

	for (int i = 0; i < N; i++)
	{
		int prizvPad = 13 - Utf8Length(p[i].prizv);
		if (prizvPad < 0)
			prizvPad = 0;

		int specPad = 23 - Utf8Length(specStr[p[i].spec]);
		if (specPad < 0)
			specPad = 0;

		cout << "| " << setw(2) << right << i + 1 << " ";
		cout << "| " << p[i].prizv << string(prizvPad, ' ') << " ";
		cout << "| " << setw(4) << right << p[i].kurs << " ";
		cout << "| " << specStr[p[i].spec] << string(specPad, ' ') << " ";
		cout << "| " << setw(6) << right << p[i].fizyka << " ";
		cout << "| " << setw(10) << right << p[i].matematyka << " ";

		switch (p[i].spec)
		{
		case KN:
			cout << "| " << setw(13) << right << p[i].prohramuvannia << " "
				<< "| " << setw(15) << right << " " << " "
				<< "| " << setw(10) << right << " " << " |" << endl;
			break;
		case INF:
			cout << "| " << setw(13) << right << " " << " "
				<< "| " << setw(15) << right << p[i].chyselniMetody << " "
				<< "| " << setw(10) << right << " " << " |" << endl;
			break;
		case ME:
		case FI:
		case TN:
			cout << "| " << setw(13) << right << " " << " "
				<< "| " << setw(15) << right << " " << " "
				<< "| " << setw(10) << right << p[i].pedahohika << " |" << endl;
			break;
		}
	}

	cout << "============================================================================================================================" << endl;
	cout << endl;
}

void PrintStudentsWithoutThrees(const Student* p, const int N)
{
	int count = 0;
	for (int i = 0; i < N; i++)
	{
		int thirdGrade = 0;
		switch (p[i].spec)
		{
		case KN:
			thirdGrade = p[i].prohramuvannia;
			break;
		case INF:
			thirdGrade = p[i].chyselniMetody;
			break;
		case ME:
		case FI:
		case TN:
			thirdGrade = p[i].pedahohika;
			break;
		}

		if ((p[i].fizyka == 4 || p[i].fizyka == 5) &&
			(p[i].matematyka == 4 || p[i].matematyka == 5) &&
			(thirdGrade == 4 || thirdGrade == 5))
		{
			count++;
			cout << setw(3) << right << count << ". " << p[i].prizv << endl;
		}
	}

	if (count == 0)
	{
		cout << " Таких студентів немає." << endl;
	}
}

int CountPhysicsFive(const Student* p, const int N)
{
	int count = 0;
	for (int i = 0; i < N; i++)
	{
		if (p[i].fizyka == 5)
		{
			count++;
		}
	}
	return count;
}