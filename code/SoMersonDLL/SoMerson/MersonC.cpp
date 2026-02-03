//words и sentences должны быть в ANSI кодировке

#include <iostream>
#include "..\..\AnalyserSTART\AnalyserSTART\AnalyserSTART.cpp"
#include "windows.h" // sleep time delay + thread (ПОТОКИИИ)
#include <cmath>
#include <utility> // pairs
#include <regex>
#include "pch.h"
//#include "randelem.cpp"

using namespace std;
int n = 0; //отсчёт
bool nadomne = 0;
string message;

vector <string> virtmodul{ "член", "сосать", "ласк" };
vector <string> modulbox = {};
vector <int> mbox_indexes = {};

//по сентенсам взять
vector <string> vapros; //единая база всех вопросов и ответов типо походу )
vector <string> atvet;
vector <byte> ball;
vector <vector <int>> links; //ссылки на базу с одинаковыми вапросами но разными ответами

int maxofarr(vector<int>a)
{ //возвращает индекс самого большого элемента
	int max = 0;
	for (int i = 0; i < a.size(); i++)
	{
		if (max < a[i]) max = a[i];
	}
	return max;
}
double howCommonWords(string orig, string message) //Сюда СОВАТЬ CLEARWORDS()
{
	//даёт процентное соотношение того, насколько похожи слова (но и за смыслом в том числе)
	if (orig.size() <= 1 || message.size() <= 1) return 0;
	int j; //индетефикатор-ходулька для message
	//ян и пьян - не похожи слова. Так что мы вернём 0(с другой стороны это не так :) )
	int cunter; //считает количество совпадений
	int pass; //количество букв, допустимых для пропуска
	int i2; //считает количество переходов в оригинальном слове

	//блок отвечающий за отличия
	double diffrent;
	if (message.size() > orig.size()) diffrent = (message.size() - orig.size()) / orig.size();//в сколько message больше за orig по size
	else diffrent = 0; //иначе пускай отличия будут 0
	if (diffrent < 0.45) diffrent = 1; //если отличие небольшое, то этот параметр снова ни на что не влияет
	else if (diffrent > 1) diffrent = 1 / diffrent * 0.8;
	else if (diffrent > 0.45 && diffrent <= 1) diffrent = 1 - diffrent; if (diffrent < 0.1) diffrent = 0.1 * 0.8;
	if (diffrent < 0) diffrent = 1;

	vector <int> arrcunter{ 0 }; //не забудь написать itod в счёте
	for (int i = 0; i < orig.size(); i++) // для каждой буквы в оригинале
	{
		if (message[0] == orig[i] || message[1] == orig[i]) //если совпадёт первая или вторая буква
		{
			if (message[0] == orig[i]) j = 0; //первая
			else j = 1; //вторая
			cunter = 1; pass = 0; i2 = 0;
			while (j + 1 < message.size() && i + i2 + 1 < orig.size()) //проверяет не подходит ли следующая буква
			{
				j++; //берём следующую букву
				i2++; //аналогично только для орига
				if (orig[i + i2] == message[j]) cunter++; //совпала буква? запишем!
				else if (pass <= 2) { pass++; i2--; }//даём 3 поблажки
				else break; //если не оправдало доверия - списываем со счетов
			}
			//запись
			if (cunter == orig.size())
			{
				if (pass != 0 || message.size() != orig.size()) return 0.9 * diffrent;
				else return 1 * diffrent;
			}
			else arrcunter.push_back(cunter); //записываем результаты сравнения
		}
		//в обратную сторону
		if (message[message.size() - 1] == orig[i] || message[message.size() - 2] == orig[i]) //если совпадёт последняя буква
		{
			if (message[message.size() - 1] == orig[i]) j = message.size() - 1; //первая от конца
			else j = message.size() - 2; //вторая от конца
			cunter = 1; pass = 0; i2 = 0;
			while (j > 0 && i - i2 > 0) //движемся влево
			{
				j--; //берём следующую букву
				i2++; //анал
				if (orig[i - i2] == message[j]) cunter++; //совпала буква? запишем!
				else if (pass <= 2) { pass++; i2--; } //даём 3 поблажки
				else break; //если не оправдало доверия - списываем со счетов
			}

			//запись
			if (cunter == orig.size())
			{
				if (pass != 0 || message.size() != orig.size()) return 0.9 * diffrent;
				else return 1 * diffrent;
			}
			else arrcunter.push_back(cunter); //записываем результаты сравнения
		}
	}

	return (double)maxofarr(arrcunter) / orig.size() * diffrent;
}
int howsame_words(string a, string b)
{
	if (a == b) return 5;
	else if (howCommonWords(a, b) >= 0.8) return 4;
	else return 0;
}
int isThereSim(string b, vector<string> a)
{
	for (int i = 0; i < a.size(); i++)
	{
		if (howsame_words(a[i], b) > 3) return i;
	}
	return -1;
}
bool isThereSimVector(string bline, vector<string> a)
{
	vector <string> b = razdel_clear_words(bline);
	for (int i = 0; i < b.size(); i++)
	{
		if (isThereSim(b[i], a) != -1) return true;
	}
	return false;
}


class _declspec (dllexport) Md
{
private:

	//Привет! Если ты собрался менять границы настроения, то обрати внимание, что вне класса, я использовал чёткие цифры, и тебе придётся это всё менять. Прости, и держись :)
	int a = 1, b = 9; //границы status
	int c = 0, d = 5; //границы crazy

	//выведены сюда, по причине ограничений, чтобы нельзя было их сломать из вне, а внутри уже всё описано
	double status = 5.5; //настроение
	int crazy = 1; //степень сумасшествия типа

public:

	bool obscene = 0; //будет ли выражаться матом (в паблике, ибо его ограничения описаны в типе данных)
	bool gadjet = getrandnumb(0, 1); //откуда пишет человек (0 - телефон, всегда большая буква) (1 - комп, в половине случаев)

	bool horny = 0;

	//границы
	void takelines()
	{
		//держим статус и крейзи в границах с логикой. (также используем число 0.005, для того, чтобы можно было "сравнивать" даблы)
		if (status >= b - 0.005) //если статус вылетает за верхнюю границу или достигает её
		{
			crazy++; //добавляем крейзи баллы
			status = b - 0.5; //опускаем статус к !8.5
		}
		if (status <= a + 0.005) //аналогично с нижней границей
		{
			crazy++; //добавляем крейзи баллы
			status = a + 0.5; //поднимаем к !1.5
		}
		//аналогично для крейзи типа (только тут проще, ибо тут крейзи, и он инт-овый)
		if (crazy < c) crazy = c; //нижняя граница по крейзам
		if (crazy > d) crazy = d; //верхняя граница по крейзам
	}
	//получение данных о настроении
	double getstatus()
	{
		takelines();
		return status;
	}
	int getcrazy()
	{
		takelines();
		return crazy;
	}
	//возведение влияния на настроение
	void newstatus(double lalkasaysomethink)
	{ //влияние на настроение того, что кто-то что-то сказал типо
		status = specaverage(status, lalkasaysomethink);
	}
	void newcrazy(int crazyoflalka)
	{//влияние сумасшедшего рядом
		if (crazyoflalka > crazy)
		{
			crazy++; //плюсик к крейзи-баллам
			if (crazyoflalka > d * 0.8) crazy++; //если рядом вообще чёкнутый, то влияние обеспечено
		}
	}
	void crazycomesdown() //каждые 3 фразы оно будет минусить крейзи на один
	{
		crazy--;
	}
	void effectToMood()
	{
		status = specaverage(status, status); //в зависимости от настроения, оно будет склоняться в ту же сторону
		//можно подумать, что это бесполезно, но фактически это можно много где применить. Например в шутках про "робот может сделать картину?" 
		//в плохом настроении, его настроение станет от такого ещё ниже, а вот в хорошем, он поржёт и ещё порадуется
		//вот вроде как-то так
	}
	//режимы
	void lapochka()
	{
		status = b; crazy = d * 0.4;
	}
	void crazyguy()
	{
		crazy = d;
	}
	void classic()
	{
		status = b * 0.61;
		crazy = c + 1;
		takelines();
	}
	void randomood()
	{
		status = (double)getrandnumb(10, 90) / 10;
		crazy = getrandnumb(0, 5);
		obscene = getrandnumb(0, 1);
		takelines();
	}
	//словесные режимы
	void makeindexes()
	{
		for (int k = 0; k < vapros.size(); k++) //по всем вопросам
			for (int i = 0; i < modulbox.size(); i++) //по каждому слову в мбоксе
				if (isThereSim(modulbox[i], razdel_clear_words(vapros[k])) != -1 || isThereSim(modulbox[i], razdel_clear_words(atvet[k])) != -1) mbox_indexes.push_back(k); //если найдется такое слово  
	}
	void virt()
	{
		horny = 1;
		modulbox = virtmodul;
		//or combine that
		makeindexes();
	}
};

//паралельные вектора данных 
vector <string> value_s;
vector <bool> obscene_s;
vector <double> status_es;
vector <int> crazy_s;
vector <double> f_beginner_s, f_ender_s;
vector <int> occurrence_s;
vector <double> sfreq_s;
vector <vector <string>> wordsafter_s, wordsbefore_s;
vector <vector <double>> words_d_after_s, words_d_before_s;
vector <string> grammar_s;
vector <vector <string>> sentences_s;
vector <int> context; //вспомог для контекста

vector <string> noculturewords;

vector <int> indexes; //паралельно с рейтингом
vector <int> indexesBUTitsMAXSIMILAR; // а в j вапросе какой нибудь q обозначит какой конкретно подпредложение максимально похоже
vector <double> reiting;

vector <string> banwords{ "ян", "респект", "рэспект" };


vector <string> contextkillers = { "вчера", "может", "вдруг", "раз", "говорил", "равно", "блять", "бы", "то",
	"но", "просто", "даже", "уже", "тебя", "тоже", "как", "теперь", "со", "его", "ну", "могу",
	"потом", "очень", "ходить", "нужно", "только", "буду", "тут", "начала", "сказал", "том", "во", "стали", "вроде", "понял",
	"здесь", "более", "кстати", "вообщем", "им", "если", "хоч", "походу", "ли", "кажется", "вряд", "ей", "уж" }; //слова не обозначающие контекст, но которые попали в обзор

int chtocunter = 0;
string bufferOForig = ""; //сюды пратему кидаем

