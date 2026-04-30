#include <iostream>  //Вывод в консоль
#include <fstream>   //Работа с файлами
#include <sstream>   //Работа с потоками строк
#include <string> //Работа со строками
#include <vector> // Работа с динамическими массивами
#include <map> // Работа с ассоциативными массивами (словари)
#include <set> // Работа с множествами
#include <algorithm> // Алгоритмы (сортировка и т.д.)
#include <cmath> // Математические функции
#include <iomanip> // Форматирование вывода
#include <io.h>
#include <fcntl.h>
#include <windows.h>
using namespace std;
string normalize(const string& s) // Убирает лишние пробелы, табуляции и возвраты каретки, оставляя только один пробел между словами
{
	string result; 
	bool prevSpace = true; // Флаг, указывающий, был ли предыдущий символ пробелом (изначально true, чтобы игнорировать начальные пробелы)
	for (char c : s) // Проходим по каждому символу строки
	{
		if (c == ' ' || c == '\t' || c == '\r') // Если символ - пробел, табуляция или возврат каретки
		{
			if (!prevSpace) result += ' '; // Если предыдущий символ не был пробелом, добавляем один пробел в результат
			prevSpace = true;
		}
		else 
		{
			result += c; // Если символ не является пробелом, табуляцией или возвратом каретки, добавляем его в результат
			prevSpace = false;
		}
	}
	if (!result.empty() && result.back() == ' ') // Убираем пробел в конце, если он есть
		result.pop_back(); // Убираем последний символ, если он пробел
	return result;
}

vector<string> split(const string& s, char delim) // Разбивает строку s на части по разделителю delim и возвращает вектор строк
{
	vector<string> tokens; // Результат - вектор строк
	string token; // Временная строка для хранения текущего токена
	istringstream ss(s);//Создаёт поток из строки s
	while (getline(ss, token, delim)) // Читает из потока ss до символа delim и сохраняет в token
	{
		size_t start = token.find_first_not_of(" \t\r"); //Ищет первую позицию, которая не является пробелом, табуляцией или возвратом каретки
		size_t end = token.find_last_not_of(" \t\r");//Ищет последнюю позицию, которая не является пробелом, табуляцией или возвратом каретки
		if (start != string::npos)//Если найдется хотя бы один символ, который не является пробелом, табуляцией или возвратом каретки
			tokens.push_back(token.substr(start, end - start + 1));//Добавляем в результат подстроку от start до end (включительно)
	}
	return tokens;
}

