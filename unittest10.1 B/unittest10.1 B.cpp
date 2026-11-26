#include "pch.h"
#include "CppUnitTest.h"
#include <sstream>
#include <iostream>
#include "../lab10.1 B/lab10.1 B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace StudentLabTests
{
	TEST_CLASS(StudentFunctionsTests)
	{
	public:

		// 1. Тестування підрахунку відмінників з фізики (CountPhysicsFive)
		TEST_METHOD(TestCountPhysicsFive_MixedGrades)
		{
			const int N = 4;
			Student* students = new Student[N];
			students[0].fizyka = 5;
			students[1].fizyka = 4;
			students[2].fizyka = 5;
			students[3].fizyka = 3;

			int result = CountPhysicsFive(students, N);

			Assert::AreEqual(2, result);
			delete[] students;
		}

		TEST_METHOD(TestCountPhysicsFive_NoFives)
		{
			const int N = 2;
			Student* students = new Student[N];
			students[0].fizyka = 3;
			students[1].fizyka = 4;

			int result = CountPhysicsFive(students, N);

			Assert::AreEqual(0, result);
			delete[] students;
		}

		// 2. Тестування підрахунку довжини UTF-8 рядків (Utf8Length)
		TEST_METHOD(TestUtf8Length_CyrillicAndSymbols)
		{
			string ukrainianSurname = "Ковальчук";
			string specName = "Комп'ютерні науки";
			string emptyStr = "";

			Assert::AreEqual(9, Utf8Length(ukrainianSurname));
			Assert::AreEqual(17, Utf8Length(specName));
			Assert::AreEqual(0, Utf8Length(emptyStr));
		}

		// 3. Тестування виведення студентів без трійок (перевірка всіх гілок union)
		TEST_METHOD(TestPrintStudentsWithoutThrees_AllUnionBranches)
		{
			const int N = 4;
			Student* students = new Student[N];

			// Студент 1: KN, всі оцінки 4-5 -> має потрапити у вивід
			students[0].prizv = "Іваненко";
			students[0].spec = KN;
			students[0].fizyka = 5;
			students[0].matematyka = 4;
			students[0].prohramuvannia = 5;

			// Студент 2: INF, є трійка з чисельних методів -> не потрапляє
			students[1].prizv = "Петренко";
			students[1].spec = INF;
			students[1].fizyka = 5;
			students[1].matematyka = 5;
			students[1].chyselniMetody = 3;

			// Студент 3: FI, всі оцінки 4 -> має потрапити у вивід
			students[2].prizv = "Сидоренко";
			students[2].spec = FI;
			students[2].fizyka = 4;
			students[2].matematyka = 4;
			students[2].pedahohika = 4;

			// Студент 4: ME, двійка з фізики -> не потрапляє
			students[3].prizv = "Коваленко";
			students[3].spec = ME;
			students[3].fizyka = 2;
			students[3].matematyka = 5;
			students[3].pedahohika = 5;

			stringstream buffer;
			streambuf* oldCout = cout.rdbuf(buffer.rdbuf());

			PrintStudentsWithoutThrees(students, N);

			cout.rdbuf(oldCout);

			string expected =
				"  1. Іваненко\n"
				"  2. Сидоренко\n";

			Assert::AreEqual(expected, buffer.str());
			delete[] students;
		}

		TEST_METHOD(TestPrintStudentsWithoutThrees_NoneFound)
		{
			const int N = 1;
			Student* students = new Student[N];
			students[0].prizv = "Бондаренко";
			students[0].spec = TN;
			students[0].fizyka = 4;
			students[0].matematyka = 3;
			students[0].pedahohika = 5;

			stringstream buffer;
			streambuf* oldCout = cout.rdbuf(buffer.rdbuf());

			PrintStudentsWithoutThrees(students, N);

			cout.rdbuf(oldCout);

			string expected = " Таких студентів немає.\n";
			Assert::AreEqual(expected, buffer.str());
			delete[] students;
		}
	};
}