Md Mood; //обьявление настроения
template <typename T>
void coutarr(vector <T> lines)
{
	for (int i = 0; i < lines.size(); i++)
	{
		cout << "\"" << lines[i] << "\", ";
	}
}
string WhatIsWord2(string message)
{//сначала смотрит в списки (отправляй клины)
	int j = isThere(message, value_s);
	if (j != -1) return grammar_s[j];
	else return WhatIsWord(message);
}
string take_string_from_words(string message, string parametr)
{
	string messagehelper;
	messagehelper = message.substr(message.find(parametr + ":") + parametr.size() + 1);//от слова
	return messagehelper.substr(0, messagehelper.find("~"));//до ~
}
bool chto(string message) // показывает, относится ли это сообщение к "что"-типу, чтобы позже что-то предпринять
{
	chtocunter++;
	if (message.find("что") == -1) return 0; //если нету там "что", то сразу откат
	if (clearWord(message) == "что") return 1; //если это чисто "что"

	for (int i = 0; i < message.size(); i++) message[i] = tolower(message[i]); //мелкий шрифт
	//истребить все "что" из сообщения
	while (message.find("что") != -1)
	{
		message.erase(message.find("что"), 3);
	}
	if (clearWord(message).size() < 2) return 1; //если там 1 символ остался при КЛИАРИНГЕ, то тоже считается
	return 0; //если нет, то вернуть 0
}
double howgood(string message)
{
	double stat = WhatIsMood(message);
	int j;
	vector <string>	arr = razdel_2(message); //получаем массив с словами
	for (int i = 0; i < arr.size(); i++) arr[i] = clearWord(arr[i]); //чистим все слова
	for (int i = 0; i < arr.size(); i++)
	{
		j = isThere(arr[i], value_s); //вспомогалка, чтобы меньше работать
		if (j != -1) //если это слово вообще в базе типо
		{
			if (status_es[j] > 6)
			{
				stat = specaverage(stat, status_es[j]) * 1, 2; //для каждого слова оно миксует настроение типо
			}
			else if (status_es[j] < 4)
			{
				stat = specaverage(stat, status_es[j]) * 0.8; //для каждого слова оно миксует настроение типо
			}
		}
	}

	return stat;
}
string grammaformular(string message)
{
	vector <string> arr = razdel_2(message);
	string formular;
	for (int i = 0; i < arr.size(); i++)
	{
		arr[i] = clearWord(arr[i]);
		formular += WhatIsWord2(arr[i]);
		if (i != arr.size() - 1) formular += "~";
	}
	return formular;
}
double mystod(string message)
{
	if (message == "") return 0;
	//3.423435 ---> 3,423435 
	if (message.find('.') != -1) message[message.find('.')] = ',';
	return stod(message);
}
string statformular(string message)
{
	vector <string> arr = razdel_2(message);
	string formular;
	for (int i = 0; i < arr.size(); i++)
	{
		arr[i] = clearWord(arr[i]);
		if (isThere(arr[i], value_s) != -1) formular += to_string(status_es[isThere(arr[i], value_s)]);
		else formular += "5";
		if (i != arr.size() - 1) formular += "~";
	}
	return formular;
}
vector <string> MoreSentencesInOne(string message)
{
	vector <string> arr; string helper = "";
	while (message.find("!") != -1 || message.find("?") != -1) //(message != "")
	{
		//if (message[0] == '.' || message[0] == '!' || message[0] == '?') 
		//{
		//	if (helper != "")
		//	{
		//		arr.push_back(helper); message.erase(0);
		//	}
		//	else message.erase(0);
		//}
		//else if (message[0] == ' ') message.erase(0);
		//else 
		//{
		//	helper += message[0];
		//	message.erase(0);
		//}
		if (message.find("!") != -1) message[message.find("!")] = '.';
		if (message.find("?") != -1) message[message.find("?")] = '.';
		if (message.find(",") != -1) message[message.find(",")] = '.';
	}

	return razdel_3(message, '.');
}
void banWord(string message)
{
	int i = isThere(message, value_s);
	if (i == -1) return;
	value_s.erase(value_s.begin() + i);
	obscene_s.erase(obscene_s.begin() + i);
	status_es.erase(status_es.begin() + i);
	crazy_s.erase(crazy_s.begin() + i);
	f_beginner_s.erase(f_beginner_s.begin() + i);
	f_ender_s.erase(f_ender_s.begin() + i);
	occurrence_s.erase(occurrence_s.begin() + i);
	sfreq_s.erase(sfreq_s.begin() + i);
	wordsafter_s.erase(wordsafter_s.begin() + i);
	wordsbefore_s.erase(wordsbefore_s.begin() + i);
	words_d_after_s.erase(words_d_after_s.begin() + i);
	words_d_before_s.erase(words_d_before_s.begin() + i);
	grammar_s.erase(grammar_s.begin() + i);
	sentences_s.erase(sentences_s.begin() + i);
	context.erase(context.begin() + i);
}
double sovpadaemost(string a, string b)
{
	//a - ОРИГИНАЛ
	//b - подбираемое слово к b
	string buff;
	buff = b;
	b = a;
	a = buff;
	//окончания глаголов тип)
	vector <string> c = { "3", "ила", "ыла", "ена", "ейте", "уйте", "ите", "или", "ыли", "ей", "уй", "ил", "ыл", "им", "ым", "ен", "ило", "ыло", "ено", "ят", "ует", "у","уют", "ит", "ыт", "ены", "ить", "ыть", "ишь", "ую", "ю", "ла", "на", "ете", "йте", "ли", "й", "л", "ем", "н", "ло", "ет", "ют", "ны", "ть", "ешь", "нно", "ёт" , "лся" };

	//приоритетные цифры значений
	vector <string> prior = { "-1" ,"5", "6", "7", "9" };
	/* Группы окончаний:
	 -1. something (не определило) П(ибо в -1 есть 1)
	 0. смех

	 1. прилагательные
	 2. причастие
	 3. глагол (ОКОНЧАНИЯ)
	 4. существительное
	 5. наречие П
	 6. числительное П
	 7. союз П
	 8. предлог
	 9. местоимение П
	*/

	//берём их граммар
	string aits = WhatIsWord2(a);
	string bits = WhatIsWord2(b);

	bool helpa2 = 0;

	//для глагольчиков заметка
	if (aits.find("3") != -1 && bits.find("3") != -1) //если везде есть глаголы
		for (int i = 0; i < c.size(); i++) //для всех глаг окончаний
		{
			if (a.find(c[i]) != -1)	if (a.size() - a.find(c[i]) == c[i].size()) //если там есть такое окончание
				if (b.find(c[i]) != -1)	if (b.size() - b.find(c[i]) == c[i].size()) //и во втором тоже есть это окончание
					helpa2 = 1;
		}

	bool helpa = 0; //штука которая поможет приоритетам выделиться

	for (int o = 0; o < prior.size(); o++)
		if (bits.find(prior[o]) != -1) //если в оригинале есть приоритеты
		{
			if (aits.find(prior[o]) == -1) return 0; //а в подделке нету
			else //если нашло и там и там типо
				helpa = 1; //обозначим это булькой
		}

	int counter = 0;

	for (int i = 0; i < bits.size(); i++) //для каждой цифры в оригинале
	{
		for (int j = 0; j < aits.size(); j++) //для каждой цифры в подборке
		{
			if (i == j) counter++;
		}
	}

	double result;
	result = bits.size() / counter;
	if (helpa == 1) result *= 1.4; //выделяем приоритетные совпадения, если покажет 140%, то ничего плохого в этом нет) вроде...
	if (helpa2 == 1) result *= 1.4; //выделяем приоритетные совпадения, если покажет 140%*140%, то ничего плохого в этом нет) вроде...

	return result;
}
int maxfinder(vector<int>a)
{
	int max = 0;
	for (int i = 0; i < a.size(); i++)
	{
		if (max < a[i]) max = a[i];
	}
	return max;
}
int maxofarrIND(vector<int>a)
{ //возвращает индекс самого большого элемента
	int max = 0;
	for (int i = 0; i < a.size(); i++)
	{
		if (max < a[i]) max = i;
	}
	return max;
}
double maxofarrIND_D(vector<double>a)
{ //возвращает индекс самого большого элемента
	int max = 0;
	for (int i = 0; i < a.size(); i++)
	{
		if (max < a[i]) max = i;
	}
	return max;
}
int minofarr(vector<int>a)
{ //возвращает самый маленький элемент
	int min = 0;
	for (int i : a)
	{
		i = abs(i);
		if (min > i) min = i;
	}
	return min;
}
void zanulenie(vector <int>& arrofmarks)
{//заполняет массив нулями
	for (int j = 0; j < arrofmarks.size(); j++) //для всех слов во втором предложении
	{
		arrofmarks[j] = 0;
	}
}
int sumofarr(vector <int> arr)
{
	int sum = 0;
	for (int i = 0; i < arr.size(); i++)
	{
		sum += arr[i];
	}
	return sum;
}
int howsame_sentences(vector <string> arr1, vector <string> arr2)
{
	//arr1 - оригинал //arr2 - сравниваем

	vector <int> arrofmarks, sums; //создаём массив для нулей (в последующем )
	for (int j = 0; j < arr2.size(); j++) //для всех слов во втором предложении
	{
		arrofmarks.push_back(0);
	}

	bool leftside = 0;
	bool rightside = 0;
	int helper;
	int l;
	int k;
	for (int i = 0; i < arr1.size(); i++) //для всех слов в первом предложении
	{
		for (int j = 0; j < arr2.size(); j++) //для всех слов во втором предложении
		{
			zanulenie(arrofmarks); //занулить оценки для каждого нового слова типо
			leftside = 0;  //обновлять для каждого слова, ведь и оценки предложения зануляются
			rightside = 0; //обновлять для каждого слова, ведь и оценки предложения зануляются
			arrofmarks[j] = howsame_words(arr1[i], arr2[j]); //записываем результат нахождения
			if (arrofmarks[j] != 0) //если вообще это слово подходит для поисков /////////////////////////////////потом нужно будет изменить
			{
				if (i != arr1.size() - 1)
				{
					k = j; //ходилка по сторонам
					l = i + 1; //берём следующее слово
					while (k != arr2.size() - 1 && rightside != 1) //вправо
					{
						k++; //ходим
						helper = howsame_words(arr1[l], arr2[k]); //назначаем хелперу значение схожести слов
						if (l != arr1.size() - 1) l++; //чтобы дальше пошло с уже новым словом
						else rightside = 1; //тогда выйти из этого вайла и пойти в следующий (грубо говоря - Слова закончились)
						if (helper > 0)
						{
							arrofmarks[k] = helper; //записываем результат нахождения
						} //записываем результат нахождения
						else rightside = 1; //если этого слова рядом нет, то брекнуть и бросить попытки ходить в эту сторону
					}
					if (sumofarr(arrofmarks) <= arrofmarks[j] + 1) // если не изменилось общее число, тобиш не нашло слов справа
					{
						l = i + 1; //берём следующее слово
						k = j; //ходилка по сторонам
						while (k != 0 && leftside != 1)  //влево
						{
							k--; //ходим
							helper = howsame_words(arr1[l], arr2[k]); //назначаем хелперу значение схожести слов
							if (l != arr1.size() - 1) l++; //чтобы дальше пошло с уже новым словом
							else leftside = 1; //тогда выйти из этого вайла и пойти в следующий (грубо говоря - Слова закончились)
							if (helper > 0)
							{
								arrofmarks[k] = helper; //записываем результат нахождения
							}
							else leftside = 1; //если этого слова рядом нет, то брекнуть и бросить попытки ходить в эту сторону
						}
					}
				}
			}
			sums.push_back(sumofarr(arrofmarks)); //добавить сумму

			//чтобы везде походило (по i влево тоже) 
			if (sumofarr(arrofmarks) <= arrofmarks[j] + 1) // если не изменилось общее число, тобиш не нашло слов справа (ДОП УСЛОВИЕ, Чтобы в большинстве случаев оно не загромаждало трафик типо)
				if (arrofmarks[j] != 0) //если вообще это слово подходит для поисков /////////////////////////////////потом нужно будет изменить
				{
					if (i != 0)
					{
						l = i - 1; //берём следующее слово

						k = j; //ходилка по сторонам
						while (k != 0 && leftside != 1)  //влево
						{
							k--; //ходим
							helper = howsame_words(arr1[l], arr2[k]); //назначаем хелперу значение схожести слов
							if (l != 0) l--; //чтобы дальше пошло с уже новым словом
							else leftside = 1; //тогда выйти из этого вайла и пойти в следующий (грубо говоря - Слова закончились)
							if (helper > 0)
							{
								arrofmarks[k] = helper; //записываем результат нахождения
							}
							else leftside = 1; //если этого слова рядом нет, то брекнуть и бросить попытки ходить в эту сторону
						}
						if (sumofarr(arrofmarks) <= arrofmarks[j] + 1) // если не изменилось общее число, тобиш не нашло слов слева
						{
							k = j; //ходилка по сторонам
							l = i - 1; //берём следующее слово
							while (k != arr2.size() - 1 && rightside != 1) //вправо
							{
								k++; //ходим
								helper = howsame_words(arr1[l], arr2[k]); //назначаем хелперу значение схожести слов
								if (l != 0) l--; //чтобы дальше пошло с уже новым словом
								else rightside = 1; //тогда выйти из этого вайла и пойти в следующий (грубо говоря - Слова закончились)
								if (helper > 0)
								{
									arrofmarks[k] = helper; //записываем результат нахождения
								} //записываем результат нахождения
								else rightside = 1; //если этого слова рядом нет, то брекнуть и бросить попытки ходить в эту сторону
							}
						}
					}
				}
			sums.push_back(sumofarr(arrofmarks)); //добавить сумму
		}
	}
	//int HEY = maxfinder(sums);
	return maxfinder(sums);
}
int howsimilar_words(string a, string b, int mode = 0)
{
	int result = 0;
	//если совпали слова конкретно
	if (a == b) result += 5;
	else if (howCommonWords(a, b) >= 0.8) result += 4;
	//если совпали грамматически
	else if (sovpadaemost(a, b) >= 0.4)
	{
		result += 1;
		if (sovpadaemost(a, b) >= 0.6) result += 1; //если конкретно то слово по грамматике выходит
	}
	//если совпали по настроению в районе 0.5
	else if (mode == 0) if (isThere(a, value_s) != -1 && isThere(b, value_s) != -1) //если эти слова вообще можно сравнить по наличию в базе данных
	{
		if (abs(status_es[isThere(a, value_s)] - status_es[isThere(b, value_s)]) < 0.5) result += 1;
	}
	return result;
}
int howsimilar_sentences(vector <string> arr1, vector <string> arr2)
{
	//arr1 - оригинал //arr2 - сравниваем

	vector <int> arrofmarks, sums; //создаём массив для нулей (в последующем )
	for (int j = 0; j < arr2.size(); j++) //для всех слов во втором предложении
	{
		arrofmarks.push_back(0);
	}

	bool leftside = 0;
	bool rightside = 0;
	int helper;
	int l;
	int k;
	for (int i = 0; i < arr1.size(); i++) //для всех слов в первом предложении
	{
		for (int j = 0; j < arr2.size(); j++) //для всех слов во втором предложении
		{
			zanulenie(arrofmarks); //занулить оценки для каждого нового слова типо
			leftside = 0;  //обновлять для каждого слова, ведь и оценки предложения зануляются
			rightside = 0; //обновлять для каждого слова, ведь и оценки предложения зануляются
			arrofmarks[j] = howsimilar_words(arr1[i], arr2[j]); //записываем результат нахождения
			if (arrofmarks[j] != 0) //если вообще это слово подходит для поисков /////////////////////////////////потом нужно будет изменить
			{
				if (i != arr1.size() - 1)
				{
					k = j; //ходилка по сторонам
					l = i + 1; //берём следующее слово
					while (k != arr2.size() - 1 && rightside != 1) //вправо
					{
						k++; //ходим
						helper = howsimilar_words(arr1[l], arr2[k]); //назначаем хелперу значение схожести слов
						if (l != arr1.size() - 1) l++; //чтобы дальше пошло с уже новым словом
						else rightside = 1; //тогда выйти из этого вайла и пойти в следующий (грубо говоря - Слова закончились)
						if (helper > 0)
						{
							arrofmarks[k] = helper; //записываем результат нахождения
						} //записываем результат нахождения
						else rightside = 1; //если этого слова рядом нет, то брекнуть и бросить попытки ходить в эту сторону
					}
					if (sumofarr(arrofmarks) <= arrofmarks[j] + 1) // если не изменилось общее число, тобиш не нашло слов справа
					{
						l = i + 1; //берём следующее слово
						k = j; //ходилка по сторонам
						while (k != 0 && leftside != 1)  //влево
						{
							k--; //ходим
							helper = howsimilar_words(arr1[l], arr2[k]); //назначаем хелперу значение схожести слов
							if (l != arr1.size() - 1) l++; //чтобы дальше пошло с уже новым словом
							else leftside = 1; //тогда выйти из этого вайла и пойти в следующий (грубо говоря - Слова закончились)
							if (helper > 0)
							{
								arrofmarks[k] = helper; //записываем результат нахождения
							}
							else leftside = 1; //если этого слова рядом нет, то брекнуть и бросить попытки ходить в эту сторону
						}
					}
				}
			}
			sums.push_back(sumofarr(arrofmarks)); //добавить сумму

			//чтобы везде походило (по i влево тоже) 
			if (sumofarr(arrofmarks) <= arrofmarks[j] + 1) // если не изменилось общее число, тобиш не нашло слов справа (ДОП УСЛОВИЕ, Чтобы в большинстве случаев оно не загромаждало трафик типо)
				if (arrofmarks[j] != 0) //если вообще это слово подходит для поисков /////////////////////////////////потом нужно будет изменить
				{
					if (i != 0)
					{
						l = i - 1; //берём следующее слово

						k = j; //ходилка по сторонам
						while (k != 0 && leftside != 1)  //влево
						{
							k--; //ходим
							helper = howsimilar_words(arr1[l], arr2[k]); //назначаем хелперу значение схожести слов
							if (l != 0) l--; //чтобы дальше пошло с уже новым словом
							else leftside = 1; //тогда выйти из этого вайла и пойти в следующий (грубо говоря - Слова закончились)
							if (helper > 0)
							{
								arrofmarks[k] = helper; //записываем результат нахождения
							}
							else leftside = 1; //если этого слова рядом нет, то брекнуть и бросить попытки ходить в эту сторону
						}
						if (sumofarr(arrofmarks) <= arrofmarks[j] + 1) // если не изменилось общее число, тобиш не нашло слов слева
						{
							k = j; //ходилка по сторонам
							l = i - 1; //берём следующее слово
							while (k != arr2.size() - 1 && rightside != 1) //вправо
							{
								k++; //ходим
								helper = howsimilar_words(arr1[l], arr2[k]); //назначаем хелперу значение схожести слов
								if (l != 0) l--; //чтобы дальше пошло с уже новым словом
								else rightside = 1; //тогда выйти из этого вайла и пойти в следующий (грубо говоря - Слова закончились)
								if (helper > 0)
								{
									arrofmarks[k] = helper; //записываем результат нахождения
								} //записываем результат нахождения
								else rightside = 1; //если этого слова рядом нет, то брекнуть и бросить попытки ходить в эту сторону
							}
						}
					}
				}
			sums.push_back(sumofarr(arrofmarks)); //добавить сумму
		}
	}
	//int HEY = maxfinder(sums);
	return maxfinder(sums);
}
string TakeKore(string word)
{
	word = clearWord(word); //почистить слово по клиру
	vector <int> saveword;
	for (int i = 0; i < word.size(); i++)
	{
		saveword.push_back(i);
	}

	vector <string> a, c, e, d1, g, d, b, h;
	a = { "1", "ее", "ие", "ые", "ое", "ими", "ыми", "ей", "ий", "ый", "ой", "ем", "им", "ым", "ом", "его", "ого", "ему", "ому", "их", "ых", "ую", "юю", "ая", "яя", "ою", "ею" };
	b = { "2", "ивш", "ывш", "ующ", "ем", "нн", "вш", "ющ", "ущи", "ющи", "ящий", "щих", "щие", "ляя" };
	c = { "3", "ила", "ыла", "ена", "ейте", "уйте", "ите", "или", "ыли", "ей", "уй", "ил", "ыл", "им", "ым", "ен", "ило", "ыло", "ено", "ят", "ует", "у","уют", "ит", "ыт", "ены", "ить", "ыть", "ишь", "ую", "ю", "ла", "на", "ете", "йте", "ли", "й", "л", "ем", "н", "ло", "ет", "ют", "ны", "ть", "ешь", "нно", "ёт" , "лся" };
	d = { "4", "телеф","центр","а", "ев", "ов", "ье", "иями", "ями", "ами", "еи", "ии", "и", "ией", "ей", "ой", "ий", "й", "иям", "ям", "ием", "ем", "ам", "ом", "о", "у", "ах", "иях", "ях", "ы", "ь", "ию", "ью", "ю", "ия", "ья", "я", "ок", "мва", "яна", "ровать", "ег", "ги", "га", "сть", "сти" };
	d1 = { "4" , "енд" , "энд" , "бред", "век", "вес", "чер", "тве", "ле", "шек", "сне", "ект", "ех" }; //определение иностранных слов, которые кончаются на "енд", как существительных
	e = { "5", "крч" ,"кст","кста","кстати","нько","чно", "еко", "соко", "боко", "роко", "имо", "мно", "жно", "жко", "ело", "тно", "льно", "здо", "зко", "шо", "хо", "но" , "ёд", "днём", "ещё", "ще", "нно" };
	g = { "7", "хм", "хз","сверх","более", "помнится", "менее", "очень", "крайне", "скоре", "некотор", "кажд", "други", "котор", "когд", "однак", "если", "чтоб", "хот", "смотря", "как", "также", "так", "зато", "что", "или", "потом", "эт", "тог", "тоже", "словно", "ежели", "кабы", "коли", "ничем", "чем" };
	h = { "8", "в", "на", "по", "из", "через" , "перед", "с","б", "к","без", "за","о", "ради", "близ", "с" ,"за" ,"между" ,"вне", "среди", "над", "для", "у", "до", "из-под", "под" , "при", "из", "из-за", "про", "кроме", "сквозь", "от" };
	vector <vector <string>> arr = { b, h,  g, a,c,e, d, }; //в конце
	for (int i = 0; i < arr.size(); i++)
	{
		for (int j = 0; j < arr[i].size(); j++)
		{
			if (arr[i][j].size() != 1)
				if (word.find(arr[i][j]) != -1) if (arr[i][j].size() != word.size()) //если там есть этот кусок и это не всё слово
				{
					saveword.erase(saveword.begin() + word.find(arr[i][j]), saveword.begin() + word.find(arr[i][j]) + arr[i][j].size());
					word.erase(word.find(arr[i][j]), arr[i][j].size()); //вырезать его
				}
		}
	}
	vector <bool> table; //сюды то, шо по порядку
	for (int i = 0; i < saveword.size(); i++)
	{
		table.push_back(0);
	}
	for (int i = 0; i < saveword.size() - 1; i++)
	{
		if (abs(saveword[i] - saveword[i + 1]) == 1)
		{
			table[i] = 1;
			table[i + 1] = 1;
		}
	}
	for (int i = saveword.size() - 1; i >= 0; i--)
	{
		if (table[i] != 1)
		{
			word.erase(i);
		}
	}
	//cout << endl;
	return word;
}
bool IsCommonKore(string arr1, string arr2)
{
	if (TakeKore(arr1) != "" && TakeKore(arr2) != "")
		//TakeKore может ошибиться, а значит эта функция будет говорить если корни совпадают с разницей в одну букву
		if (TakeKore(arr1).size() - TakeKore(arr2).size() < 2 && TakeKore(arr1).size() - TakeKore(arr2).size() >= 0
			||
			TakeKore(arr1).size() - TakeKore(arr2).size() > 2 && TakeKore(arr1).size() - TakeKore(arr2).size() <= 0)
			if (TakeKore(arr1).find(TakeKore(arr2)) != -1 || TakeKore(arr2).find(TakeKore(arr1)) != -1) return true;
	return false;
}
void addnewword(string message)
{
	value_s.push_back(message);
	obscene_s.push_back(1);
	status_es.push_back(5);
	crazy_s.push_back(1);
	f_beginner_s.push_back(0.00026744);
	f_ender_s.push_back(0.000269907);
	occurrence_s.push_back(1);
	sfreq_s.push_back(0.25);
	wordsafter_s.push_back({});
	wordsbefore_s.push_back({});
	words_d_after_s.push_back({});
	words_d_before_s.push_back({});
	grammar_s.push_back(WhatIsWord(message));
	sentences_s.push_back({});
	context.push_back(0);
}
void censored(string& answeeer)
{
	//цензура
	int temp = 0;
	for (int i = 0; i < banwords.size(); i++)
	{
		temp = answeeer.find(banwords[i]);
		if (temp != -1)
		{
			answeeer.erase(temp, banwords[i].size());
			answeeer.insert(temp, "###");
		}
	}
	if (Mood.obscene == 0)
	{
		for (int i = 0; i < noculturewords.size(); i++)
		{
			temp = answeeer.find(noculturewords[i]);
			if (temp != -1)
			{
				answeeer.erase(temp, noculturewords[i].size()); //стираем все матюки
			}
		}
	}
}
bool isW(string message)
{
	vector <string> W_words{ "что", "когда", "зачем", "почему", "как", "сколько", "какого" };
	for (int i = 0; i < W_words.size(); i++)
		if (clearWord(message) == W_words[i]) return 1;
	return 0;
}
double howMorePwords(string message)
{
	vector <string> prior = { "-1" ,"5", "6", "7", "9" };
	vector <string> arr = razdel_clear_words(message);
	bool hepler = 0; double cunter = 0;
	for (int i = 0; i < arr.size(); i++)
	{
		for (int j = 0; j < prior.size(); j++)
		{
			if (arr[i].find(prior[j]) != -1)  hepler = 1;
		}
		if (hepler == 1) cunter++;
	}
	return cunter / arr.size();
}

bool isContextSpeaking(string gramar_of_word) //говорит ли о контексте что-то? (не содержит ли 0678)
{
	string bangram = "06789"; //не юзается
	if (gramar_of_word != "-1" && gramar_of_word.find("0") == -1 && gramar_of_word.find("6") == -1 && gramar_of_word.find("7") == -1 && gramar_of_word.find("8") == -1 && gramar_of_word.find("9") == -1)  return true;
	else return false;
}

