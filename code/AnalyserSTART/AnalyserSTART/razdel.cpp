using namespace std;

int isThereChar(char b, vector<char> a)
{
	for (int i = 0; i < a.size(); i++)
	{
		if (a[i] == b) return i;
	}
	return -1;
}

vector <string> razdel(string str, char joke = ' ')
{
//	string str = "12 23 456 "; //воображаемая строка
//	char joke = ' '; //воображаемый разделитель

	//!
		for (int g = 1; g < str.length(); g++) //проверка на кривой ввод
		{
			if (str[g] == str[g - 1] && str[g] == joke)  //Если несколько разделителей подряд
			{
				str.erase(g, 1); //уничтожение повторяющегося разделмтеля
				g--; //уменьшение индекса для коректной работы
			}
		}
	//! 

	//определение size
	int size = 1;
	for (int i = 0; i < str.length(); i++) if (str[i] == joke) size++; //подсчёт пробелов +1 = количество элементов
	string* arr = new string[size]; //создание динамического массивчика)))
	string buff; //буфер для значений

	//кастыли, которые закрывают дыры функции
	if (str[str.size() - 1] != joke) str += joke; //если в конце нету разделителя, то добавить его
	else size -= 1; //если он там есть, то уменьшить список на 1 ячейку

	for (int k = 0; k < size; k++) //перебор всех ячеек массива
	{
		for (int i = 0; i < str.size(); i++) //перебор всех символов
		{
			//этот индекс не последний?
			if (i == str.length()) { //сохранение в массив последнего элемента(иначе он теряется)
				arr[k] += buff;
				buff = ""; //буфер очищается
				k++;
			}

			if (str[i] != joke) //если место в строке это НЕ пробел
			{
				buff += str[i]; //то в буфере появляется новая цифра, это сделано для больших чисел
				//cout << "\n" << "newbufer : " << buff << endl;
			}
			else { //если там разделитель (пробел)
				arr[k] += buff; //то в массив добавляется новый элемент, который равен буферу
				buff = ""; //буфер очищается
				k++;
			}
		}
	}
	/*
	//вывод
	for (int k = 0; k < size; k++)
	{
		cout << k << " element: " << arr[k] << endl;
	}
	*/
	vector <string> f;
	//завод в вектор
	for (int i = 0; i < size; i++)
	{
		f.push_back(arr[i]);
	}
	/*
		for (int k = 0; k < f.size(); k++)
	{
		cout << k+1 << " element: " << f[k] << endl;
	}
	*/

	return f;
}

//моя вторая функция раздела. короче. и медленнее...
vector <string> razdel_2(string str, char joke = ' ')
{
	//	string str = "12 23 456 "; //воображаемая строка
	//	char joke = ' '; //воображаемый разделитель
	vector <string> arr;
	int ind;
	str += joke; //чтобы не ломалось в конце
	while (str != "")
	{
		for (int i = 0; i < str.size(); i++) if (str[i] == joke) { ind = i; break; }
		arr.push_back(str.substr(0, ind));//добавляем слово
		str = str.substr(ind+1);
	}
//	for (int i = 0; i < arr.size(); i++) cout << i+1<<")" << arr[i] << ";\n";
	return arr;
}

//моя третья попытка раздела, итог: юзай обычный, он быстренький и привычный. Скорость тут уже не в разделе зависит, а в том, сколько элементов он даёт, видимо.
vector <string> razdel_3(string str, char joke = ' ')
{
	//	string str = "12 23 456 "; //воображаемая строка
	//	char joke = ' '; //воображаемый разделитель
	str += joke;//чтобы не ломалось
	vector <string> arr{ "" };
	int j = 0;
	for (int i = 0; i < str.size(); i++)
	{
		if (str[i] != joke)
		arr[j] += str[i];
		else
		{
			while (arr[j] == " ") arr[j].erase(arr[j].find(' ')); //НОВАЯ СТРОКА ОТВЕЧАЮЩАЯ ЗА УДАЛЕНИЕ ПРОБЕЛОВ ПОЛНОСТЬЮ
			if (arr[j] != "")
			{
				arr.push_back(""); j++;
			}
		}
	}
	arr.pop_back(); //убираем 1 элемент в конце, который всегда пустой
		//for (int i = 0; i < arr.size(); i++) cout << i+1<<")" << arr[i] << ";\n";
	return arr;
}