int main() 
{
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
	setvbuf(stdout, nullptr, _IOFBF, 1024);
	setlocale(LC_ALL, ".UTF8");
	ifstream fin("input.txt"); // Открываем файл для чтения
	if (!fin.is_open()) 
	{
		cerr << "Файл input.txt не найден\n";
		return 1;
	}

	ofstream fout("output.txt");
	if (!fout.is_open()) 
	{
		cerr << "Файл output.txt не найден\n";
		return 1;
	}

	// --- Чтение участников ---
	string firstLine;
	while (getline(fin, firstLine)) // Читаем строки, пока не найдём непустую
	{
		firstLine = normalize(firstLine); //Делаем строку реально пустой, если в ней нет слов, но есть проьелы и т.д.
		if (!firstLine.empty()) break; // Если строка не пустая, выходим из цикла
	}

	vector<string> participants;
	{ //Скобки для ограничения области видимости переменных
		istringstream ss(firstLine); 
		int n; ss >> n;// Читаем количество участников. После этого курсор стоит после числа
		string name;
		while (ss >> name) participants.push_back(name); // Читаем имена участников и добавляем в вектор
	}

	// paid[name] - сколько заплатил
	// owe[name]  - сколько должен
	map<string, double> paid, owe; 
	for (auto& p : participants) { paid[p] = 0.0; owe[p] = 0.0; } //Явно ставим 0.0, чтобы гарантировать, что все участники есть в словарях

	//Чтение трат
	string line;
	while (getline(fin, line)) 
	{
		line = normalize(line);
		if (line.empty()) continue;// Игнорируем пустые строки

		// Разбить на часть до '/' и после
		string mainPart, excludePart;
		size_t slashPos = line.find('/');
		if (slashPos != string::npos) 
		{
			mainPart = normalize(line.substr(0, slashPos)); // Основная часть до '/'
			excludePart = normalize(line.substr(slashPos + 1)); // Часть после '/'
		}
		else {
			mainPart = line; // Если '/' нет, вся строка записывается
		}

		// Парсим: <Имя> <Сумма>
		istringstream ss(mainPart);
		string payerName;
		double amount;
		if (!(ss >> payerName >> amount)) continue; // Если не удалось прочитать имя и сумму, пропускаем эту строку

		// Проверяем, что плательщик в списке
		if (paid.find(payerName) == paid.end()) continue;

		paid[payerName] += amount; // Увеличиваем сумму, которую заплатил участник

		// Исключённые участники
		set<string> excluded;
		if (!excludePart.empty())  //Разбиваем строку исключенных
		{
			auto excNames = split(excludePart, ','); 
			for (auto& en : excNames) 
			{
				if (!en.empty()) excluded.insert(en); // Добавляем в множество исключённых, если имя не пустое
			}
		}

		// Включённые участники
		vector<string> included;
		for (auto& p : participants) 
		{
			if (excluded.find(p) == excluded.end())
				included.push_back(p);
		}

		if (included.empty()) continue;

		double share = amount / (double)included.size();
		for (auto& p : included) 
		{
			owe[p] += share;
		}
	}
	fin.close();

	// Вывод части 1
	fout << fixed << setprecision(2);
	for (auto& p : participants) // Выводим имя участника, сколько он заплатил и сколько должен
	{
		fout << p << " " << paid[p] << " " << owe[p] << "\n";
	}

	// Вычисление баланса
	// balance > 0 => должны вернуть (кредитор)
	// balance < 0 => должен отдать  (дебитор)
	// Жадный алгоритм для минимизации количества транзакций: всегда переводим от самого большого дебитора к самому большому кредитору
	// 1e-9 используется для сравнения с нулём, чтобы избежать проблем с точностью при работе с числами с плавающей запятой
	vector<pair<double, string>> creditors, debtors;
	for (auto& p : participants) 
	{
		double balance = paid[p] - owe[p];
		if (balance > 1e-9) // Если баланс положительный, добавляем в список кредиторов
			creditors.push_back({ balance, p });
		else if (balance < -1e-9) // Если баланс отрицательный, добавляем в список дебиторов
			debtors.push_back({ -balance, p });
	}

	// Сортируем по убыванию суммы для жадного алгоритма
	sort(creditors.begin(), creditors.end(), greater<>());
	sort(debtors.begin(), debtors.end(), greater<>());

	
	vector<tuple<string, double, string>> transactions;
	size_t ci = 0, di = 0;
	while (ci < creditors.size() && di < debtors.size()) // Пока есть кредиторы и дебиторы
	{
		double cAmount = creditors[ci].first; // Сумма, которую должен получить кредитор
		double dAmount = debtors[di].first; // Сумма, которую должен отдать дебитор
		string cName = creditors[ci].second; // Имя кредитора
		string dName = debtors[di].second; // Имя дебитора

		double transfer = min(cAmount, dAmount); // Сумма, которую будет переведена от дебитора к кредитору

		// Округляем до 2 знаков
		transfer = round(transfer * 100.0) / 100.0;

		if (transfer > 1e-9) 
		{
			transactions.push_back({ dName, transfer, cName }); // Сохраняем транзакцию: кто платит, сколько и кому
		}

		creditors[ci].first -= transfer; // Уменьшаем сумму, которую должен получить кредитор
		debtors[di].first -= transfer; // Уменьшаем сумму, которую должен отдать дебитор

		if (creditors[ci].first < 1e-9) ci++; // Если кредитор получил всю сумму, переходим к следующему
		if (debtors[di].first < 1e-9) di++; // Если дебитор отдал всю сумму, переходим к следующему
	}

	// Вывод части 2
	for (auto& [sender, amount, receiver] : transactions) // Выводим транзакцию: кто платит, сколько и кому
	{
		fout << sender << " " << amount << " " << receiver << "\n";
	}

	fout.close();
	cout << "Выполнено. Результаты записаны в output.txt\n";
	return 0;
}