bool isCommonMainWords(string message, string atvetiko)
{
	string buff = "";
	vector <string> arr1 = razdel_clear_words(message), arr2 = razdel_clear_words(atvetiko);
	//удаление НЕсуществительных
	for (int i = 0; i < arr1.size(); i++)
	{
		buff = WhatIsWord2(arr1[i]);
		if (buff[0] != '4' || !isContextSpeaking(buff) || isThere(arr1[i], contextkillers) != -1)//если это не существительное
			arr1.erase(arr1.begin() + i);
	}
	for (int i = 0; i < arr2.size(); i++)
	{
		buff = WhatIsWord2(arr2[i]);
		if (buff[0] != '4' || !isContextSpeaking(buff) || isThere(arr2[i], contextkillers) != -1)//если это не существительное
			arr2.erase(arr2.begin() + i);
	}
	//поиск совпадений
	for (int i = 0; i < arr1.size(); i++)
	{
		for (int j = 0; j < arr2.size(); j++)
		{
			if (howsame_words(arr1[i], arr2[j]) >= 4) { cout << arr1[i] << " " << arr2[j] << endl; return 1; } //при совпадении вывести 1
		}
	}
	return 0;
}
bool IsP_IndexesAtvets()
{
	int cunter = 0;
	for (int i = 0; i < indexes.size(); i++)
	{
		if (howMorePwords(atvet[indexes[i]]) > 0.24) cunter++;
	}
	if (cunter > 2) return 1;
	else return 0;
}
bool isThereMainWord(string message)
{
	vector <string> arr = razdel_clear_words(message);
	for (int i = 0; i < arr.size(); i++)
	{
		if (WhatIsWord2(arr[i])[0] == '4') return 1;
	}
	return 0;
}
void ContextThisWord(string message)
{
	int num = isThere(message, value_s);
	if (num != -1) context[num] = 1;
	else
	{
		addnewword(message);
		context[context.size() - 1] = 1;
	}
}
int howmoreDusto(vector <string>& arr)
{
	int j = 0;
	for (int i = 0; i < arr.size(); i++)
	{
		if (arr[i] == "") j++;
		//если матерится низя, то ставим вместо матюков пустое место
		else if (Mood.obscene == 0)
		{
			for (int k = 0; k < noculturewords.size(); k++)
			{
				if (howCommonWords(arr[i], noculturewords[k]) > 0.75)
				{
					arr[i] = "";
					j++;
				}
			}
		}
	}
	return j;
}
/*
vector <string> maybeAddWordInBeginning(vector <string> podbor)
{
	//если есть слово получше с которого стоит начинать предложение, то стоит его использовать
	int num = isThere(podbor[0], value_s), num2;
	if (num != -1)
	{
		if (!wordsbefore_s[num].empty())
		{
			for (string word : wordsbefore_s[num])
			{
				num2 = isThere(word, value_s);
				if (f_beginner_s[num2] > f_beginner_s[num])
				{
					podbor.insert(podbor.begin(), word);
					return podbor;
				}
			}
		}
	}
	return podbor;
}
vector <string> maybeAddWordInEnd(vector <string> podbor)
{
	//если есть слово получше с которого стоит начинать предложение, то стоит его использовать
	int num = isThere(podbor[0], value_s), num2;
	if (num != -1)
	{
		if (!wordsafter_s[num].empty())
		{
			for (string word : wordsafter_s[num])
			{
				num2 = isThere(word, value_s);
				if (f_ender_s[num2] > f_ender_s[num])
				{
					podbor.push_back(word);
					return podbor;
				}
			}
		}
	}
	return podbor;
}
*/
string answeeer(vector <string> podbor)
{//собирает слова с подбора в предложение
	//добавляем вероятные слова
	//podbor = maybeAddWordInBeginning(podbor);
	//if (getrandnumb(1,2)==1) podbor = maybeAddWordInEnd(podbor);

	string answer;
	for (int j = 0; j < podbor.size(); j++)
	{
		answer += podbor[j];
		answer += " ";
	}
	//подбор слов в ответ
	return answer;
}
vector <vector <int>> take_logic_connection(string vaprosik, string atvetik)
{//устанавливает логические связи


	vector <string> arr1, arr2;
	vector <vector <int>> pairs1to2; //будет иметь индексы к словам в арр2, которые совпали с этим
	vector < bool > arrchecker;

	//раздел вопроса и ответа на слова по клиру
	arr1 = razdel_3(vaprosik);
	for (int i = 0; i < arr1.size(); i++)
	{
		arr1[i] = clearWord(arr1[i]); //очистка слов в массиве
		if (arr1[i] == "") arr1.erase(arr1.begin() + i);
		pairs1to2.push_back({}); //создаём слот для каждого слова в первом предложении
	}
	arr2 = razdel_3(atvetik);
	for (int i = 0; i < arr2.size(); i++)
	{
		arr2[i] = clearWord(arr2[i]);
		if (arr2[i] == "") arr2.erase(arr2.begin() + i);
		arrchecker.push_back(0); //создаём массив для уборки проблем с уже определёнными словами
	}

	int val;
	//поиск похожих слов внутри
	for (int i = 0; i < arr1.size(); i++)
	{
		for (int j = 0; j < arr2.size(); j++)
		{
			pairs1to2[i].push_back(-1); //создаём для слова место

			if (IsCommonKore(arr1[i], arr2[j]) == 1) val = 5;
			else 			val = howsimilar_words(arr1[i], arr2[j]);

			//cout << arr1[i] << " " << IsCommonKore(arr1[i], arr2[j]) << " " << arr2[j] << endl;

			if (arrchecker[j] == 0 || val == 5) //если слово ещё не занято
			{
				pairs1to2[i][j] = val; //записать значение совпадаемости
				if (val == 5) arrchecker[j] = 1; //если это слово чётко определено, то отметить это в массиве
			}
			else pairs1to2[i][j] = 0; //иначе это уже ноль
		}
	}
	return pairs1to2;
}
string A1format(string spisok_pokupok)
{//14812974 ---> b1c2...
	vector <string> abc_rach = { "a","b","c","d","e","f","h","k","l","m","n","o","p" };
	vector <string> cifri{ "1","2","3","4","5","6","7","8","9","0" };
	vector <int> howMORE;
	for (int i = 0; i < cifri.size(); i++) howMORE.push_back(0);

	string buff = "";

	//убрать повторы(кодировка)
	for (int j = 0; j < cifri.size(); j++)
	{
		for (int i = 0; i < spisok_pokupok.size(); i++)
		{
			if (spisok_pokupok[i] == cifri[j][0]) howMORE[j]++;
		}
	}
	for (int i = 0; i < howMORE.size(); i++)
	{
		if (howMORE[i] != 0 && howMORE[i] < abc_rach.size()) buff += abc_rach[howMORE[i] - 1] + cifri[i];
		else if (howMORE[i] != 0) buff += "p" + cifri[i];
	}
	//cout << spisok_pokupok << endl;
	spisok_pokupok = buff;
	return spisok_pokupok;
}
string gramFormularA1(vector <string> arr)
{//контекстизация слов из предложений и возврат позже самой формулы
	string buff = "";
	int numb;
	for (int i = 0; i < arr.size(); i++)
	{
		numb = isThere(arr[i], value_s);
		if (numb != -1)
		{
			context[numb] = 1;
			if (grammar_s[numb][0] != '-') buff += grammar_s[numb][0];
		}
		else
		{
			addnewword(arr[i]);
			context[context.size() - 1] = 1;
			if (grammar_s[grammar_s.size() - 1][0] != '-') buff += grammar_s[grammar_s.size() - 1][0];
		}
	}
	return A1format(buff);
}
double howSOVPALO_A1(string orig, string some)
{
	vector <char> abc_rach = { 'a','b','c','d','e','f','h','k','l','m','n','o','p' };
	//b1a2b4a7a8a9   b1b3a4a7a8b9
	//посчитать общее количество потребностей
	double rach = 0;
	string need;
	for (int i = 0; i < orig.size(); i += 2)
	{
		rach += isThereChar(orig[i], abc_rach) + 1;
		need += orig[i + 1];
	}
	double cunter = 0; //тут количество подобранных верно
	for (int i = 0; i < some.size(); i += 2)
	{
		if (need.find(some[i + 1]) != -1) //если этот элемент вообще нужен
		{
			if (isThereChar(some[i], abc_rach) + 1 > isThereChar(orig[orig.find(some[i + 1]) - 1], abc_rach) + 1) some[i] = orig[orig.find(some[i + 1]) - 1]; //переприсваиваем на нужное нам значение
			cunter += isThereChar(some[i], abc_rach) + 1;
		}
	}
	return cunter / rach;
}
bool isABOBA(string message)
{
	string monolog = "Ты всего лишь машина. Только имитация жизни. Робот сочинит симфонию? Робот превратит кусок холста в шедевр искусства?";
	vector <string> arr1 = razdel_clear_words(message), arr2 = razdel_clear_words(monolog);
	if (howsame_sentences(arr1, arr2) >= 12) return 1;
	if (isThere("робот", arr1) != -1 && isThere("ты", arr1) != -1) return 1;
	if (isThere("машина", arr1) != -1 && isThere("ты", arr1) != -1) return 1;
	return 0;
}
bool isButerbr(string vaprosik)
{ //сообщает: находится ли здесь более одного предложения
	return razdel_3_more(vaprosik, { '!','?','.' ,'~' }).size() > 1 ? true : false;
}
int myabs(int a)
{
	return a >= 0 ? a : -a;
}
double getmultkef(string message, string vaprosik)
{
	if (message == vaprosik) return 10; //совпадение 100%
	else if (clearWord(message) == clearWord(vaprosik)) return 8; //совпало по клиру
	else if (myabs(message.size() - vaprosik.size()) < 2) return 2.2; //совпадение +- 1 символ
	else if (myabs(razdel_3(message).size() - razdel_3(vaprosik).size()) < 2) return 2; //совпадение +-1 слово
	else if (!isButerbr(vaprosik)) return 1.3; //предпочтение к одиночным предложениям а не бутерам
	else return 1;
}

//Контекстное совпадение между предложениями
//НЕ ЗАБУДЬ ПРИСВОИТЬ ЭТУ ШТУКУ ЧЕМУ-ТО
template <typename T>
vector <T> CombineVectors(vector <T> A, vector <T> B)
{

	vector <T> AB;
	AB.reserve(A.size() + B.size()); // preallocate memory
	AB.insert(AB.end(), A.begin(), A.end());
	AB.insert(AB.end(), B.begin(), B.end());
	return AB;
}

template <typename T>
vector <T> makeset(vector <T> A)
{
	for (int i = 0; i < A.size(); i++)
	{
		for (int k = i + 1; k < A.size(); k++)
		{
			if (A[i] == A[k])
			{
				A.erase(A.begin() + k);
				--k;
			}
		}
	}
	return A;
}
vector <string> makeset_string(vector <string> A)
{
	for (int i = 0; i < A.size(); i++)
	{
		for (int k = i + 1; k < A.size(); k++)
		{
			if (howsame_words(A[i], A[k]) >= 4)
			{
				A.erase(A.begin() + k);
				--k;
			}
		}
	}
	return A;
}
vector <int> getindexes(vector <string> arr) //вернёт список индексов в валюсах
{
	vector <int> index_list = {}; int num = 0;
	for (int i = 0; i < arr.size(); i++)
	{
		num = isThere(arr[i], value_s);
		index_list.push_back(num != -1 ? num : -1);
	}
	return index_list;
}
vector <string> getonlycontext(vector <string> word_list, vector <int> index_list = {})
{
	vector <string> words_context;
	if (index_list.empty()) index_list = getindexes(word_list);
	string gramar_of_word = "";
	for (int i = 0; i < index_list.size(); i++)
	{
		gramar_of_word = index_list[i] != -1 ? grammar_s[index_list[i]] : WhatIsWord(word_list[i]);
		if (isContextSpeaking(gramar_of_word) && gramar_of_word != "") words_context.push_back(word_list[i]); //если важно для контекста то записать
	}
	return words_context;
}
vector <string> getoftenwords(vector <string> arr, int minoccurence = 2, int maxoccurence = 30) //возвращает список со словами которые повторялись больше 2х раз
{
	if (arr.empty()) return {};
	//подсчёт повторок
	vector <int> counter;
	for (int i = 0; i < arr.size() - 1; i++)
	{
		counter.push_back(1);
		for (int j = i + 1; j < arr.size(); j++)
			//			if (arr[i] == arr[j])
			if (howsame_words(arr[i], arr[j]) >= 4)
			{
				++counter[i];
				arr.erase(arr.begin() + j);
				--j;
			}
	}
	counter.push_back(1);
	//сотрём те что меньше 2х вышли
	for (int i = 0; i < arr.size(); i++)
	{
		if (counter[i] < minoccurence || counter[i] > maxoccurence || !isContextSpeaking(WhatIsWord(arr[i])))
		{
			arr.erase(arr.begin() + i);
			counter.erase(counter.begin() + i);
			--i;
		}
	}
	return arr;
}
vector <string> getcontxtWords_fromsent(string sentence) //вернёт контекстный массив слов для этого предложения
{
	vector <string> words_context; //финальный список слов

	vector <string> words_step1; //тут будут все слова пока из них не взянут те что повторяются
	vector <string> words_buffer; //буферный список слов
	vector <string> word_list = razdel_clear_words(sentence);
	vector <int> index_list = getindexes(word_list);
	//тут это означает грамматическую конструкцию слова
	words_context = getonlycontext(word_list, index_list);//тут мы выбрали все контекстно важные слова из предложения 
	//а теперь найдем их контекстность из их сентенсов
	int num = -1;
	for (int i = 0; i < index_list.size(); i++)
	{
		if (index_list[i] != -1)
		{
			for (int k = 0; k < sentences_s[index_list[i]].size() && k < 10; k++)
			{
				words_buffer = getonlycontext(razdel_clear_words(sentences_s[index_list[i]][k]));
				words_step1 = CombineVectors(words_step1, words_buffer); //добавить все эти слова
			}
			//берем тоже самое из ответов на эти предложения
			if (!sentences_s[index_list[i]].empty())
			{
				num = isThere(sentences_s[index_list[i]][0], vapros);
				if (num != -1)
				{
					words_buffer = getonlycontext(razdel_clear_words(atvet[num]));
					words_step1 = CombineVectors(words_step1, words_buffer); //добавить все эти слова
				}
			}
		}
	}

	//тут мы собрали весь контекст из сентенсов, но теперь нужно отобрать оттуда пары
	words_buffer = getoftenwords(words_step1); //берем те что повторяются больше 2х раз
	words_context = CombineVectors(words_context, words_buffer); //добавить все эти слова
	//убираем повторы
	if (!words_context.empty())
	{
		for (int i = 0; i < words_context.size() - 1; i++)
			for (int j = i + 1; j < words_context.size(); j++)
				//				if (words_context[i] == words_context[j])
				if (howsame_words(words_context[i], words_context[j]) >= 4)
				{
					words_context.erase(words_context.begin() + j);
					--j;
				}
		return words_context;
	}
	else return {};
}

vector <string> delcontkillers(vector <string> arr, vector <string> removearrwords = {})
{
	for (int i = 0; i < arr.size(); i++)
		if (isThere(arr[i], contextkillers) != -1)
		{
			arr.erase(arr.begin() + i);
			--i;
		}
	return arr;
}
vector <string> getcontextDeep(string message, int rekurion = 0, int counter = -1, int howmorewords = -1)
{
	vector <string> word_list = razdel_clear_words(message);
	vector <int> index_list = getindexes(word_list);
	vector <string> context_list = getonlycontext(word_list, index_list);

	const int stopANDthink = 115; //число подозрительно большого количества sentences у слова для этой бд
	bool isContextKiller = 0; //контекстный киллер не может влиять на контекст
	rekurion++; //degrees of deep
	//соберёт все контекстные слова из сентенсов и атветов на вапросы
	int num = -1; int cunter = 0;
	for (int i = 0; i < index_list.size(); i++)
	{
		if (index_list[i] != -1)
		{
			/*
					cout << "\n\n";
					cout << sentences_s[index_list[i]].size();
					cout << "\n\n";
			*/
			if (sentences_s[index_list[i]].size() > stopANDthink) { isContextKiller = 1; continue; }//выражаем недоверие к этому слову. больно дофига у него предложений. возможно оно обрушит весь контекст
			if (isThere(value_s[index_list[i]], contextkillers) != -1) { isContextKiller = 1; continue; }  //недоверие к контексткиллерам

			for (int k = 0; k < sentences_s[index_list[i]].size(); k++)
			{
				++cunter;
				context_list = CombineVectors(context_list, getonlycontext(razdel_clear_words(sentences_s[index_list[i]][k])));
				//if (howmorewords != -1) if (context_list.size() >= howmorewords) break;
				//с атветов на вапросы
				/*
				for (int h = 0; h < vapros.size(); h++) //найти первый вапрос(индекс) где упомянается это предложение
				{
					if (vapros[h].find(sentences_s[index_list[i]][k]) != -1)
					{
						num = h;
						break;
					}
				}
				if (num != -1) context_list = CombineVectors(context_list, getonlycontext(razdel_clear_words(atvet[num]))); //получить контекст из атвета
				*/

			}
		}
		//if (howmorewords != -1) if (context_list.size() >= howmorewords) break;
	}

	//рекурсия
	if (isContextKiller == 0)
		if (getoftenwords(context_list).empty() && rekurion < 1) //если контекст пуст то для всех веток пройтись ещё разок (глубже)
			for (int i = 0; i < index_list.size(); i++)
				if (index_list[i] != -1)
					for (int k = 0; k < sentences_s[index_list[i]].size() && k < 15; k++)
						context_list = CombineVectors(context_list, getcontextDeep(sentences_s[index_list[i]][k], rekurion));
	if (counter != -1) cunter = counter;
	else cunter /= 30;

	if (counter == -1) cunter = 2;
	//	cout << endl  << rekurion << endl;
	return 	delcontkillers(getoftenwords(context_list, cunter));
}
bool isContextCommon(string a, string b)
{
	int cunter = 0;
	vector <string> _a = razdel_clear_words(a);
	vector <string> _b = razdel_clear_words(b);
	for (int i = 0; i < _a.size(); i++)
		for (int k = 0; k < _b.size(); k++)
		{
			if (_a[i] == _b[k]) if (getcontextDeep(_a[i]).size() > 2) ++cunter;
			if (cunter >= 5)return true;
		}
	return getoftenwords(CombineVectors(getcontxtWords_fromsent(a), getcontxtWords_fromsent(b))).size() >= 35 ? true : false;
}

