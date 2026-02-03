#include <iostream>
#include <vector>
#include <string>
#include <chrono> //для "хроно" штуки, которая в последствии будет в сиде
#include <random> //для функций рандома

using namespace std;

int getrandnumb(int a, int b) //включительно оба числа
{
	//randomchik
	unsigned seed = chrono::system_clock::now().time_since_epoch().count();
	//формировка сида, с помощью времени хроно
	default_random_engine generator(seed); //обозначение генератора
	uniform_int_distribution<int> distribution(a, b); //определение границ ифункции вызова

	return distribution(generator);
}

void printarr(vector <string> arr)
{
	for (int i = 0; i < arr.size(); i++)
	{
		cout << arr[i] << " ";
	}
	cout << "\n\n\n\n";
}

string getrandelem(vector <string> colors , vector <double> percents)
{
	if (colors.size() == percents.size() && colors.size()!=0)
	{
		//создаем пространство для выбора
		vector <string> arr;

		//если все элементы одинаковые
		bool helpa = 0;
		for (int i = 0; i < percents.size(); i++)
		{
			if (percents[i] != percents[0]) helpa = 1; //если элемент не совпал, то берём пропуск через ретюрн с одинаковыми шансами
		}
		if (helpa == 0) return colors[getrandnumb(0,colors.size()-1)]; //вернуть просто любой из этих элементов, ведь шансы у них одинаковые

		//получаем сумму всех элементов
		int sum = 0;
		for (int i = 0; i < percents.size(); i++)
		{
			sum += percents[i];
		}

		//получаем процент, которые составляют эти элементы из общей суммы
		for (int i = 0; i < percents.size(); i++)
		{
			percents[i] = percents[i] / sum;
		}

		//узнаём сколько знаков после коммы
		int maxsymbolsaft = 0;
		string numba;
		for (int i = 0; i < percents.size(); i++)
		{
			numba = to_string(percents[i]);
			if (numba.find('.') != -1) // если там вообще есть знаки после комы
			{
				while (numba.rfind('0') == numba.size() - 1) numba.pop_back(); //удаляем все нули сзади
				if (maxsymbolsaft < numba.substr(numba.find('.')).size() - 1) maxsymbolsaft = numba.substr(numba.find('.')).size() - 1; //если максимальное число знаков у этого значения больше, то перезаписать его
			}
			else if (numba.find(',') != -1) // если там вообще есть знаки после комы
			{
				while (numba.rfind('0') == numba.size() - 1) numba.pop_back(); //удаляем все нули сзади
				if (maxsymbolsaft < numba.substr(numba.find(',')).size() - 1) maxsymbolsaft = numba.substr(numba.find(',')).size() - 1; //если максимальное число знаков у этого значения больше, то перезаписать его
			}
		}

		//ограничение в 4 символа, чтобы не затягивало работу
		if (maxsymbolsaft > 4) maxsymbolsaft = 4;

		//переводим все проценты в инты, умножая на 10 в степени maxsymbolsaft
		for (int i = 0; i < percents.size(); i++)
		{
			percents[i] *= pow(10, maxsymbolsaft);
		}

		//заполняем массив значениями
		for (int i = 0; i < colors.size(); i++)
		{
			for (int j = 0; j < percents[i]; j++) arr.push_back(colors[i]); //заполняем в количестве того, сколько у них шанс
		}

		//printarr(arr); //вывод

		//результат
		string result;
		result = arr[getrandnumb(0, arr.size() - 1)]; //получаем "случайный" элемент из всех
		while (result.find(' ') != -1) result.erase(result.find(' ')); //убрать все пробелы
		if (result == "") return getrandelem(colors, percents);
		return result;
	}
	else
	{
		cout << "not allowed proportions";
		return "\nERR: not allowed proportions\n";
	}
}

int getrandelem_int(vector <int> colors, vector <double> percents)
{
	if (colors.size() == percents.size())
	{
		//создаем пространство для выбора
		vector <int> arr;

		//если все элементы одинаковые
		bool helpa = 0;
		for (int i = 0; i < percents.size(); i++)
		{
			if (percents[i] != percents[0]) helpa = 1; //если элемент не совпал, то берём пропуск через ретюрн с одинаковыми шансами
		}
		if (helpa == 0) if (colors.size() > 0) return colors[getrandnumb(0, colors.size() - 1)]; //вернуть просто любой из этих элементов, ведь шансы у них одинаковые
		//else return 0;
		//получаем сумму всех элементов
		int sum = 0;
		for (int i = 0; i < percents.size(); i++)
		{
			sum += percents[i];
		}

		//получаем процент, которые составляют эти элементы из общей суммы
		for (int i = 0; i < percents.size(); i++)
		{
			percents[i] = percents[i] / sum;
		}

		//узнаём сколько знаков после коммы
		int maxsymbolsaft = 0;
		string numba;
		for (int i = 0; i < percents.size(); i++)
		{
			numba = to_string(percents[i]);
			if (numba.find('.') != -1) // если там вообще есть знаки после комы
			{
				while (numba.rfind('0') == numba.size() - 1) numba.pop_back(); //удаляем все нули сзади
				if (maxsymbolsaft < numba.substr(numba.find('.')).size() - 1) maxsymbolsaft = numba.substr(numba.find('.')).size() - 1; //если максимальное число знаков у этого значения больше, то перезаписать его
			}
			else if (numba.find(',') != -1) // если там вообще есть знаки после комы
			{
				while (numba.rfind('0') == numba.size() - 1) numba.pop_back(); //удаляем все нули сзади
				if (maxsymbolsaft < numba.substr(numba.find(',')).size() - 1) maxsymbolsaft = numba.substr(numba.find(',')).size() - 1; //если максимальное число знаков у этого значения больше, то перезаписать его
			}
		}

		//ограничение в 4 символа, чтобы не затягивало работу
		if (maxsymbolsaft > 4) maxsymbolsaft = 4;

		//переводим все проценты в инты, умножая на 10 в степени maxsymbolsaft
		for (int i = 0; i < percents.size(); i++)
		{
			percents[i] *= pow(10, maxsymbolsaft);
		}

		//заполняем массив значениями
		for (int i = 0; i < colors.size(); i++)
		{
			for (int j = 0; j < percents[i]; j++) arr.push_back(colors[i]); //заполняем в количестве того, сколько у них шанс
		}

		//printarr(arr); //вывод

		//результат
		return arr[getrandnumb(0, arr.size() - 1)]; //получаем "случайный" элемент из всех
	}
	else
	{
		cout << "not allowed proportions";
		return -1;
	}
}

int getrandelemTOP10(vector <int> colors, vector <double> percents)
{
	int numb = getrandnumb(1, 10);
	if (numb != 10)
		return numb < 7 ? colors[0] : numb < 9 ? colors[1] : colors[2]; //шанс 60 20 10
	else return getrandelem_int(vector<int>(colors.begin() + 3, colors.end()), vector<double>(percents.begin() + 3, percents.end()));
}

//vector <string> colors = { "Blue", "Red", "Green", "Yellow" };
//vector <double> percents = { 21,532,232,34.24 };
//cout << getrandelem(colors, percents);