//если юзать streamstring, то скоyрость по итогу где-то такая же как у razdel

vector <string> razdel_3_more(string str, vector <char> jokes = {' '})
{
	//	string str = "12 23 456 "; //воображаемая строка
	//	char joke = ' '; //воображаемый разделитель
	str += jokes[0];//чтобы не ломалось
	vector <string> arr{ "" };
	int j = 0;
	for (int i = 0; i < str.size(); i++)
	{
		if (isThereChar(str[i],jokes)==-1)
			arr[j] += str[i];
		else
		{
			while (arr[j][0] == ' ') arr[j] = arr[j].substr(1); //убрать пробелы с начала
			if (arr[j] != "") while (arr[j][arr[j].size() - 1] == ' ') arr[j] = arr[j].substr(0, arr[j].size() - 1); //убрать пробелы с конца
			if (arr[j] != "")
			{
				arr.push_back(""); j++;
			}
		}
	}
	arr.pop_back(); //убираем 1 элемент в конце, который всегда пустой
	//for (int i = 0; i < arr.size(); i++) while (arr[i][0] == " ") arr[i].substr(1);
		//for (int i = 0; i < arr.size(); i++) cout << i+1<<")" << arr[i] << ";\n";
	return arr;
}

string clearWord(string a)
{
	//избавляемся от знаков
	vector <char> abc{ '-','\'','а','б','в' ,'г','д','е','ё','ж','з','и','й','к','л','м','н','о','п','р','с','т','у','ф','х','ц','ч','ш','щ','ъ','ы','ь','э','ю','я','a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z' , 'ґ', 'є', 'і' , 'ї' };

	for (int i = 0; i < a.size(); i++) //для каждой буквы в "слове"
	{
		bool isLetter = false; //вспомогательная бульочка
		a[i] = tolower(a[i]); //мелкий шрифт
		for (int j = 0; j < abc.size(); j++) //для каждой буквы алфавитов и апострофа типа тоже и тире 
		{
			if (a[i] == abc[j]) isLetter = true; //если совпало то буква норм
		}
		if (isLetter == false) //если нет 
		{
			a.erase(i, 1); //БАН, ВЫРЕЗАЕМ ИЗ СЛОВА, ВУАХАХАХАХХА
			i--; //минус i, чтобы знаки не проскакивали))0)
		}
	}

	//избавляемся от растяяяянутыыых слоооов 
	for (int i = 0; i < a.size(); i++) //для каждой буквы в "слове"
	{
		bool helper = 0; //бульочка которая помогает видеть буквы только вблизи
		int counter = 0; //считалка количества повторов буквы
		//считает все повторы буквы
		for (int j = i + 1; j < a.size(); j++) //для каждой буквы в "слове" x2
		{
			if (a[i] == a[j] && helper == 0)
			{
				counter++;
			}
			if (a[i] != a[j]) helper = 1;
		}
		if (counter > 1) a.erase(i, counter); //удаляет все повторения букв, СТОЯЩИХ РЯДОМ С НЕЙ (важно)
	}

	return a; //вернуть слово без знаков усяких
}

vector <string> razdel_clear_words (string message)
{
	vector <string> arr2;
	//создание массива слов
	arr2 = razdel_3_more(message, {' ', '~'}); //разделить вопрос на слова
	for (int i = 0; i < arr2.size(); i++)
	{
		arr2[i] = clearWord(arr2[i]); //чистка по клиру
		if (arr2[i] == "") arr2.erase(arr2.begin() + i); //чистка от пустых строк
	}
	return arr2;
}