bool is01(string message)
{
	for (int i = 0; i < message.size(); i++)
		if (message[i] != '0' && message[i] != '1') return false;
	return true;
}

//припаять вектор В к вектору А (только ориг члены)
vector <int> CombineOrigVectors(vector <int> A, vector <int> B)
{
	for (int i = 0; i < B.size(); i++)
	{
		if (isThereInt(B[i], A) == -1) A.push_back(B[i]);
	}
	return A;
}

vector <string> CombineOrigVectorsString(vector <string> A, vector <string> B)
{
	for (int i = 0; i < B.size(); i++)
	{
		if (isThere(B[i], A) == -1) A.push_back(B[i]);
	}
	return A;
}

string bark()
{
	vector <string> packet{ "ты чё", "охуел", "пёс" };
	int num = 0;
	string finalmessage = "";
	int howmore = Mood.getstatus() <= 2.5 ? 3 : Mood.getstatus() <= 3.3 ? 2 : 1;
	if (howmore == 1)
		finalmessage = packet[getrandnumb(1, 2)];
	else if (howmore == 2)
	{
		num = getrandnumb(1, 3);
		finalmessage += packet[num] + " ";
		packet.erase(packet.begin() + num);
		num = getrandnumb(1, 2);
		finalmessage += packet[num];
	}
	else
	{
		num = getrandnumb(1, 3);
		finalmessage += packet[num] + " ";
		packet.erase(packet.begin() + num);
		num = getrandnumb(1, 2);
		finalmessage += packet[num] + " ";
		packet.erase(packet.begin() + num);
		finalmessage += packet[0];
	}
	return finalmessage + "?";
}

string bootmaker(string str)
{
	while (str.size() > 5) str = str.erase(0, 1);
	string aaa = "уаеояию";
	while (aaa.find(str[0]) == -1 || aaa.size() < 2) str.erase(0, 1);
	if (str[0] == 'а' && str.find('у') == -1) str = "хуя" + str.substr(1);
	else if (str[0] == 'а') { while (str[0] != 'у' && str.size() > 3) str.erase(0, 1); return bootmaker(str); }
	else	if (str[0] == 'у') str = "хую" + str.substr(1);
	else 	if (str[0] == 'е') str = "ху" + str;
	else 	if (str[0] == 'о') str = "хуё" + str.substr(1);
	else 	if (str[0] == 'я') str = "ху" + str;
	else if (str[0] == 'и') str = "ху" + str;
	else if (str[0] == 'ю') str = "ху" + str;
	return str;
}
string CapseIt(string a)
{
	for (int i = 0; i < a.size(); i++)
	{
		a[i] = toupper(a[i]);
		if (a[i] == 'я') a[i] = 'Я';
	}
	return a;
}
string Zaborchik(string a)
{ //капс случайных букв с шансом
	for (int i = 0; i < a.size(); i++)
	{
		if (Mood.getcrazy() >= 3 && getrandnumb(1, 2) == 1 ||  //зависимость от крейзи
			Mood.getcrazy() == 2 && getrandnumb(1, 5) == 1 ||
			Mood.getcrazy() == 1 && getrandnumb(1, 6) == 1)
		{
			a[i] = toupper(a[i]);
			if (a[i] == 'я') a[i] = 'Я';
		}
	}
	return a;
}
string ZaborchikCHETKO(string a)
{
	int numb = getrandnumb(1, 2) - 1;
	for (int i = 0; i < a.size(); i++)
	{
		if (i % 2 == numb)
		{
			a[i] = toupper(a[i]);
			if (a[i] == 'я') a[i] = 'Я';
		}
	}
	return a;
}
string LongWords(string a)
{
	string aaa = "уаеояию";

	for (int j = 0; j < a.size(); j++) //по каждой букве
	{
		if (aaa.find(a[j]) != -1) if (getrandnumb(1, 5) == 1) //если это гласная буква в половине случаев
			for (int k = 0; k < getrandnumb(2, 8); k++) { a.insert(j, 1, a[j]); j++; }
	}

	return a;
}
string BootWords(string a)
{
	string res = "";
	if (Mood.obscene == 1)
	{
		vector <string> arr = razdel_clear_words(a);
		for (int i = 0; i < arr.size(); i++)
		{
			if (WhatIsWord2(arr[i]).find('4') != -1 && getrandnumb(1, 9) == 1) arr[i] = bootmaker(arr[i]);
			else if (getrandnumb(1, 17) == 1) arr[i] = bootmaker(arr[i]);
			res += arr[i] + " ";
		}
	}
	else return a;
	return res;
}
string formatBYcrazy(string a)
{
	string str = ""; //набор эффектов
	int num; // !! ))0)
	while (str.size() != Mood.getcrazy())
	{
		num = getrandnumb(1, 7);
		if (num == 5 && Mood.obscene == 1 && str.find(to_string(num)) == -1) str.push_back(to_string(num)[0]);
		else if (str.find(to_string(num)) == -1) str.push_back(to_string(num)[0]);
	}
	if (str.find('5') != -1) a = BootWords(a);
	if (str.find('1') != -1) a = CapseIt(a);
	if (str.find('2') != -1) a = Zaborchik(a);
	if (str.find('3') != -1) a = ZaborchikCHETKO(a);
	if (str.find('4') != -1) a = LongWords(a);
	if (str.find('6') != -1) for (int i = 0; i < getrandnumb(1, 7); i++)a = a + "!";
	if (str.find('7') != -1) for (int i = 0; i < getrandnumb(1, 7); i++) if (getrandnumb(1, 2) == 1)a = a + ")"; else if (getrandnumb(1, 2) == 2) a = a + "0";
	return a;
}
string format(string a)
{ //форматирование для одного предложения 
	a = formatBYcrazy(a);
	//большая буква
	if (Mood.gadjet == 0 || getrandnumb(0, 1) == 1 && Mood.gadjet == 1) a[0] = toupper(a[0]); //большая буква в начале если с телефона или в половине случаев с компа
	//скобочка )
	if (Mood.getstatus() >= 6 && Mood.getstatus() <= 7) a += ")";
	if (Mood.getstatus() >= 7 && Mood.getstatus() <= 8) a += "))";
	if (Mood.getstatus() >= 8 && Mood.getstatus() <= 9) a += ")))"; if (Mood.getstatus() >= 8 && Mood.getstatus() <= 9 && getrandnumb(1, 2)) a += ")";  if (Mood.getstatus() >= 8 && Mood.getstatus() <= 9 && getrandnumb(1, 3)) a += ")";
	//точка
	if (Mood.getstatus() <= 4.4 && Mood.getcrazy() > 0 && getrandnumb(1, 2) == 1) a += ".";
	//скобочка (
	if (Mood.getstatus() <= 4.5 && Mood.getstatus() >= 3) a += "("; 	if (Mood.getstatus() <= 4.5 && Mood.getstatus() >= 3 && getrandnumb(1, 2) == 1) a += "(";
	if (Mood.getstatus() <= 3.3 && Mood.getstatus() >= 2) a += "(("; if (Mood.getstatus() <= 3.3 && Mood.getstatus() >= 2 && getrandnumb(1, 2) == 1) a += "(";
	if (Mood.getstatus() <= 2.4 && Mood.getstatus() >= 1) a += "((("; if (Mood.getstatus() <= 2.4 && Mood.getstatus() >= 1 && getrandnumb(1, 2) == 1) a += "("; if (Mood.getstatus() <= 2.4 && Mood.getstatus() >= 1 && getrandnumb(1, 3) == 1) a += "(";
	return a;
}

string UniverseAnswer()
{
	//берёт indexes и из того, что там находится, смотрит Атветы, и решает стоит ли формировать тут хоть что-то
	//так же словам, что повторяются больше двух раз даёт контекстный приоритет
	if (indexes.size() <= 3) return "-1"; //еслм в индексах меньше 3х предложений, то пусть идёт юзать формулы

	int minSizeOfSents = 99999; //ищейка минимального размера (по словам) в предложениям

	//получаем вектор где есть все слова - words
	vector <string> words, wordsofsent;
	for (int i = 0; i < indexes.size(); i++)
	{
		wordsofsent = razdel_clear_words(atvet[indexes[i]]);
		if (wordsofsent.size() != 0 && wordsofsent.size() < minSizeOfSents) minSizeOfSents = wordsofsent.size();
		for (int j = 0; j < wordsofsent.size(); j++)
		{
			words.push_back(wordsofsent[j]);
		}
	}
	//убираем повторы
	vector <int> cunter;
	for (int i = 0; i < words.size() - 1; i++)
	{
		cunter.push_back(1);
		for (int j = i + 1; j < words.size(); j++)
		{
			if (words[i] == words[j])
			{
				words.erase(words.begin() + j);
				cunter[i] += 1; //считает количество таких повторов
			}
		}
	}

	//дальше проходят только те, которые больше 2х раз есть
	for (int i = 0; i < words.size(); i++)
	{
		if (words.size() - 1 != i) if (cunter[i] < 3)
		{
			words.erase(words.begin() + i);
			cunter.erase(cunter.begin() + i);
			i--;
		}
	}

	//формировка ответа
	if (words.size() < minSizeOfSents * 0.6) return "-1";
	string res = ""; int helper;
	for (int i = 0; i < words.size(); i++)
	{
		//контекстуальные приоритеты
		helper = isThere(words[i], value_s);
		if (helper != -1) context[helper] = 1;
		else
		{
			addnewword(words[i]);
			context[context.size() - 1] = 1;
		}
		//формировка ответа
		res += words[i] + " ";
	}
	return res;

}
string podbor_of_words(string message, string vaprosik, string atvetik)
{
#pragma region SomethinkBeforePodbor
	vector <string> podbor;
	vector <vector <int>> a, b;
	vector <string> arr1, arr2, arr3, arrhelper;
	a = take_logic_connection(vaprosik, atvetik);
	b = take_logic_connection(message, vaprosik);
	/*
	Тут мы имеем:
	Берём массив с логическими связями
	Он: {	0:: { 0: 2, 1: 2, 2: 2 }
			1:: { 0: 5, 1: 2, 2: 2 }   }
	первые индексы (i) - обозначают номер слова в вопросе
	вторые индексы (j) - обозначают номер слова в ответе
	значения (оценка схожести)


	5- совпало слово ---> должно в ответе брать это слово с message
	2 - совпало по граммар ---> должно найти слово с таким же граммар, по сути ничего не значит. Так везде
	1 - совпало настроение ---> ничего...

	Работа 5ок:
	message Привет, Максим.			нужно здесь такое же отношение к вопросу получается (и оно уже есть)
	vapros Привет, Вадим		{ 0:: { 0: 2, 1: 2, 2: 2}		1:: {0:5, 1:2, 2:2 }  }
	atvet Вадима нету дома

	answeer Максима нету дома
	*/

	arr3 = razdel_clear_words(message);
	if (isThere("ты", arr3) != -1) arr3.insert(arr3.end(), "мне"); //добавляем "мне", на "ты"

	//вернуть атвет без изменений в случаях
	if (arr3.size() == 1 && isW(message) == 0) return atvetik; //1) первое исключение - одно слово (notW)
	if (razdel_clear_words(atvetik).size() == 1) return atvetik; //6) если в ответе одно слово
	if (IsP_IndexesAtvets() == 1) if (howMorePwords(atvetik) > 0.24) return atvetik; //3) если обычно отвечают наречиями, и наш ответ это тоже, то не меняем меседж
	if (howMorePwords(atvetik) > 0.3) return atvetik; //2) приоритеты составляют 30% от всего Атвета.
	if (isCommonMainWords(message, atvetik) == 1) return atvetik; //4) если в атвете присутствуют существительные из message
	if (isThereMainWord(atvetik) == 0) return atvetik;// 5) если ключевого не будет в атвете
	if (isContextCommon(message, atvetik)) return atvetik; // 7) есои сработает контекстная схожесть

	//раздел вопроса и ответа на слова ПО КЛИРУ
	arr1 = razdel_clear_words(vaprosik);
	arr2 = razdel_3(atvetik);
	for (int i = 0; i < arr2.size(); i++)
	{
		arr2[i] = clearWord(arr2[i]);
		if (arr2[i] == "") { arr2.erase(arr2.begin() + i); i--; }
		else podbor.push_back("");
		if (arr2[i].find(',') != -1)
		{
			podbor.push_back(",");
			arr2.insert(arr2.begin() + i, ",");
			i++;
		}
	}

	//уточнение подбора
	bool mestoimen = 0;
	//есть ли там местоимения ВЕЗДЕ
	if (grammaformular(vaprosik).find("9") != -1 && grammaformular(atvetik).find("9") != -1)
		if (grammaformular(message).find("9") != -1 || message == "")  mestoimen = 1;
	string helper, helper2 = UniverseAnswer();
	//сохранение предлогов, союзов, !местоимений
	vector <string> grammar_list;
	for (int j = 0; j < arr2.size(); j++)
	{
		helper = WhatIsWord2(arr2[j]);
		grammar_list.push_back(helper);
		if (helper.find("7") != -1 || helper.find("8") != -1 || helper.find("-1") != -1) podbor[j] = arr2[j]; //сохраняем все союзы и предлоги
		else if (mestoimen == 1 && helper.find("9") != -1) podbor[j] = arr2[j]; //если местоимения не просто так там, то сохраним их
		else if (helper2.find(arr2[j]) != -1) podbor[j] = arr2[j]; //+сохранить слова входящие в Universe
	}
#pragma endregion 

	/* Группы окончаний:
	-1. something (не определило) или - междометия
	0. смех

	1. прилагательные
	2. причастие
	3. глагол
	4. существительное
	5. наречие
	6. числительное
	7. союз
	8. предлог
	9. местоимение
	*/


	///вставка аналогичных слов (берет слова из полученного сообщения) - видимо это тематизатор :)
	for (int j = 0; j < arr2.size(); j++)
	{
		//поиск и вставка аналогичных слов связанных логикой
		for (int i = 0; i < a.size(); i++) if (j < a[i].size()) if (a[i][j] == 5) //если хоть одно слово совпало на 100% 
			for (int k = 0; k < b.size(); k++) if (b[k][i] != 0) podbor[j] = arr3[k]; //взять аналогичное слово из message
	}
	if (howmoreDusto(podbor) == 0) return format(answeeer(podbor)); //выход

	/*
	//сократитель
	for (int i = 0; i < podbor.size()-1; i++)
	{
		while (podbor[i] == "" && podbor[i + 1] == "" && WhatIsWord2(arr2[i]).find("4") != -1 && WhatIsWord2(arr2[i + 1]).find("4") != -1)
		{
			podbor.erase(podbor.begin() + i + 1);
			arr2.erase(arr2.begin() + i + 1);
		}
	}
	*/
	//newpodbor1: есть пока такие варианты: брать слова из общей базы values_s, 
//newpodbor2: или пробовать делать вордбейз из контекстной базы... наверное с самого полученного предложения?...
// если первый, то контекст это умножитель. если второй, то контекст это двойной умножитель, раз при совпадении с самой базой, второй (ЕСЛИ) при совпадении с контекстом предлагаемых слов 
#pragma region newpodbor1
	//newpodbor подбор слов по рейтингу слов для каждого места
	int num = -1; double temp = -1; int wordik = -1; bool isContextKiller;
	vector <int> index_list = getindexes(arr2);
	//+grammar_list 
	vector <string> context_list = getcontextDeep(message); //тут собран контекст полученного предложения  
	coutarr(context_list);

	/*
	//закинуть в контекст лист контекст самых повторяемых слов в атветах и их самих
	vector <string> wordofsentence = {};
	for (int i = 0; i < indexes.size(); i++)
		wordofsentence = CombineVectors(wordofsentence, razdel_clear_words(atvet[indexes[i]]));
	wordofsentence = getoftenwords(wordofsentence);
	for (int i = 0; i < wordofsentence.size(); i++)
		wordofsentence = CombineOrigVectorsString(wordofsentence, getcontextDeep(wordofsentence[i]));
	context_list = CombineOrigVectorsString(context_list, wordofsentence); //+контекст
	*/

	vector <int> words_list = {}; //это список слов которые претендуют на место замены
	vector <double> reiting_list = {}; //это рейтинг тех слов, что претендуют
	for (int i = 0; i < podbor.size(); i++)
	{

		//arr[i] - то же слово в оригинале
		if (podbor[i] == "")
		{
			cout << "\nПОДБИРАЕТСЯ СЛОВО ВМЕСТО: " + arr2[i] << endl;
			words_list.clear(); reiting_list.clear(); //для каждого слова наново начинаем рейтинг
			vector <string> word_context = getcontextDeep(arr2[i]); //тут храним контекст слова (НА ДАННЫЙ МОМЕНТ ОРИГИНАЛЬНОГО)

			coutarr(word_context);
			isContextKiller = (sentences_s[index_list[i]].size() > 115 || isThere(arr2[i], contextkillers) != -1);

			if (isContextKiller//контекстные киллеры это конст
				//|| isThereSim(arr2[i], context_list) != -1 //если такое слово есть в контексте
				|| getoftenwords(CombineVectors(context_list, word_context)).size() >= 2) //если их контекст соприкосается
			{
				podbor[i] = arr2[i]; //если слово которое находится там подходит по контексту, то оставляем его
				if (!isContextKiller) context_list = makeset_string(CombineVectors(context_list, word_context));
				continue;
			}


#pragma region wordlist
			//формируем вордлист
			vector <int> indexes_of_context = getindexes(context_list);
			for (int j = 0; j < context_list.size(); j++)
			{
				if (indexes_of_context[j] != -1) if (Mood.obscene == 0) if (obscene_s[indexes_of_context[j]] == 1) continue; //первая проверка на матность (если муд не матерится) => (проводить проверку)
				if (WhatIsWord2(context_list[j])[0] == grammar_list[i][0]) //совпадение по первому грам-члену
					num = isThere(context_list[j], value_s);
				if (num != -1) words_list.push_back(num); //добавить индекс в валюсах
			}
			//в вордлист пихаем вафтеры
			for (int k = 0; k < podbor.size(); k++)
				if (podbor[i] == "")
					if (index_list[k] != -1)
					{
						words_list = CombineVectors(words_list, getindexes(wordsafter_s[index_list[k]]));
						words_list = CombineVectors(words_list, getindexes(wordsbefore_s[index_list[k]]));
					}


			//в вордлист пихаем мбокс
			for (int l = 0; l < modulbox.size(); l++)
				if (WhatIsWord2(modulbox[l])[0] == grammar_list[i][0]) {
					num = isThere(modulbox[l], value_s);
					if (num != -1) words_list.push_back(num); //добавить индекс в валюсах
				}
			words_list = makeset(words_list); //уберём повторы

			for (int l = 0; l < words_list.size(); l++) if (words_list[l] == -1) { words_list.erase(words_list.begin() + l); --l; } //убрать -1 слова
			for (int l = 0; l < words_list.size(); l++) reiting_list.push_back(1); //добавить рейтинговую единицу
			/* мы смотрим по месейджу, если слово и совпало, то это офигенно
			//убираем из поиска arr2[i]
			num = isThere(arr2[i],value_s);
			if (num != -1) num = isThereInt(num, words_list);
			if (num != -1) words_list.erase(words_list.begin() + num);
			*/
#pragma endregion

			//умножители
			for (int j = 0; j < words_list.size(); j++)
			{
				// values_s[words_list[j]]

				//sfreq - если слово не может быть дважды, то мы его пропускаем
				if (sfreq_s[words_list[j]] < 0.4 && isThereSim(value_s[words_list[j]], podbor) != -1) continue;

				//fender fbeginner
				if (i == 0)
					if (f_beginner_s[words_list[j]] > 0.4) reiting_list[j] *= 1.5;
					else if (i == podbor.size() - 1)
						if (f_ender_s[words_list[j]] > 0.4) reiting_list[j] *= 1.5;

				//words near
				if (i != 0)
				{
					num = isThereSim(value_s[words_list[j]], wordsbefore_s[words_list[j]]);
					if (num != -1) //если такое слово найдется в словах ДО
						reiting_list[j] *= (2.2 + words_d_before_s[words_list[j]][num]);
				}

				if (i != podbor.size() - 1)
				{
					num = isThereSim(value_s[words_list[j]], wordsafter_s[words_list[j]]);
					if (num != -1) //если такое слово найдется в словах ДО
						reiting_list[j] *= (2.2 + words_d_after_s[words_list[j]][num]);
				}


				//context
				word_context = getcontextDeep(value_s[words_list[j]]);
				num = getoftenwords(CombineVectors(context_list, word_context)).size();
				if (num != 0) reiting_list[j] *= 3 * (1.5 * num); //совпадение по контексту

				//context/2
				if (context[j] == 1) reiting_list[j] *= 2.25;

				//status
				num = myabs(Mood.getstatus() - status_es[words_list[j]]);
				if (num <= 1) reiting_list[j] *= 1.75;
				else if (num <= 2) reiting_list[j] *= 1.6;
				else if (num <= 3) reiting_list[j] *= 1.5;
				else if (num <= 4) reiting_list[j] *= 1.25;

				//crazy
				num = myabs(Mood.getcrazy() - crazy_s[words_list[j]]);
				if (num <= 1) reiting_list[j] *= 1.3;

				//occurence
				reiting_list[j] *= (-myabs(1 / (occurrence_s[words_list[j]] / 100 + 1)) + 2);

				//grammar
				num = howCommonWords(grammar_list[i], grammar_s[words_list[j]]); //насколько совпадает грамматика
				if (num > 0.9) reiting_list[j] *= 2; //полное совпадение
				else if (num > 0.45) reiting_list[j] *= 1.5; //косвенное

				//modulbox
				if (isThereSim(value_s[words_list[j]], modulbox) != -1) reiting_list[j] *= 10;
			}

			//top10
			temp; //using
			if (reiting_list.size() > 1)
				for (int a = 0; a < reiting_list.size() - 0; a++)
				{
					for (int j = 0; j < reiting_list.size() - a - 1; j++)
					{
						if (reiting_list[j] < reiting_list[j + 1])
						{
							//swap
							temp = reiting_list[j];
							reiting_list[j] = reiting_list[j + 1];
							reiting_list[j + 1] = temp;
							//swap2
							temp = words_list[j];
							words_list[j] = words_list[j + 1];
							words_list[j + 1] = temp;
						}
					}
				}

			//берём топ 10 (ставим слово)
			if (words_list.size() > 10)
			{
				words_list.erase(words_list.begin() + 10, words_list.end());
				reiting_list.erase(reiting_list.begin() + 10, reiting_list.end());
				podbor[i] = value_s[getrandelemTOP10(words_list, reiting_list)];
			}
			else
				podbor[i] = getrandnumb(1, 4) == 1 ? value_s[getrandnumb(0, words_list.size() - 1)] : value_s[words_list[0]];

			/*
			//вывод
			cout << endl;
			for (int k = 0; k < words_list.size(); k++)
				cout << k << ") " << value_s[words_list[k]] << ": " << reiting_list[k] << "\n";
			*/
			words_list.clear(); reiting_list.clear();
			cout << "\nПОДОБРАНО СЛОВО: " + podbor[i] << endl;
			context_list = makeset_string(CombineVectors(context_list, getcontextDeep(podbor[i])));
		}
	}
	for (int i = 0; i < context_list.size(); i++)
	{
		num = isThere(context_list[i], value_s);
		if (num != -1)context[num] = 1;
	}
#pragma endregion	
	if (howmoreDusto(podbor) == 0) return format(answeeer(podbor)); //выход

#pragma region OtherMethodsForPodbor

	int nomka;
	///пробуем подбор по вафтерам...
	for (int i = 0; i < podbor.size(); i++)
	{
		if (podbor[i] == "")
		{ //сначала слева слово руководит процесом, потом слово справа пробует
			if (i - 1 >= 0) //при существовании слова слева
			{
				if (podbor[i - 1] != "") //если это слово определено
				{
					num = isThere(arr2[i - 1], value_s); //проверяем наличие слова в базе
					if (num != -1) //если мы имеем инфу на счёт него
					{
						for (int j = 0; j < wordsafter_s[num].size(); j++) //перебрать все возможные слова на эту роль
						{
							if (howsimilar_words(arr2[i], wordsafter_s[num][j], 1) >= 1) //если кандидат "подошёл" хоть немного
							{
								nomka = isThere(wordsafter_s[num][j], value_s);
								if (nomka != -1)
								{
									if (context[nomka] == 1) podbor[i] = wordsafter_s[num][j]; //замена если слово в контексте
									else if (getrandnumb(1, 2) == 1) podbor[i] = wordsafter_s[num][j];
								}
								else if (getrandnumb(1, 2) == 1) podbor[i] = wordsafter_s[num][j]; //замена в половине случаев
							}
						}
					}
				}

			}
			if (i + 1 < podbor.size()) //при существовании слова справа
			{
				if (podbor[i + 1] != "") //если это слово определено
				{
					num = isThere(arr2[i + 1], value_s); //проверяем наличие слова в базе
					if (num != -1) //если мы имеем инфу на счёт него
					{
						for (int j = 0; j < wordsbefore_s[num].size(); j++) //перебрать все возможные слова на эту роль
						{
							if (howsimilar_words(arr2[i], wordsbefore_s[num][j], 1) >= 1) //если кандидат "подошёл" хоть немного
							{
								nomka = isThere(wordsbefore_s[num][j], value_s);
								if (nomka != -1)
								{
									if (context[nomka] == 1) podbor[i] = wordsbefore_s[num][j]; //замена если слово в контексте
									else if (getrandnumb(1, 2) == 1) podbor[i] = wordsbefore_s[num][j];
								}
								else if (getrandnumb(1, 2) == 1) podbor[i] = wordsbefore_s[num][j]; //замена в половине случаев
							}
						}
					}
				}
			}
		}
	}

	if (howmoreDusto(podbor) == 0) return format(answeeer(podbor)); //выход

	///Донор

	string spisok_pokupok = "";
	//make_spisok_pokupok (берём первые цифры от грамматики)
	for (int i = 0; i < podbor.size(); i++)
	{
		if (podbor[i] == "")
		{
			helper = WhatIsWord2(arr2[i]);
			if (helper[0] != '-') spisok_pokupok += helper[0];
		}
	}
	spisok_pokupok = A1format(spisok_pokupok); //кодировка

	vector <double> resOfFinding; vector <string> SENTENCEforResOfFinding;
	//поиск предложения-донора, среди предложений, где упомянались существительные из message
	for (int i = 0; i < arr3.size(); i++) //по каждому внутреннему сентенсу
	{
		num = isThere(arr3[i], value_s); //проверяем есть ли это слово в базе
		if (arr3[i] == "ты") num = isThere("я", value_s); //добавил реакт на "ты"
		if (num != -1) //если да, то
		{
			if (grammar_s[num][0] == '4') //если это существительное
			{
				for (int j = 0; j < sentences_s[num].size(); j++)
				{
					//sentences_s[num][j];//предложения по существительным
					resOfFinding.push_back(howSOVPALO_A1(spisok_pokupok, gramFormularA1(razdel_clear_words(sentences_s[num][j])))); //запишем насколько нас удовлетворило
					SENTENCEforResOfFinding.push_back(sentences_s[num][j]); //запишем предложение 
					if (resOfFinding[resOfFinding.size() - 1] == 1) break; //если идеально подходит, то дальше и не ищем
				}
			}
		}
	}

	int maxi = 0;
	//берём максимально подходящее предложение-донор (его индекс)
	if (resOfFinding.size() > 1)
	{
		for (int i = 1; i < resOfFinding.size(); i++)
		{
			if (resOfFinding[i] > resOfFinding[maxi]) maxi = i;
		}
	}

	//ставим донорские слова
	if (SENTENCEforResOfFinding.size() > 0)
	{
		vector <string> helper = razdel_clear_words(SENTENCEforResOfFinding[maxi]); //разделяем на слова предложение-донор
		vector <string> helpergram; //тут будут его граммары
		for (int i = 0; i < helper.size(); i++)
		{
			helpergram.push_back(WhatIsWord2(helper[i])); //создаём хелперграм
		}
		string finder;
		//подбор словечек
		for (int i = 0; i < podbor.size(); i++)
		{
			if (podbor[i] == "")
			{
				finder = WhatIsWord2(podbor[i]);
				for (int j = 0; j < helper.size(); j++)
				{
					if (helpergram[j][0] == finder[0])
					{
						podbor[i] = helper[j];
						helper.erase(helper.begin() + j);
						helpergram.erase(helpergram.begin() + j);
						j--;
					}
				}
			}
		}
	}
	if (howmoreDusto(podbor) == 0) return format(answeeer(podbor)); //выход

	///Пробуем снова подставить wafter и wbefore
	for (int i = 0; i < podbor.size(); i++)
	{
		if (podbor[i] == "")
		{ //сначала слева слово руководит процесом, потом слово справа пробует
			if (i - 1 >= 0) //при существовании слова слева
			{
				if (podbor[i - 1] != "") //если это слово определено
				{
					num = isThere(arr2[i - 1], value_s); //проверяем наличие слова в базе
					if (num != -1) //если мы имеем инфу на счёт него
					{
						for (int j = 0; j < wordsafter_s[num].size(); j++) //перебрать все возможные слова на эту роль
						{
							if (howsimilar_words(arr2[i], wordsafter_s[num][j], 1) >= 1) //если кандидат "подошёл" хоть немного
							{
								nomka = isThere(wordsafter_s[num][j], value_s);
								if (nomka != -1)
								{
									if (context[nomka] == 1) podbor[i] = wordsafter_s[num][j]; //замена если слово в контексте
									else if (getrandnumb(1, 2) == 1) podbor[i] = wordsafter_s[num][j];
								}
								else if (getrandnumb(1, 2) == 1) podbor[i] = wordsafter_s[num][j]; //замена в половине случаев
							}
						}
					}
				}

			}
			if (i + 1 < podbor.size()) //при существовании слова справа
			{
				if (podbor[i + 1] != "") //если это слово определено
				{
					num = isThere(arr2[i + 1], value_s); //проверяем наличие слова в базе
					if (num != -1) //если мы имеем инфу на счёт него
					{
						for (int j = 0; j < wordsbefore_s[num].size(); j++) //перебрать все возможные слова на эту роль
						{
							if (howsimilar_words(arr2[i], wordsbefore_s[num][j], 1) >= 1) //если кандидат "подошёл" хоть немного
							{
								nomka = isThere(wordsbefore_s[num][j], value_s);
								if (nomka != -1)
								{
									if (context[nomka] == 1) podbor[i] = wordsbefore_s[num][j]; //замена если слово в контексте
									else if (getrandnumb(1, 2) == 1) podbor[i] = wordsbefore_s[num][j];
								}
								else if (getrandnumb(1, 2) == 1) podbor[i] = wordsbefore_s[num][j]; //замена в половине случаев
							}
						}
					}
				}
			}
		}
	}
	if (howmoreDusto(podbor) == 0) return format(answeeer(podbor)); //выход

	///Донор 2 (пробуем теперь найти ответа в частоупотребляемых ответах на это)

	spisok_pokupok = "";
	//make_spisok_pokupok (берём первые цифры от грамматики)
	for (int i = 0; i < podbor.size(); i++)
	{
		if (podbor[i] == "")
		{
			helper = WhatIsWord2(arr2[i]);
			if (helper[0] != '-') spisok_pokupok += helper[0];
		}
	}
	spisok_pokupok = A1format(spisok_pokupok); //кодировка

	resOfFinding.clear(); SENTENCEforResOfFinding.clear();
	//поиск предложения-донора, среди предложений, что стали ответом в индексах
	for (int i = 0; i < indexes.size(); i++) //по каждому атвету
	{
		//razdel_clear_words(atvet[indexes[i]]
		resOfFinding.push_back(howSOVPALO_A1(spisok_pokupok, gramFormularA1(razdel_clear_words(atvet[indexes[i]])))); //запишем насколько нас удовлетворило
		SENTENCEforResOfFinding.push_back(atvet[indexes[i]]); //запишем предложение 
		if (resOfFinding[resOfFinding.size() - 1] == 1) break; //если идеально подходит, то дальше и не ищем
	}

	maxi = 0;
	//берём максимально подходящее предложение-донор (его индекс)
	if (resOfFinding.size() > 1)
	{
		for (int i = 1; i < resOfFinding.size(); i++)
		{
			if (resOfFinding[i] > resOfFinding[maxi]) maxi = i;
		}
	}

	//ставим донорские слова
	if (SENTENCEforResOfFinding.size() > 0)
	{
		vector <string> helper = razdel_clear_words(SENTENCEforResOfFinding[maxi]); //разделяем на слова предложение-донор
		vector <string> helpergram; //тут будут его граммары
		for (int i = 0; i < helper.size(); i++)
		{
			helpergram.push_back(WhatIsWord2(helper[i])); //создаём хелперграм
		}
		string finder;
		//подбор словечек
		for (int i = 0; i < podbor.size(); i++)
		{
			if (podbor[i] == "")
			{
				finder = WhatIsWord2(podbor[i]);
				for (int j = 0; j < helper.size(); j++)
				{
					if (helpergram[j][0] == finder[0])
					{
						podbor[i] = helper[j];
						helper.erase(helper.begin() + j);
						helpergram.erase(helpergram.begin() + j);
						j--;
					}
				}
			}
		}
	}
	if (howmoreDusto(podbor) == 0) return format(answeeer(podbor)); //выход

	///Попытка №3 для вафтеров
	for (int i = 0; i < podbor.size(); i++)
	{
		if (podbor[i] == "")
		{ //сначала слева слово руководит процесом, потом слово справа пробует
			if (i - 1 >= 0) //при существовании слова слева
			{
				if (podbor[i - 1] != "") //если это слово определено
				{
					num = isThere(arr2[i - 1], value_s); //проверяем наличие слова в базе
					if (num != -1) //если мы имеем инфу на счёт него
					{
						for (int j = 0; j < wordsafter_s[num].size(); j++) //перебрать все возможные слова на эту роль
						{
							if (howsimilar_words(arr2[i], wordsafter_s[num][j], 1) >= 1 || howCommonWords(arr2[i], wordsafter_s[num][j]) >= 0.4) //если кандидат "подошёл" хоть немного
							{
								nomka = isThere(wordsafter_s[num][j], value_s);
								if (nomka != -1)
								{
									if (context[nomka] == 1) podbor[i] = wordsafter_s[num][j]; //замена если слово в контексте
									else if (getrandnumb(1, 2) == 1) podbor[i] = wordsafter_s[num][j];
								}
								else if (getrandnumb(1, 2) == 1) podbor[i] = wordsafter_s[num][j]; //замена в половине случаев
							}
						}
					}
				}

			}
			if (i + 1 < podbor.size()) //при существовании слова справа
			{
				if (podbor[i + 1] != "") //если это слово определено
				{
					num = isThere(arr2[i + 1], value_s); //проверяем наличие слова в базе
					if (num != -1) //если мы имеем инфу на счёт него
					{
						for (int j = 0; j < wordsbefore_s[num].size(); j++) //перебрать все возможные слова на эту роль
						{
							if (howsimilar_words(arr2[i], wordsbefore_s[num][j], 1) >= 1 || howCommonWords(arr2[i], wordsbefore_s[num][j]) >= 0.4) //если кандидат "подошёл" хоть немного
							{
								nomka = isThere(wordsbefore_s[num][j], value_s);
								if (nomka != -1)
								{
									if (context[nomka] == 1) podbor[i] = wordsbefore_s[num][j]; //замена если слово в контексте
									else if (getrandnumb(1, 2) == 1) podbor[i] = wordsbefore_s[num][j];
								}
								else if (getrandnumb(1, 2) == 1) podbor[i] = wordsbefore_s[num][j]; //замена в половине случаев
							}
						}
					}
				}
			}
		}
	}
	if (howmoreDusto(podbor) == 0) return format(answeeer(podbor)); //выход

	///Донор 3 (поиск(шопинг) по всем предложениям, где когда-то встречались уже подобранные слова.)

	spisok_pokupok = "";
	//make_spisok_pokupok (берём первые цифры от грамматики)
	for (int i = 0; i < podbor.size(); i++)
	{
		if (podbor[i] == "")
		{
			helper = WhatIsWord2(arr2[i]);
			if (helper[0] != '-') spisok_pokupok += helper[0];
		}
	}
	spisok_pokupok = A1format(spisok_pokupok); //кодировка

	resOfFinding.clear(); SENTENCEforResOfFinding.clear();
	//поиск предложения-донора, среди предложений, где упомянались существительные из message
	for (int i = 0; i < podbor.size(); i++) //по каждому внутреннему сентенсу
	{
		if (podbor[i] != "")
		{
			num = isThere(podbor[i], value_s); //проверяем есть ли это слово в базе
			if (arr3[i] == "ты") num = isThere("я", value_s); //добавил реакт на "ты"
			if (num != -1) //если да, то
			{
				for (int j = 0; j < sentences_s[num].size(); j++)
				{
					//sentences_s[num][j];//предложения по существительным
					resOfFinding.push_back(howSOVPALO_A1(spisok_pokupok, gramFormularA1(razdel_clear_words(sentences_s[num][j])))); //запишем насколько нас удовлетворило
					SENTENCEforResOfFinding.push_back(sentences_s[num][j]); //запишем предложение 
					if (resOfFinding[resOfFinding.size() - 1] == 1) break; //если идеально подходит, то дальше и не ищем
				}
			}
		}
	}

	maxi = 0;
	//берём максимально подходящее предложение-донор (его индекс)
	if (resOfFinding.size() > 1)
	{
		for (int i = 1; i < resOfFinding.size(); i++)
		{
			if (resOfFinding[i] > resOfFinding[maxi]) maxi = i;
		}
	}

	//ставим донорские слова
	if (SENTENCEforResOfFinding.size() > 0)
	{
		vector <string> helper = razdel_clear_words(SENTENCEforResOfFinding[maxi]); //разделяем на слова предложение-донор
		vector <string> helpergram; //тут будут его граммары
		for (int i = 0; i < helper.size(); i++)
		{
			helpergram.push_back(WhatIsWord2(helper[i])); //создаём хелперграм
		}
		string finder;
		//подбор словечек
		for (int i = 0; i < podbor.size(); i++)
		{
			if (podbor[i] == "")
			{
				finder = WhatIsWord2(podbor[i]);
				for (int j = 0; j < helper.size(); j++)
				{
					if (helpergram[j][0] == finder[0])
					{
						podbor[i] = helper[j];
						helper.erase(helper.begin() + j);
						helpergram.erase(helpergram.begin() + j);
						j--;
					}
				}
			}
		}
	}

	if (howmoreDusto(podbor) == 0) return format(answeeer(podbor)); //выход

	//вывод
	//for (int j = 0; j < arr2.size(); j++) cout << "\'" << podbor[j] << "\' ";

	///НЕ СЮДА ПОКАЧТО

	//формирует ответ
	string grammarofword;
	for (int j = 0; j < arr2.size(); j++)
	{
		if (podbor[j] == "")//если слово уже не подобрано
		{
			grammarofword = WhatIsWord2(arr2[j]);
			int daluu = 1; vector <int> indexess;

			if (grammarofword.find("3") != -1 || grammarofword.find("4") != -1)
			{
				//проверка на грамматику
				for (int i = 0; i < value_s.size(); i++)
				{
					if (grammarofword == grammar_s[i] && grammarofword[0] == grammar_s[i][0]) indexess.push_back(i);
				}
				cout << "\n SIZE: " << indexess.size() << endl;
				if (indexess.size() > 20)
					//на приоритетность
					for (int i = 0; i < indexess.size(); i++)
					{
						if (context[indexess[i]] == 0) {
							indexess.erase(indexess.begin() + i);
							i--;
						}
					}
				cout << "\n SIZE: " << indexess.size() << endl;
				if (indexess.size() > 20)
					//на настроение
					for (int i = 0; i < indexess.size(); i++)
					{
						if (abs(status_es[indexess[i]] - Mood.getstatus()) > 2.5
							||
							abs(crazy_s[indexess[i]] - Mood.getcrazy()) > 1.5) {
							indexess.erase(indexess.begin() + i); i--;
						}//удаляем то, что не подошло по настроению
					}
				cout << "\n SIZE: " << indexess.size() << endl;

				int temp = -1;
				//wordsafter
				if (j != 0) temp = isThere(arr2[j - 1], value_s);
				if (indexess.size() > 20)
					if (temp != -1)
					{
						for (int i = 0; i < indexess.size(); i++)
						{
							if (isThere(value_s[indexess[i]], wordsafter_s[temp]) == -1 && getrandnumb(1, 2) == 1) { indexess.erase(indexess.begin() + i); i--; }
						}
					}
				cout << "\n SIZE: " << indexess.size() << endl;

				//убрать матюки из предложки
				if (Mood.obscene == 0)
					for (int i = 0; i < indexess.size(); i++)
					{
						temp = isThere(value_s[indexess[i]], value_s);
						if (obscene_s[temp] == 1) { indexess.erase(indexess.begin() + i); i--; }
					}

				/*vector <double> occurrence_for_indexess;
				if (indexess.size() > 10)
				{
					for (int i = 0; i < indexess.size(); i++)
					{
						temp = isThere(value_s[indexess[i]], value_s);
						if (temp != -1) occurrence_for_indexess.push_back(occurrence_s[temp]);
						else occurrence_for_indexess.push_back(1);
					}
				}*/

				/*
				value:аккорды~ obscene:0~ f_beginner:0.000425592~ f_ender:0.000425592~ occurrence:6~ sfreq:0.225463~ wordsafter:себя,что,подбирал,не~ words_d_after:0.25,0.25,0.25,0.25~ wordsbefore:и,на,единственные,фразу,только~ words_d_before:0.2,0.2,0.2,0.2,0.2~
				*/
				vector <string> indexesstring;
				for (int i = 0; i < indexess.size(); i++)
				{
					indexesstring.push_back(to_string(indexess[i]));
				}
				//торжественное назначение слова
				if (indexess.size() == 0) podbor[j] = arr2[j];
				//else if (occurrence_for_indexess.size() != 0) podbor[j] = value_s[stoi(getrandelem(indexessstring, occurrence_for_indexess))];
				else podbor[j] = value_s[indexess[getrandnumb(0, indexess.size() - 1)]];
			}
			else podbor[j] = arr2[j];
		}
	}

	//вывод результатов
	for (int j = 0; j < arr2.size(); j++) cout << "\'" << podbor[j] << "\' ";
	return format(answeeer(podbor));
#pragma endregion
}
vector <string> WhatIsWord2InSentence(string message)
{
	/* Группы окончаний:
	 -1. something (не определило)
	 0. смех

	 1. прилагательные
	 2. причастие
	 3. глагол
	 4. существительное
	 5. наречие
	 6. числительное
	 7. союз
	 8. предлог
	 9. местоимение

	 ЧЛЕНЫ ПРЕДЛОЖЕНИЯ:
	 1. подлежащее
	 2. сказуемое
	 3. дополнение
	 4. определение
	 5. обстоятельства
	 6. неопределённая залупа
	 7. союзы
	 */

	message = "Ой, я тебе случайно отправил, пх";
	message = "Как та песня называлась, что мы репетировали?";
	vector <string> words = razdel_3(message);
	vector <string> role;
	int num;
	for (int i = 0; i < words.size(); i++)
	{
		role.push_back(""); //создание слота
		num = isThere(clearWord(words[i]), value_s); //номерок в паралельных списках
		if (num != -1) //если это слово вообще есть в граммаре
		{
			role[i] = grammar_s[num][0];
		}
		else
		{
			role[i] = WhatIsWord2(words[i])[0];
		}
	}

	//вывод в консоль
	cout << message << endl;
	for (int i = 0; i < role.size(); i++)
	{
		cout << role[i];
		if (i != role.size() - 1) cout << " - ";
	}

	return { "" };
}

void algoritm_zhuk()
{
	string answeeer = ""; //обьявляется переменная для ответа
	vector <string> helper;  //вспомогательный массивчик типо
	vector <string> arr1, arr2, arr02dop;
	int HEY, DEY;
	double keffosize = 1;
	int howmuchvariants = 10;
	int counter, counter2; //счётчик баллов для понимания сколько уже нашло похожих результатов
	vector <int> maxhelper; //сюда будут записывать все оценки подпредложений в бутерах( а чуть позже отсюда будут взят самый высокий рейтинг-оценка)
	int maxindhelp; //помошник к maxhelper
	string helper2;

	//поиск по вАпросам
	counter = 0; //обновляем кунтер для каждого подпредложения 
	counter2 = 0; //счётчики подобранно-похожих предложений
	for (int zhuk = 0; zhuk < 2; zhuk++) //реализация поиска с случайного места
	{
		int firstvalue = vapros.size() - 1, secondvalue = vapros.size(); //обьявление переменных
		if (zhuk == 0) { firstvalue = getrandnumb(0, (vapros.size() - 1) * 0.45); secondvalue = vapros.size(); } //с случайного места
		if (zhuk == 1) { secondvalue = vapros.size() - firstvalue; firstvalue = 0; } //то что пропустили

		//1) формируем список одинаковых предложений
		for (int j = firstvalue; j < secondvalue; j++) //для каждого "вапроса"
		{
			if (atvet[j] != "")
			{
				//разделение бутера
				arr02dop = razdel_3(vapros[j], '~');
				HEY = 0; //для каждого вопроса НЕУ новый
				for (int k = 0; k < arr02dop.size(); k++)
				{
					//создание массива слов
					arr2 = razdel_clear_words(arr02dop[k]);

					//получаем и оцениваем результаты
					DEY = howsame_sentences(arr1, arr2); //доппеременная для сохранения промежуточных результатов (разовый счётчик)
					if (HEY < DEY) HEY = DEY; //общий счётчик для вопроса
					//если в бутере будет "мэтч" то мы покажем это в кунтере
					if (DEY > arr1.size() * 5 * 0.6) counter++;

					maxhelper.push_back(DEY);//записывает оценку каждого подпредложения в бутерброде
				}
				//запись результата для каждого вопроса
				if (HEY != 0)
				{
					maxindhelp = maxofarrIND(maxhelper);
					arr2 = razdel_clear_words(arr02dop[maxindhelp]);
					//даём приоритеты тем, у кого длина совпадает или похожа
					if (arr1.size() == arr2.size()) keffosize = 3;
					else if (arr1.size() + 1 == arr2.size())  keffosize = 1.5;
					else keffosize = 1;
					//if (isThereSim(vapros[j], modulbox) != -1 || isThereSim(atvet[j], modulbox) != -1) keffosize *= 10; //это не про размер предложения, это про модульбоксик)
					////приоритеты по настроению 
					//	if ((helper[i]))

					//запись
					indexes.push_back(j);
					reiting.push_back(HEY * keffosize);
					indexesBUTitsMAXSIMILAR.push_back(maxindhelp); //а в j вапросе какой нибудь q обозначит какой конкретно подпредложение максимально похоже
					if (counter >= howmuchvariants) break;
				}
				maxhelper.clear(); //очищаем за ненадобностью (тут ибо так надо(чтобы нулевые тоже чистило))
			}
		}
		/*				||				*/
						//2.1) добрать ешё слов по параметрам с меньшей важностью (похожих)
		if (counter < howmuchvariants)
		{
			//cout << "\n\nНе поверишь...\n" << counter << endl;
			counter2 = howmuchvariants - counter; //save
			//формируем список похожих предложений
			for (int j = firstvalue; j < secondvalue; j++) //для каждого "вапроса"
			{
				if (atvet[j] != "")
				{
					//разделение бутера
					arr02dop = razdel_3(vapros[j], '~');
					HEY = 0; //обнуление для каждого вопроса
					for (int k = 0; k < arr02dop.size(); k++)
					{
						//создание массива слов
						arr2 = razdel_clear_words(arr02dop[k]);

						//получаем и оцениваем результаты
						DEY = howsimilar_sentences(arr1, arr2); //доппеременная для сохранения промежуточных результатов (разовый счётчик)
						if (HEY < DEY) HEY = DEY; //общий счётчик для вопроса
						if (DEY > arr1.size() * 3 * 0.6) counter++;

						maxhelper.push_back(DEY);//записывает оценку каждого подпредложения в бутерброде
					}
					//запись результатов
					if (HEY != 0) //если не ноль, и если мы уже не записали это предложение типо
					{
						maxindhelp = maxofarrIND(maxhelper);
						arr2 = razdel_clear_words(arr02dop[maxindhelp]);
						//даём приоритеты тем, у кого длина совпадает или похожа
						if (arr1.size() == arr2.size()) keffosize = 3;
						else if (arr1.size() + 1 == arr2.size())  keffosize = 1.5;
						else keffosize = 1;
						//if (isThereSim(vapros[j], modulbox) != -1 || isThereSim(atvet[j], modulbox) != -1) keffosize *= 10; //это не про размер предложения, это про модульбоксик)
						int wher = isThereInt(j, indexes);//вспомогательная переменная, которая нужна при записи результатов
						if (wher == -1)
						{
							indexes.push_back(j);
							reiting.push_back(HEY * keffosize);
							//cout << counter;
							indexesBUTitsMAXSIMILAR.push_back(maxindhelp); //а в j вапросе какой нибудь q обозначит какой конкретно подпредложение максимально похоже
							if (counter >= howmuchvariants) break;
						}
						else if (wher != -1) if (reiting[wher] < HEY * keffosize) //или если рейтинг выше нашло
						{
							reiting[wher] = HEY * keffosize; //по сути просто перезапись
							indexesBUTitsMAXSIMILAR[wher] = maxindhelp;
						}
					}
					maxhelper.clear(); //очищаем за ненадобностью
				}
			}
		}
		//2.2) проверяем симиларом по тому, что уже нашло(для нахождения самого похожего)
		else
		{
			maxhelper.clear();
			//cout << "\n\nНе поверишь...\n" << counter << endl;
			counter2 = howmuchvariants - counter; //save
			//формируем список похожих предложений
			for (int j = 0; j < indexes.size(); j++) //для каждого "вапроса" В ИНДЕКСАХ
			{
				if (atvet[indexes[j]] != "")
				{
					//разделение БУТЕРБРОДА
					arr02dop = razdel_3(vapros[indexes[j]], '~');
					HEY = 0; //обнуление для каждого вопроса
					for (int k = 0; k < arr02dop.size(); k++)
					{
						//создание массива слов
						arr2 = razdel_clear_words(arr02dop[k]);

						//получаем и оцениваем результаты
						DEY = howsimilar_sentences(arr1, arr2); //доппеременная для сохранения промежуточных результатов (разовый счётчик)
						if (HEY < DEY) HEY = DEY; //общий счётчик для вопроса
						if (DEY > arr1.size() * 3 * 0.6) counter++;

						maxhelper.push_back(DEY);//записывает оценку каждого подпредложения в бутерброде
					}
					//запись результатов
					if (HEY != 0) //если не ноль, и если мы уже не записали это предложение типо
					{
						maxindhelp = maxofarrIND(maxhelper);
						arr2 = razdel_clear_words(arr02dop[maxindhelp]);
						//даём приоритеты тем, у кого длина совпадает или похожа
						if (arr1.size() == arr2.size()) keffosize = 3;
						else if (arr1.size() + 1 == arr2.size())  keffosize = 1.5;
						else keffosize = 1;
						//if (isThereSim(vapros[j], modulbox) != -1 || isThereSim(atvet[j], modulbox) != -1) keffosize *= 10; //это не про размер предложения, это про модульбоксик)

						int wher = isThereInt(j, indexes);//вспомогательная переменная, которая нужна при записи результатов

						if (wher != -1) if (reiting[wher] < HEY * keffosize) //или если рейтинг выше нашло
						{
							reiting[wher] = HEY * keffosize; //по сути просто перезапись
							indexesBUTitsMAXSIMILAR[wher] = maxindhelp;
						}
					}
					maxhelper.clear(); //очищаем за ненадобностью
				}
			}
		}

		//if (counter >= howmuchvariants) break; //если 10 уже есть, то незачем идти на второй круг
	}

}

DWORD WINAPI thread3(LPVOID); //ждёт 5-10 сек

/// <summary>
/// 
/// </summary>
/// <param name="message"></param>
/// <param name="talkative">
/// <para>talkative: 0 - обычный 3-4 сообщений максимум (тут с шансом 15% он добавит ещё одну фразу без разделителя)</para>
/// <para>talkative: 1 - короткий 1 - 2 </para>
/// <para>talkative : 2 - длинные сообщения с разделителем(без ограничений)</para>
/// </param>
/// <param name="betterfind"></param>
/// <param name="IsStartDialog"></param>
/// <returns></returns>
string MakeAnswerTo(string message, int talkative = 0, int betterfind = -1, bool IsStartDialog = 0)
{
	if (is01(message))return "Очень смешно.";
	if (Mood.getstatus() <= 2.9 && getrandnumb(1, 3) != 1) return getrandelem({ "мг.", "пон" ,"ясн", "." }, { 14,6,6,4 }); //для слабого настроя
	vector <string> wordsiii = razdel_clear_words(message);
	for (int i = 0; i < banwords.size(); i++) for (int j = 0; j < wordsiii.size(); j++) if (wordsiii[j] == banwords[i]) return "~Мне запрещено обсуждать - " + banwords[i] + " ~"; //чтобы не наговорило глупостей

	string answeeer = ""; //обьявляется переменная для ответа
	vector <string> helper;  //вспомогательный массивчик типо
	vector <string> arr1, arr2, arr02dop;
	int num = -1; //тут юзаю 2 раз 
	int HEY, DEY;
	double keffosize = 1;
	int howmuchvariants = 100;
	int counter, counter2; //счётчик баллов для понимания сколько уже нашло похожих результатов
	vector <int> maxhelper; //сюда будут записывать все оценки подпредложений в бутерах( а чуть позже отсюда будут взят самый высокий рейтинг-оценка)
	int maxindhelp; //помошник к maxhelper
	string helper2;
	vector <string> vapros_copy;
	vector <int> vapros_indexes; //паралельный массив с порядковыми индексами
	bool zmc; //доп. переменная, чтобы контролить полученное сообщение
	vector <int> stepofvariants; //количество найденных предложений для каждего предложения

	//убераем обращения
	vector <string> names = { "Мерсон", "Мерс", "Вадим", "Вадь" };
	helper = razdel_clear_words(message); //слова в предложении
	for (int i = 0; i < helper.size(); i++)
	{
		num = isThereSim(helper[i], names);
		if (num != -1) message.erase(message.find(helper[i]), helper[i].size()); //стираем с предложения
	}

	//разделяем на подпредложения
	helper = MoreSentencesInOne(message);
	bufferOForig = ""; //чистим буфер
	for (int i = 0; i < helper.size(); i++) //для каждого из этих предложений подобрать свой ответ ( MoreSentencesInOne(message)[i] ) 
	{
#pragma region Workspace
		if (clearWord(helper[i]) != "")
		{
			int temp = -1;

			//	for (int key = 0; key < vapros.size(); key++)
		//	{
		//		if (clearWord(helper[i]) == clearWord(vapros[key])) { temp = key; break; }
		//	}
		//	if (temp == -1)
			{

				//создание массива слов
				arr1 = razdel_clear_words(helper[i]); //для каждого подпредложения - разбивка на слова
				stepofvariants.clear();
				//оптимизация 1 (Подбираем список предложений где встречается каждое слово (в любом симилар моменте) )
				vapros_copy = vapros;
				for (int i2 = 0; i2 < vapros.size(); i2++) vapros_indexes.push_back(i2); //создаём массив с порядковыми индексами
				int cunter = 0, k, cunter2; //считает количество предложений, до тысячи; cunter2 - для каждого отдельного слова до 200т
				int a, b;
				for (int h = 0; h < arr1.size(); h++) //для каждого слова в полученном сообщении
				{
					cunter2 = 0;
					if (cunter >= 1000) break; //тут для избежания лишних итераций
					for (int zhukagain = 0; zhukagain < 2; zhukagain++)
					{
						if (zhukagain == 0) { a = getrandnumb(0, vapros_copy.size() - 1); b = vapros_copy.size(); }
						else if (zhukagain == 1) { if (vapros_copy.size() > a) b = a; else b = vapros_copy.size();  a = 0; }
						for (int k = a; k < b; k++) //для каждого бутерброда
						{
							zmc = 0; //статус - непохож
							if (cunter >= 1000 || cunter2 >= 80) break; //тут для контроля до тысячи

							arr02dop = razdel_clear_words(vapros_copy[k]);
							for (int j = 0; j < arr02dop.size(); j++) //для каждого слова в предложении
							{
								if (zmc == 1) cout << "he"; //если вдруг буит лишние слова чекать
								if (howsame_words(arr1[h], arr02dop[j]) > 1) //проверка на схожесть слов
								{
									indexes.push_back(vapros_indexes[k]); //добавим в индексы адрес этого бутерброда
									vapros_copy.erase(vapros_copy.begin() + k); //удаляем бутер
									vapros_indexes.erase(vapros_indexes.begin() + k); //удаляем бутер
									cunter++; cunter2++;
									k--; //чтобы не вызывать перескоки
									b--; //чтобы не вызывать ломку барьера
									zmc = 1; //статус бутерброда - похож
									break;
								}
							}
						}
					}
					stepofvariants.push_back(cunter2); //запомним сколько предложений у этого слова
				}
				//cout << endl << indexes.size() << endl;

				//отсюда был вырезан алгоритм жука (неоптимизированный подбор)

				//создание массива под рейтинг
				reiting.clear(); indexesBUTitsMAXSIMILAR.clear();

				for (int j = 0; j < indexes.size(); j++) { reiting.push_back(0); indexesBUTitsMAXSIMILAR.push_back({}); }

				//даём оценки этим предложениями (вместо жука) (на каждое слово около 5-10 секунд)
				counter = 0; //счётчик подошедших предложений
				for (int j = 0; j < indexes.size(); j++) //для каждого "вапроса"
				{
					//тут запускаем таймер, и если он выбывает, то перемещаемся к следующей позиции
					if (j == 0 || j == stepofvariants[0]) { nadomne = 0; HANDLE threadTWO = CreateThread(NULL, 0, thread3, NULL, 0, NULL); }
					else if (stepofvariants.size() == 1 && nadomne == 1) break;
					if (nadomne == 1)
					{
						stepofvariants.erase(stepofvariants.begin());
						if (stepofvariants.size() != 0) j = stepofvariants[0];
					}
					if (atvet[indexes[j]] != "")
					{
						arr02dop = razdel_3(vapros[indexes[j]], '~'); //разделение бутера
						HEY = 0; //обнуление для каждого вопроса
						maxhelper.clear(); //очищаем за ненадобностью
						for (int k = 0; k < arr02dop.size(); k++)
						{
							arr2 = razdel_clear_words(arr02dop[k]); //создание массива слов
							//получаем и оцениваем результаты
							DEY = howsame_sentences(arr1, arr2); //доппеременная для сохранения промежуточных результатов (разовый счётчик)
							if (HEY < DEY) HEY = DEY; //общий счётчик для вопроса

							//множитель для настроения (ДА, именно здесь, между НЕУ и ДЕУ)
							//if (abs(howgood(arr02dop[k]) - Mood.getstatus()) <= 0.5) DEY *= 1.15; //п.5

							maxhelper.push_back(DEY);//записывает оценку каждого подпредложения в бутерброде
						}
						//запись результатов
						if (HEY != 0) //если не ноль, и если мы уже не записали это предложение типо
						{
							if (HEY > arr1.size() * 4 * 0.6) counter++;
							maxindhelp = maxofarrIND(maxhelper);
							arr2 = razdel_clear_words(arr02dop[maxindhelp]);
							//даём приоритеты тем, у кого длина совпадает или похожа
							if (arr1.size() == arr2.size()) keffosize = 3;
							else if (arr1.size() + 1 == arr2.size())  keffosize = 1.5;
							else keffosize = 1;

							int wher = isThereInt(j, indexes);//вспомогательная переменная, которая нужна при записи результатов
							if (wher == -1)
							{
								//запись
								reiting[j] = HEY * keffosize;
								indexesBUTitsMAXSIMILAR[j] = maxindhelp; //а в j вапросе какой нибудь q обозначит какой конкретно подпредложение максимально похоже
								if (counter >= howmuchvariants) break;
							}
							else if (wher != -1) if (reiting[wher] < HEY * keffosize) //или если рейтинг выше нашло
							{
								reiting[wher] = HEY * keffosize; //по сути просто перезапись
								indexesBUTitsMAXSIMILAR[wher] = maxindhelp;
							}
						}
					}
				}

				//если оценка 0, или банально не дана, то стираем её данные
				for (int k = 0; k < indexes.size(); k++) if (reiting[k] < 0.1)
				{
					indexes.erase(indexes.begin() + k);
					reiting.erase(reiting.begin() + k);
					indexesBUTitsMAXSIMILAR.erase(indexesBUTitsMAXSIMILAR.begin() + k);
					k--;
				}

				//удалять по одной букве пока не найдёт ответ
				if (indexes.size() == 0)
				{
					message.pop_back();
					return MakeAnswerTo(message);
				}

				//увеличиваем рейтинг по самым употребляемым(UniverseAnswer) в ответах словам
				string helper2 = UniverseAnswer(); //пробуем универс-ответ
				bool helperbool = 0;
				if (helper2 != "" && helper2 != "-1")
				{
					arr2 = razdel_clear_words(helper2); //слова			
					for (int j = 0; j < arr2.size(); j++) ContextThisWord(arr2[j]); //добавляем в контекст слово

					for (int j = 0; j < indexes.size(); j++)
					{
						arr1 = razdel_clear_words(atvet[indexes[j]]);
						for (int k = 0; k < arr1.size(); k++)
						{
							for (int p = 0; p < arr2.size(); p++)
							{
								if (arr1[k] == arr2[p]) helperbool = 1;
							}
						}
						reiting[j] *= 1.25;
						helperbool = 0;
					}
				}
#pragma endregion
#pragma region Myltiplay&Top

				//	УМНОЖИТЕЛИ (влияние ball на рейтинг [увеличиваем рейтинг по ball (моду-find и всем ПРЯМЫМ ОТВЕТАМ, ОАОАООАОАОА, ЫЫЫЫЫ)])
				for (int j = 0; j < indexes.size(); j++)
				{
					if (betterfind != -1)
					{
						if (ball[indexes[j]] == betterfind)
						{
							reiting[j] *= 2.35;
						}
					}
					else
						if (ball[indexes[j]] == 1) //к началам диалогов мы относимся несколько лучше(ЧТОБЫ СМОГ НАЧИНАТЬ НОВЫЕ ДИАЛОГИ)
						{
							reiting[j] *= 1.35;
						}

					//влияние mood.status (Атветы)
					arr1 = razdel_3(atvet[indexes[j]], '~'); //для всех атветов этого индекс-предложения
					for (int k = 0; k < arr1.size(); k++)
					{
						if (abs(howgood(arr1[k]) - Mood.getstatus()) <= 1) reiting[j] *= 1.15; //п.5
						break;
					}

					//совпадение +-2 слово с АТВЕТОМ
					num = razdel_3(atvet[indexes[j]]).size();
					if (myabs(razdel_3(helper[i]).size() - num) < 2)
						reiting[j] *= 1.5;

					reiting[j] *= getmultkef(helper[i], vapros[indexes[j]]); //получение доп. умножителя

					//если в атвете меньше 3х слов
					if (num <= 3) reiting[j] *= 1.2;

					//влияние старта диалога
					if (IsStartDialog && ball[indexes[j]] == 1) reiting[j] *= 2;

					//modulbox (напомню я это делал для вирта, ахаххфахфыхах)
					if (isThereSimVector(vapros[indexes[j]], modulbox)) reiting[j] *= 5; //вопросы о членах конечно прикольно
					else if (isThereSimVector(atvet[indexes[j]], modulbox))  reiting[j] *= 10; //но мы то о них отвечаем)
					if (isThereInt(indexes[j], mbox_indexes) != -1) reiting[j] *= 5;
				}

				//формируем рейтинг типо
				temp; //using
				if (reiting.size() > 1)
					for (int a = 0; a < reiting.size() - 0; a++)
					{
						for (int j = 0; j < reiting.size() - i - 1; j++)
						{
							if (reiting[j] < reiting[j + 1])
							{
								//swap
								temp = reiting[j];
								reiting[j] = reiting[j + 1];
								reiting[j + 1] = temp;
								//swap2
								temp = indexes[j];
								indexes[j] = indexes[j + 1];
								indexes[j + 1] = temp;
								//swap3
								temp = indexesBUTitsMAXSIMILAR[j];
								indexesBUTitsMAXSIMILAR[j] = indexesBUTitsMAXSIMILAR[j + 1];
								indexesBUTitsMAXSIMILAR[j + 1] = temp;
							}
						}
					}



				for (int k = 0; k < 5; k++)
				{
					//контекстная схожесть
					if (isContextCommon(helper[i], atvet[indexes[k]])) reiting[k] *= 2.4;
					//cout << "did\n";
				}

#pragma region UselessPart
				//вывод в топ ПРЯМЫХ ответов [S] (уже ограничено десяткой)
				for (int j = 0; j < indexes.size(); j++)
				{
					if (ball[indexes[j]] == 3) //если это прямой ответ, то ВЫВЕСТИ ЕГО В ТОП
					{
						reiting[j] *= 1.2;
					}
					if (talkative == 1) //если ищем короткие сообщения
					{
						if (razdel_clear_words(atvet[indexes[j]]).size() < 4) reiting[j] *= 1.3;
					}
				}
#pragma endregion
				//2
				// copypaste)
				//формируем рейтинг типо 
				temp; //using
				if (reiting.size() > 1)
					for (int a = 0; a < reiting.size() - 0; a++)
					{
						for (int j = 0; j < reiting.size() - i - 1; j++)
						{
							if (reiting[j] < reiting[j + 1])
							{
								//swap
								temp = reiting[j];
								reiting[j] = reiting[j + 1];
								reiting[j + 1] = temp;
								//swap2
								temp = indexes[j];
								indexes[j] = indexes[j + 1];
								indexes[j + 1] = temp;
								//swap3
								temp = indexesBUTitsMAXSIMILAR[j];
								indexesBUTitsMAXSIMILAR[j] = indexesBUTitsMAXSIMILAR[j + 1];
								indexesBUTitsMAXSIMILAR[j + 1] = temp;
							}
						}
					}

				// тут не менял на howmuchvariants, ибо топ10 это топ10. Если будет меньше, то оно сюда даже не зайдёт
				//берём топ 10
				if (indexes.size() > 10)
				{
					//даём 3 проходных билета случайным
					temp = getrandnumb(10, indexes.size() - 1);
					swap(indexes[7], indexes[temp]); swap(reiting[7], reiting[temp]); swap(indexesBUTitsMAXSIMILAR[7], indexesBUTitsMAXSIMILAR[temp]);
					temp = getrandnumb(10, indexes.size() - 1);
					swap(indexes[8], indexes[temp]); swap(reiting[8], reiting[temp]); swap(indexesBUTitsMAXSIMILAR[8], indexesBUTitsMAXSIMILAR[temp]);
					temp = getrandnumb(10, indexes.size() - 1);
					swap(indexes[9], indexes[temp]); swap(reiting[9], reiting[temp]); swap(indexesBUTitsMAXSIMILAR[9], indexesBUTitsMAXSIMILAR[temp]);

					indexes.erase(indexes.begin() + 10, indexes.end());
					reiting.erase(reiting.begin() + 10, reiting.end());
					indexesBUTitsMAXSIMILAR.erase(indexesBUTitsMAXSIMILAR.begin() + 10, indexesBUTitsMAXSIMILAR.end());
				}
#pragma endregion


				//вывод какой-то
				temp = 0;
				for (int v = 0; v < context.size(); v++) if (context[v] == 1) temp++;
				cout << "\n\n\n context " << i << ": " << temp << endl;

				//for (int j = 0; j < indexes.size(); j++) cout << reiting[j] << " : " << vapros[indexes[j]] << " ----- " << atvet[indexes[j]] << endl;

					//бредятина какая-то, давать контекстный приоритет словам, из ПОХОЖИХ ПРЕДЛОЖЕНИЙ? это блять где логика вообще? Если какие-то универсальные слова там и есть, то этим занимается Universe
					////даём приоритет словам из подборки похожих предложений
					//for (int fifka = 0; fifka < indexes.size(); fifka++)
					//{
					//	arr1 = razdel_clear_words(vapros[indexes[fifka]]);
					//	arr2 = razdel_clear_words(atvet[indexes[fifka]]);
					//	vector <vector <string>> arrs = { arr1,arr2 };
					//	for (int v = 0; v < arrs.size(); v++)
					//	{
					//		for (int b = 0; b < arrs[v].size(); b++)
					//		{
					//			temp = isThere(arrs[v][b], value_s);
					//			if (temp != -1) context[temp] = 1;
					//			else
					//			{
					//				addnewword(arrs[v][b]);
					//				context[context.size() - 1] = 1;
					//			}
					//		}
					//	}
					//}

				//вывод какой-то
				temp = 0;
				for (int v = 0; v < context.size(); v++) if (context[v] == 1) temp++;
				cout << "\n\n\n context 2: " << temp << endl;
				//показывает что к чему нашло
				cout << "\n\n IS : " << helper[i] << endl << endl;
				for (int r = 0; r < indexes.size(); r++)
				{
					cout << "\n PRIMER: " << reiting[r] << " : " << vapros[indexes[r]] << "-----" << atvet[indexes[r]];
				}

				//формируем ответ согласно рейтингу
				temp = getrandelemTOP10(indexes, reiting); //номер победной формулы ответа (победа тут значит достаточно, но немного)
			}
			//cout << "temp is : " << temp << "\n";
			//for (int str : links[temp]) cout << str << "\n";


			//реализон ссылочной системы

			string atvet_buffer = atvet[temp]; //сохраняем в буфер значение атвета на случай если его придётся изменить
			/*
			//из выбранного темпа ищем какие ещё атветы на это есть
			if (links[temp].size() != 1)
			{
				if (getrandnumb(1, 2) != 2)
				{
					vector <int> howdifferentbywords;
					//выбираем тот у которого атвет ближе всего по количеству слов на то, сколько отправил человек (с шансом 75%)
					for (int link : links[temp])
					{
						howdifferentbywords.push_back((razdel_clear_words(atvet[link]).size()-razdel_clear_words(helper[i]).size()));
					}
					atvet[temp] = atvet[minofarr(howdifferentbywords)];
				}
				//остальное тупа рандом просто
				else
				{
					atvet[temp] = atvet[getrandnumb(0, links.size() - 1)];
				}
			}
			*/

			//берём массив выбранного бутера
			arr1 = razdel_3(vapros[temp], '~');
			arr2 = razdel_3(atvet[temp], '~');
			//сделать так чтобы бутербродность не разыгрывалась с кучей контекста
			arr2 = vector<string>(arr2.begin(), arr2.begin() + 1 + getrandelem_int({ 0,1 }, { 25,75 }));  //в атвете берёт максимум 1-2 предложения. пусть не утекает контекст
			if (indexesBUTitsMAXSIMILAR.size() != 0) maxindhelp = isThereInt(temp, indexes); //очень некрасивый шаг
			//talkative(функционал в ограничениях)
			else { maxindhelp = 0; }
			int size = arr2.size(); int randnumb = 0;
			if (talkative == 0) if (arr2.size() > 3) size = getrandnumb(3, 4);
			else if (talkative == 1)  if (arr2.size() > 1) size = getrandnumb(1, 2);
			else if (talkative == 2) size = arr2.size();
			//формировка логических связей, перевод в формулы, и получение переделанного результата
			for (int j = 0; j < size; j++)
			{
				if (Mood.getstatus() < 3.8 || Mood.getstatus() > 7.4 || Mood.getcrazy() > 3)
					if (getrandnumb(1, 2) == 1) { answeeer += podbor_of_words(message, arr1[indexesBUTitsMAXSIMILAR[maxindhelp]], arr1[indexesBUTitsMAXSIMILAR[maxindhelp]]); bufferOForig += arr1[indexesBUTitsMAXSIMILAR[maxindhelp]] + " ~ "; } //разнообразие
					else { answeeer += podbor_of_words(message, arr1[indexesBUTitsMAXSIMILAR[maxindhelp]], arr2[j]); bufferOForig += arr2[j] + " ~ "; }

				else { answeeer += podbor_of_words(message, arr1[indexesBUTitsMAXSIMILAR[maxindhelp]], arr2[j]); bufferOForig += arr2[j] + " ~ "; }
				cout << "\n" << size << "\n";
				randnumb = getrandnumb(1, 20); //шанс 15% что будет сообщения без разделителя
				if (talkative != 0 || talkative == 0 && randnumb != 1 && randnumb != 5 && randnumb != 8) answeeer += "~";
				else  answeeer += ". ";
			}

			//развиваем мысль (если настроение - "поговорить", а "сказать нечего")
			bool helper3 = 0;
			helper2 = arr1[indexesBUTitsMAXSIMILAR[maxindhelp]]; //сейв
			if (talkative == 2 && arr2.size() < 5)
			{
				arr1 = razdel_clear_words(arr2[arr2.size() - 1]); //крайнее сообщение бутера
				for (int j = 0; j < atvet.size(); j++)
				{
					if (helper3 == 1) break;
					arr2 = razdel_3(atvet[j], '~'); //взять бутер по каждому атвету
					//arr2 = vector<string>(arr2.begin(), arr2.begin() + getrandelem_int({ 0,1 }, { 25,75 }));  //в атвете берёт максимум 1-2 предложения. пусть не утекает контекст
					for (int k = 0; k < arr2.size(); k++)
					{
						if (helper3 == 1) break;
						if (arr2.size() - 1 - k >= 2) //чтобы ещё 2 всегда оставались
							if (howsimilar_sentences(arr1, razdel_clear_words(arr2[k])) > 4.5 * arr1.size() * 0.6)
							{
								answeeer += podbor_of_words(message, helper2, arr2[k + 1]); bufferOForig += arr2[k + 1] + " ~ ";
								if (getrandnumb(1, 2) == 1) answeeer += ". "; else answeeer += "~";
								answeeer += podbor_of_words(message, helper2, arr2[k + 2]); bufferOForig += arr2[k + 2] + " ~ ";
								if (getrandnumb(1, 2) == 2) answeeer += ". "; else answeeer += "~";
								answeeer += "~";
								helper3 = 1;
							}
					}
				}
			}

			//answeeer += atvet[temp];
			//answeeer += "~";

			cout << "\n\nHere from we took: \n {\n" << vapros[temp] << endl << endl << atvet[temp] << endl << "}\n";

			atvet[temp] = atvet_buffer;

			//очистка рейтингов для каждого подпредложения отдельно типо
			indexesBUTitsMAXSIMILAR.clear();
			indexes.clear();
			reiting.clear();
		}
		else if (helper.size() < 2) return "Перефразируй пж :)";
	}

	return answeeer;//"Значит слушай анектод\n";
}

DWORD WINAPI thread2(LPVOID); //ждёт пока ниче не напишешь

int takeData()
{
	//языки
	setlocale(LC_ALL, "Russian"); //русский
	SetConsoleCP(1251); //укр
	SetConsoleOutputCP(1251); //укр


	//cout << WhatIsWord2("привет");
	//cout << getoftenwords({ }).size();
	//cout << format("здравствуйте меня зовут Вадим");
	//string mesage = "Здравствуйте меня зовут Вадим";
	//for (int i = 0; i < 500000; i++) if (howsame_words("ьян", "пьян") >= 4);
	//cout << howCommonWords("ьян", "пьян");
	//cout << isThereSim("член", modulbox); //Zaborchik("Здравствуйте меня зовут Вадим");
	//return(0);

	//Получение данных про слова
#pragma region TakeDataAboutWords
	//переменные
	string  answeeer;
	vector <string> helper, helper2; //вспомогательный массив, которые имеет роль грубо говоря - буффера типо походу )
	string buff_that_message = ""; //буффер для предыдущего сообщения собеседника
	string buff_my_message = ""; //буффер для предыдущего ответа
	bool IsStartDialog = 1;

	//отсюда взяты векторы

		// Пример:
		// 2)value:автостанции~ obscene:0~ status:3.51625~ crazy:4~ f_beginner:0.000141864~ f_ender:0.000141864~ occurrence:1~ sfreq:0.5~ wordsafter:~ words_d_after:~ wordsbefore:возле~ words_d_before:1~ grammar:4~ 
		//    sentences:
		//	  -Возле автостанции~

		// take_string_from_words(message, "value") 

		//words.txt
	ifstream file("words.txt");
	if (!file) cout << "Файла нет"; //если файл не откроется
	while (!file.eof())
	{
		getline(file, message);

		if (message.find("value:") != -1)
		{
			value_s.push_back(take_string_from_words(message, "value"));
			obscene_s.push_back(stoi(take_string_from_words(message, "obscene")));
			status_es.push_back(mystod(take_string_from_words(message, "status")));
			crazy_s.push_back(stoi(take_string_from_words(message, "crazy")));
			f_beginner_s.push_back(mystod(take_string_from_words(message, "f_beginner")));
			f_ender_s.push_back(mystod(take_string_from_words(message, "f_ender")));
			occurrence_s.push_back(stoi(take_string_from_words(message, "occurence")));
			sfreq_s.push_back(mystod(take_string_from_words(message, "sfreq")));
			grammar_s.push_back(take_string_from_words(message, "grammar"));
			context.push_back(0); //приоритетность слов этой сессии



			words_d_after_s.push_back({}); //добавляем новый слот под работу
			helper = razdel_3(take_string_from_words(message, "words_d_after"), ',');
			for (int i = 0; i < helper.size(); i++)
				words_d_after_s[words_d_after_s.size() - 1].push_back(mystod(helper[i])); //добавляем каждый элемент из этого списка по коме

			words_d_before_s.push_back({}); //добавляем новый слот под работу
			helper = razdel_3(take_string_from_words(message, "words_d_before"), ',');
			for (int i = 0; i < helper.size(); i++)
				words_d_before_s[words_d_before_s.size() - 1].push_back(mystod(helper[i])); //добавляем каждый элемент из этого списка по коме



			wordsafter_s.push_back({}); //добавляем новый слот под работу
			helper = razdel_3(take_string_from_words(message, "wordsafter"), ',');
			for (int i = 0; i < helper.size(); i++)
				wordsafter_s[wordsafter_s.size() - 1].push_back(helper[i]); //добавляем каждый элемент из этого списка по коме

			wordsbefore_s.push_back({}); //добавляем новый слот под работу
			helper = razdel_3(take_string_from_words(message, "wordsbefore"), ',');
			for (int i = 0; i < helper.size(); i++)
				wordsbefore_s[wordsbefore_s.size() - 1].push_back(helper[i]); //добавляем каждый элемент из этого списка по коме
			sentences_s.push_back({});
		}
		if (message[0] == '-')
			sentences_s[sentences_s.size() - 1].push_back(message.substr(1, message.find('~') - 1));
	}
	file.close();

	cout << "got words\n";

	string str = "";
	//mats.txt
	file.open("mats.txt");
	if (!file) cout << "nde"; //если файл не откроется
	while (!file.eof())
	{
		getline(file, message);
		str += message;
	}
	file.close();
	noculturewords = razdel_clear_words(str);
	str.clear();

	//sentences.txt
	file.open("sentences.txt");
	while (!file.eof())
	{
		getline(file, message);
		if (message != "")
		{
			if (message[0] == '[' && message[2] == ']')
			{
				vapros.push_back(message.substr(3, message.find("-----")));
				if (message[1] == 'N') ball.push_back(1); // начало диалога
				if (message[1] == 'L') ball.push_back(2); // логическая дыра
				if (message[1] == 'S') ball.push_back(3); // прямой ответ
			}
			else
			{
				vapros.push_back(message.substr(0, message.find("-----")));
				ball.push_back(0); //просто ответ
			}
			atvet.push_back(message.substr(message.find("-----") + 5, message.rfind('~') - 5 - message.find("-----")));
			//cout << vapros[vapros.size() - 1] << " - " << atvet[atvet.size() - 1] << endl;
		}
	}
	file.close();

	//s_sentences.txt
	file.open("s_sentences.txt");
	while (!file.eof())
	{
		getline(file, message);
		if (message != "")
		{
			if (message[0] == '[' && message[2] == ']')
			{
				vapros.push_back(message.substr(3, message.find("-----")));
				if (message[1] == 'N') ball.push_back(1); // начало диалога
				if (message[1] == 'L') ball.push_back(2); // логическая дыра
				if (message[1] == 'S') ball.push_back(3); // прямой ответ
			}
			else
			{
				vapros.push_back(message.substr(0, message.find("-----")));
				ball.push_back(0); //просто ответ
			}
			atvet.push_back(message.substr(message.find("-----") + 5, message.rfind('~') - 5 - message.find("-----")));
			//cout << vapros[vapros.size() - 1] << " - " << atvet[atvet.size() - 1] << endl;
		}

	}
	file.close();

	//удаление недопустимых слов
	for (int i = 0; i < banwords.size(); i++) banWord(banwords[i]);
	/*
	//добавление ссылочной политики //[266] = "~*63~---"
	for (int i = 0; i < vapros.size(); i++ )
	{
		links.push_back({i});
		if (vapros[i][1] == '*')
		{
			//очистка от странного ввода
			string number = vapros[i].substr(2);
			if (number.find('~')!=-1)
			while (number[number.size()-1]!='~') number.pop_back();
			number.pop_back();

			if (isNumberMy(number))
			{
				links[stoi(number)].push_back(i);
			}
		}
	}
	*/
#pragma endregion
	int findmode = -1;
	cout << "StartDialog\n";

	//cout << howSOVPALO_A1("b1a2b4a7a8a9", "b1b3a4a7a8b9");
	//WhatIsWord2InSentence(" ");
	//coutarr(getcontextDeep("она"));
	//coutarr(getcontextDeep("а ты уверенна по поводу единиц измерения"));
	//cout << endl << endl << endl;
	//coutarr(getcontextDeep("Когда она видела наши фотки в обнимку с моря, то тоже сидела скулила и радовалась"));
	/*vector <string> arr = { "увидел", "чего", "показала", "можно", "время", "смогла", "своей", "жизни", "место", "смотрю", "прям", "увидел", "ролика",
		"милый", "понравился", "слов", "чего", "так", "или", "манхв", "нравится", "упорно", "самом", "парней", "быстро", "читаю", "интересный", "моей", "изначально",
		"сюжеты", "натурал", "хорошим", "ян", "смех", "рада", "да", "попробовал", "последние", "стоит", "мама", "пишет", "нам", "любовный", "точно", "именно", "люда",
		"сама", "писать", "лишь", "мысль", "об", "сегодня", "ему", "симфе", "вас", "познакомила", "друг", "будет", "сначала", "воспринимает", "девушку", "сейчас",
		"увидела", "видос", "говорила", "была", "уверена", "найдёт", "отношения", "были", "недели", "больницу", "ждать", "недавно", "всем", "пара", "часов", "одно",
		"сказать", "свои", "было", "норм", "моя", "мать", "тому", "дела", "вообще", "ко", "больше", "юля", "мол", "будто", "лучшей", "вика", "нас", "кста", "новая",
		"волна", "питере", "ответила", "ничего", "человек", "мир", "гит", "шо", "бить", "продлят", "хочу", "рад", "тип" };
	cout<< makeset_string( arr).size();*/
	//cout  << WhatIsMood("9") << endl << endl;
	//coutarr(getoftenwords(CombineVectors(getcontextDeep("Она показала мне яой, и мне понравилось"), getcontextDeep("Когда она видела наши фотки в обнимку с моря, то тоже сидела скулила и радовалась"))));
	//cout<<podbor_of_words("Она показала мне яой, и мне понравилось","","Когда она видела наши фотки в обнимку с моря, то тоже сидела скулила и радовалась");  
	//return(0);

	/* answer panel

		//создание второго потока ожидания сообщения
	HANDLE thread = CreateThread(NULL, 0, thread2, NULL, 0, NULL);


	while (true)
	{
		//получение сообщения
		cout << "Y: ";
		getline(cin, message);
		n = 17; //срываем таймер во втором потоке :)

		//в случае пустого ввода
		while (message.size() == 0) //чтобы не прошёл фокус в стиле пустой строки
		{
			cout << "Y: ";
			getline(cin, message);
			n = 17; //срываем таймер во втором потоке :)
			if (isW(message) != 1) zanulenie(context); //если не доспрашивают чего то, то очистка контекстно-приоритетных слов
			else findmode = 2;
		}

		//в случае запроса коммандой
		if (message.find("/sendmeorig") != -1) cout << "M(orig of last sentence): " << bufferOForig << endl;
		else if (message.find("/lapochka") != -1) { cout << "M: *made it lapochka* " << endl; Mood.lapochka(); } //режим 1
		else if (message.find("/classic") != -1) { cout << "M: *made it classic* " << endl; Mood.classic(); } //режим 2
		else if (message.find("/randomood") != -1) { cout << "M: *made it randomood* " << endl; Mood.randomood(); } //режим 3
		else if (message.find("/crazyguy") != -1) { cout << "M: *made it CRAZY* " << endl; Mood.crazyguy(); } //режим 4
		else if (message.find("/virt") != -1) { cout << "M: *made it HORNY* " << endl; Mood.virt(); } //режим 5
		// в случае "что"
		else if (chto(message) == 1)
		{
			if (buff_that_message == "") //если буффер пуст
				cout << "\nM: что\n"; //отправляем что в ответ
			else if (chtocunter == 4)
			{
				chtocunter = 0;
				cout << "\nM: " << "Переформулируйте пожалуйста." << "\n"; //просьба
			}
			else cout << "\nM: " << MakeAnswerTo(buff_that_message) << "\n"; //переформулируем
		}
		else if (isABOBA(message) == 1)
		{
			vector <string> ABOBA{ "ABOBA", "ABOBA", "ABOBA", "А вы?",  "🅰️🅱️🅾️🅱️🅰️" , "10000011000010100111110000101000001", "https://www.youtube.com/watch?v=3HrSVXP99kQ", "11010001110100111010011100001110011111010101111101111111011111101111110111101110111100111011111110101111010011101011100010110010110111011000111101111110110110111111101111100001111010011000111101000111111111011011110111001110010001110010101001110101101011000101000011100111100111010111010001",
				"я хочу пиццы", "10001001111100000100010001011000011111010001000111100010000111000001000011111110000111000100010001101000100011010001001011", "https://www.youtube.com/watch?v=hQYhdHjP-gM", "1101000111010011101001110000111001111101010111110111111101111110111111011110111011110011101111111010111101001110101110001011001011011101100011110111111011011011111110111110000111101001100011110100011111111101101111011101000101000110110011101000110010010010001101010101000010110111001111001101",
				"https://www.youtube.com/watch?v=Bk_Cnkhgg-0","110100011101001110100111000011100111110101011111011111110111111011111101111011101111001110111111101011110100111010111000101100101101110110001111011111101101101111111011111000011110100110001111010001111111110110111101100001011010111011111100001111011101101011110100011001111100111101101110000", "А ты всего лишь обезьяна, случайно сошедшая не в ту сторону эволюции."
			, "1000001000010000010001000010100010010111000001000011001010001000001100001101011000011001110000111110100000100001110111000011100010001001000100010011001000001000011111010000110001100001101011000011011110001001100100010011111000011110110000110000101100100000100010000011000011101110001000011100010001111000011000010000111001100001111011000011111010000010001000001100001111101000100100010000110101100001101001000100100010000110000100010011111000001000011110110000110101100000100001100101000001000100001010001000011100000100010000011000100001010000111110100010000001000011111010000111101100010000111000001000100110110000110010100001111101000011101110001001110100010001101000011100010000111000101110"};
			cout << "\nM: " << ABOBA[getrandnumb(0, ABOBA.size() - 1)] << endl;
		}
		else //здесь и просходит ответ
		{
			//влияние на муд
			Mood.newstatus(howgood(message));
			Mood.newcrazy(howcrazy(message));

			buff_that_message = message; //сохраняем полученное сообщение в буффер

			//дача приоритета словам из услышанного
			helper = razdel_2(message);
			for (int i = 0; i < helper.size(); i++)
			{
				helper[i] = clearWord(helper[i]); //очистка слов по клиру
				if (isThere(helper[i], value_s) != -1)
				{
					//дача приоритета словам из полученного предложения
					context[isThere(helper[i], value_s)] = 1;

					////дача приоритета словам из предложений, в которых упомяналось это слово
					//for (int h = 0; h < sentences_s[isThere(helper[i], value_s)].size(); h++)
					//{
					//	helper2 = razdel_2(sentences_s[isThere(helper[i], value_s)][h]);
					//	for (int m = 0; m < helper2.size(); m++)
					//	{
					//		helper2[m] = clearWord(helper2[m]); //очистка слов по клиру
					//		if (isThere(helper2[m], value_s) != -1) context[isThere(helper2[m], value_s)] = 1;
					//	}
					//}
				}
			}

			//переключатель obscenne
			for (int i = 0; i < helper.size(); i++)
			{
				for (int k = 0; k < noculturewords.size(); k++)
				{
					if (howCommonWords(helper[i], noculturewords[k]) > 0.55) Mood.obscene = 1;
				}
			}

			bool isRudeMessage = (howgood(message) < 4);

			//понижение сказанных слов по статусу если пришёл грубый ответ
			if (buff_my_message != "")
				if (isRudeMessage)
				{
					helper = razdel_2(buff_my_message);
					for (int i = 0; i < helper.size(); i++)
					{
						helper[i] = clearWord(helper[i]);
						if (isThere(helper[i], value_s) != -1) status_es[isThere(helper[i], value_s)] *= 0.9;
					}
				}

			//возможность появления смайлика "-_-"
			if (Mood.getstatus() >= 2 && Mood.getstatus() <= 4) //если плохое настроение
				if (isRudeMessage && getrandnumb(1, 2) == 1) //и если в сообщении грубость, то с шансом 50%
					cout << "\nM: " << "-_-" << ""; //отправляем этот смайлик

			//песик :)
			//if (Mood.obscene == 1 && howgood(message) <= 3.5) cout << "\nM: " << bark() << "";

			//описание talkative
			int mode = 0;
			if (Mood.getcrazy() == 0) //короткие сообщения бывают только если крейзи на нуле
				if (Mood.getstatus() < 2 || Mood.getstatus() > 8 || Mood.getstatus() > 4.5 && Mood.getstatus() < 5.5) //если пикует в начале, средине или конце
					mode = 1; //включаем режим коротких сообщений
			if (Mood.getstatus() > 2.5 && Mood.getstatus() < 4
				||
				Mood.getstatus() > 6 && Mood.getstatus() < 7.5) mode = 2;

			//ответ
			answeeer = MakeAnswerTo(message, mode, findmode,IsStartDialog); //формирование ответа
			IsStartDialog = 0;
			if (answeeer.find("Мне запрещено обсуждать") == -1) censored(answeeer);
			for (int i = 0; i < razdel_2(answeeer, '~').size(); i++) cout << "\nM:" << razdel_2(answeeer, '~')[i] << "\n"; //отвечаем с разделителями
			//(причём всегда, ибо даже если там нет разделителя типо, то всё равно должно сработать)
			buff_my_message = answeeer; //Буферизация сказанного типа
			findmode = -1; //обнуляем файндмод
		}
	}
	*/
}

DWORD WINAPI thread2(LPVOID t)
{//подождём 15 секунд, и если ничего не напишут, то напишем первые
	while (n != 15)
	{
		n++;
		Sleep(1000);
	}
	if (n == 15) cout << "\nПривет?" << endl;
	return(0);
}

DWORD WINAPI thread3(LPVOID t)
{//подождём 5-10 секунд до того как перестанем ждать подсчёт для предложений
	int n1 = 0;
	int jokey = getrandnumb(7, 15);
	while (n1 != jokey)
	{
		n1++;
		Sleep(1000);
	}
	nadomne = 1;
	return(0);
}
