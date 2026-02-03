#include <iostream>
#include <string>
#include <vector>
#include <fstream> //файлы
#include <Windows.h>
#include <set>
#include <stdio.h> //чтобы файлы удалять можно было

#include "razdel.cpp"
#include "MakeSentences.cpp"

using namespace std;

int isThere( string b, vector<string> a )
{
	for (int i = 0; i < a.size(); i++)
	{
		if (a[i] == b) return i;
	}
	return -1;
}
//int isThereChar(char b, vector<char> a)
//{
//	for (int i = 0; i < a.size(); i++)
//	{
//		if (a[i] == b) return i;
//	}
//	return -1;
//}
//int isThereInt(int b, vector<int> a)
//{
//	for (int i = 0; i < a.size(); i++)
//	{
//		if (a[i] == b) return i;
//	}
//	return -1;
//}
bool isCensored ( string a ) //является ли это зацензуренным словом? (типо как маты цензурят посредине)
{
	vector <char> abc{ '\'','а','б','в','г','д','е','ё','ж','з','и','й','к','л','м','н','о','п','р','с','т','у','ф','х','ц','ч','ш','щ','ъ','ы','ь','э','ю','я','a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z' , 'ґ', 'є', 'і' , 'ї' };
	
	if (isThereChar(tolower(a[0]),abc)!=-1 && isThereChar(tolower(a[a.size() -1]), abc) != -1) //если слово начинается и кончается на букву
	for (int i = 1; i < a.size()-1; i++) //для каждой буквы в "слове"
	{
		bool isLetter = false; //вспомогательная бульочка

		a[i] = tolower(a[i]); //мелкий шрифт
		for (int j = 0; j < abc.size()-1; j++) //для каждой буквы алфавитов и апострофа типа тоже
		{
			if (a[i] == abc[j]) isLetter = true; //если совпало то буква норм
		}
		if (isLetter == false) //если при переборе оно не нашло себе подобной буковки
		{
			return true; //если оно нашло знак то вернуть тру
		}
	}
	return false; //если нет, то фолс
}
bool isCodeThere(string a)
{
	vector <string> banwords{ "int", "bool", "double", "cout", "float", "void", "i = 0", "if", "for"}; //слова которые не допускают строку в дальнейшую работу
	for (int i = 0; i < banwords.size(); i++) if (a.find(banwords[i])!=-1) return true;
	return false;
}

double average(vector <double> asd)
{
	if (asd.size() == 0)return 0;
	double sum = 0;
	for (int i = 0; i < asd.size(); i++)
	{
		sum += asd[i];
	}
	return sum / asd.size();
}

vector <double> balanceperc(vector<double> percents)
{
	double sum = 0;
	for (int i = 0; i < size(percents); i++)
	{
		sum += percents[i];
	}
	string buff;
	for (int i = 0; i < size(percents); i++)
	{
		percents[i] = percents[i] / sum;
		if (to_string(percents[i]).find(",")!=-1)
		{
			buff = to_string(percents[i]) + "0000000000";
			percents[i] = stod(buff.substr(0, buff.find(",") + 1 + 4));
		}
		//cout << percents[i] << endl;
	}
	return percents;
}
double koef(double a)
{
	return  -0.010275 * a + 1.031375;
}
double specaverage(double a, double b)
{
	//а - значение которое меняется //b - значение которое влияет
	if (a > 4.9 && a < 5.1 && b>4.9 && b < 5.1) return 5; //если оба значения 5ки, то вернуть 5
	double k1, k2; //к1 - коф для нового значения //к2-коф для изначального 
	if (a >= 4.8 && a <= 5.2) { k1 = 0.2; k2 = 0.8; }
	else { k1 = 0.5; k2 = 0.5; }
	double result = (a + b) / (2 * koef(a) * koef(b)) * k1 + a * k2;
	if (result < 1)return 1;
	if (result > 9) return 9;
	return result;
}
int howcrazy(string a)
{
	int crazy = 0;

	//бал за капс
	int kaps=0;
	for (int i = 0; i < a.size(); i++) if (a[i] == toupper(a[i])) kaps++;
	if (kaps >= a.size() / 2)  crazy++;

	//слово растянуто
	int counter;
	for (int i = 0; i < a.size(); i++) //для каждой буквы в "слове"
	{
		bool helper = 0; //бульочка которая помогает видеть буквы только вблизи
		counter = 0; //считалка количества повторов буквы
		//считает все повторы буквы
		for (int j = i + 1; j < a.size(); j++) //для каждой буквы в "слове" x2
		{
			if (a[i] == a[j] && helper == 0)
			{
				counter++;
			}
		}
		if (counter > 1) {
			crazy++; break;//если слово разок растянули то это плюс один бал и хватит ему
		}
	}

	//слово из двух букв
	if (clearWord(a).size() == 2) crazy++;

	//слово слишком длинное и при этом не растянуто
	if (counter < 2 && a.size()>10)crazy++;
	
	//мурр, флирт, и другие крейз вордс типо 
	vector<string>flirt = {"meow","mr","мррр","рряу","фр", "скуч", "люб","мил","алк","штан","разден","секс","отнош","встреч","обним","агрес","фетиш","фурр","адск"};
	for (int i = 0; i < flirt.size(); i++)if (a.find(flirt[i]) != -1) { crazy++; break; };



	return crazy;

}
bool isCapse(vector <string> arr)
{
	int helpcounter;
	for (int i = 0; i < arr.size(); i++) //для каждого слова
	{
		if (arr[i].size() != 1) 
		{
			double kef=1; //умножалка ниже типоу
			if (clearWord(arr[i]).size() != 2) kef = 0.4;
			helpcounter = 0;
			for (int k = 0; k < clearWord(arr[i]).size(); k++) //для каждой буквы в слове
				if (clearWord(arr[i])[k]!='я') if (arr[i][k] == static_cast<char>(toupper(arr[i][k]))) helpcounter++; //посчитать все большие буквы
			
			if (helpcounter > arr[i].size() * kef) return true;
		}
	}
	return false;
}

bool isNumberMy(string str)
{
	vector <char> arr{ '1','2','3','4','5','6','7','8','9','0' };
	for (char letter : str)
	{
		if (isThereChar(letter, arr) == -1) return false;
	}
	return true;
}
double WhatIsMood(string message)
{
	double mark = 5;
	if (isNumberMy(message)) return 5;
	/////ВЛИЯНИЕ////
	if (clearWord(message).size() == 0)return 5;
//влияние 3 скобочки типо)))
	if (message.find(")))") != -1) mark *= 1.45;
	//влияние 2 скобочки типо))
	else if (message.find("))") != -1) mark *= 1.4;
	//влияние смайлика :)
	else if (message.find(":)") != -1) mark *= 1.35;
	//влияние скобочки в конце предложений коротких типо)
	else if (message.find(")") != -1) mark *= 1.3;

	vector <string> arr = razdel(message); //раздел на слова

	//влияние трёх точек
	if (message.find("...") != -1) mark *= 0.98;
	//влияние точки в конце предложений коротких типо
	else if (arr.size() < 10 && message.find(".") != -1) mark *= 0.6; //ты задрал меня. ПОНЯЛ?

	//влияние скобочки в конце предложений коротких типо(
	if (message.find("(") != -1) mark *= 0.8;

	if (message.find("не") != -1) mark *= 0.9; //влияние слова нет на окружающую среду

	//"плохие" слова 
	vector <string> badwords{ "removed" };
	for (int f = 0; f < badwords.size(); f++) //для каждого плохого слова
		if (message.find(badwords[f]) != -1) mark *= 0.65;  //сомнительное уменьшение, я бы наверное 0.6 или 0.34-0.45 сделал ну давай попробуем что выйдет

	//слова об учёбе	
	for (int f = 0; f < arr.size(); f++) //для каждого слова
		if (tolower(arr[f][0]) == 'у' && tolower(arr[f][1]) == 'ч') mark *= 0.75; //слова связанные с учёбой

	//"хорошие" слова 
	vector <string> goodwords{ "супер" };
	for (int f = 0; f < goodwords.size(); f++) //для каждого хорошего слова
		if (message.find(goodwords[f]) != -1) mark *= 1.27;

	//в самом конце (логика у них такая):

	vector <string> arrclean; //те же слова, только "чистые"
	for (int i = 0; i < arr.size(); i++) if (clearWord(arr[i]) != "") //для каждого слова, если оно вообще слово
	{
			arrclean.push_back(clearWord(arr[i]));
	}

	//обращения и вставные слова
		for (int i = 0; i < arr.size(); i++)
			if (i != 0) //если это не первое слово по очередености
			{
				if (arr[i].find(",") != -1 && arr[i - 1].find(","))
				{
					if (i == 0 || i == arr.size() - 1)
					{
						if (mark >= 5) mark *= 1.2; //тест влияния восклицательного знака === после 5 + 0.5
						else mark /= 1.2; // === до -0.5
					}
				}
			}
			else
			{
				if (arr[i].find(",") != -1)
				{
					if (i == 0 || i == arr.size() - 1)
					{
						if (mark >= 5) mark *= 1.2; //тест влияния восклицательного знака === после 5 + 0.5
						else mark /= 1.2; // === до -0.5
					}
				}
			};
		

	//влияния капса на оценку
	if (isCapse(arr) == true)
	{
		if (mark >= 5) mark *= 1.35; //тест влияния восклицательного знака === после 5 + 0.5
		else mark /= 1.35; // === до -0.5
	}

	//влияние знака восклицания 	
	if (message.find("!") != -1)
	{
		if (mark >= 5) mark += 0.5; //тест влияния восклицательного знака === после 5 + 0.5
		else mark -= 0.5; // === до -0.5
	}


	//эксперементы в самый низ, ломают логику типа)
	
	/////ЭКСПЕРЕМЕНТАЛЬНО/////
	//влияние 2х слов в предложении
	if (arr.size() == 2) mark *= 0.95; //всё ясно

	/////ЭКСПЕРЕМЕНТАЛЬНО/////
	//влияние 6 слов в предложении
	if (arr.size() == 6) mark *= 0.98;

	//балансировка
	if (mark > 9) mark = 9; else if (mark < 1) mark = 1;

	return mark;
}
void sort_two_arr(vector <double> status , vector <string> value)
{
	//сортировка для вывода
	double buff = 0; // для временного хранения значения, при перезаписи
	string buffstr = ""; // для временного хранения значения, при перезаписи
	for (int i = 0; i < value.size() - 1; i++) // 
	{
		for (int j = value.size() - 1; j > i; j--)
		{
			if (status[j] < status[j - 1])
			{
				buff = status[j - 1];
				status[j - 1] = status[j];
				status[j] = buff;
				buffstr = value[j - 1];
				value[j - 1] = value[j];
				value[j] = buffstr;
			}
		}
	}
}

string ShoCeTake(string message)
{//функция абсолютно для себя, чтобы понимать что конкретно имеется ввиду
	if (message == "-1") return "somethink";
	string its = "";
	vector <string> arr{ "смех", "прилагательные", "причастие", "глагол", "существительное", "наречие", "числительное", "союз", "предлог", "местоимение" };
	//перенаписание шо це таке конкретно
	for (int i = 0; i < message.size(); i++)
	{
		int index = message[i] - '0';
		its += arr[index];
		if (i != message.size() - 1) its += ", ";
	}
	return its;
}
string AreYouSure(string its, string message)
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
	*/
	if (its == "0" || its == "-1") return its;

	/*
	  ✔ 0. Дописать окончания для somethink слов
	  1. В Прилагательных оно вписывает зачем-то слова существительно в орудному вiдмiнку (кем, чем) {тобой}.
		Как правило сопровождается подписью существительное. Так что не так плохо. Вроде. Но можно попробовать исправить
			внимателен : глагол, существительное - не определило как прилагательное
		vector<string>orud_vidm_end{ "ной", "ою", "ёй", "ёю", "ей", "ею", "ом", "ем", "ым", "им", "ыми", "ими" , "ми" , "ами" , "ями" , "а" , "мя" , "у" };
		//1: -ой,-ою,-ёй,-ёю,-ей,ею,-ом, -ём, -ем, -ым, -им, -ыми, -ими, -ми, -ами, -ями, -а, -мя, -у
		//какой-то алгоритм

			if (its.find("1") != -1 && its.find("4") != -1)
		for (int i = 0; i < orud_vidm_end.size(); i++)
		{
			if (message.find(orud_vidm_end[i])!=-1 && message.size() - message.find(orud_vidm_end[i]) == orud_vidm_end[i].size()) //проверка на то, концовка ли это вовсе
				if (message.find("нной")==-1) cout << message << ", ";
		}

		При тестах было принято решение не трогать этот момент пока что

	  ✔ 2. В причастиях очень много лишнего разношорстного. Попробуй алгоритм от 40% слова
		UPD: Попробовал, стало меньше лишнего. Теория, если там есть глагол, то это не причастие
		если там есть глагол, если там нету двойной -н- - то это не причастие
	  ✔ 3. В глаголах много лишнего, но:
			а) если слово имеет и глагол и существительное, то это глагол(перепроверь)
			б) если глагол, существительное, и прилагательное, то это прилагательное
			в) глагол, наречие, причастие, существительное :==> причастие (логично, ведь оно вобрало в себя ознаки глагола и прилагательного, но обнаружено по признакам причастия) (нет)
			 ---- богемскую : прилагательные, глагол, причастие, существительное ----
			г) возможно, если слово имеет связку существительного и глагола, то это скорее всего что-то "третьее"
		ХОТЯ: 
			вероятностей : прилагательные, глагол, существительное
			вероятность : глагол, существительное
			вертикали : глагол, существительное

		UPD: решится совпадаемостью
	  ✔ 4. В целом оно всё определяет почти верно, но:
			а) наречие, существительное - скорее всего наречие
				агрессивненько : наречие, существительное 
				беспрерывно : наречие, существительное 
				весело : глагол, наречие, существительное
			б) прилагательные, существительное - скорее всего прилагательное
				веселенькое : прилагательные, существительное
			НО: возрастом : прилагательные, существительное
			в) глагол, существительное - скорее всего глагол
				верю : глагол, существительное
				верят : глагол, существительное
			   не обязательно:
				вибрацию : глагол, существительное
			г) ВООБЩЕ НЕ ВЕРНО ОПРЕДЕЛИЛО
				влюблялся : существительное
		UPD: только пункт в) решается совпадаемостью, и то условием в ней, г) добавлено , остальное допускается
	  ✔ 5. Всё что оно определило - ПРАВИЛЬНО! За исключением типо:
			а) то, что оно увидело как местоимение - это местоимение
			б) не обязательно стирать остальные параметры, вот например слово
				совершенно : глагол, наречие, причастие, существительное
			   может быть спокойно как причастием так и наречием. А если бы не двойная частица -нн- в слове, то и вовсе глаголом бы было
			в) хотя вроде везде, где есть связка существительное, причастие --- существительное там лишнее. Кроче слова "сусанно", но с ним там всё грубо говоря ясно.
			единственная :  прилагательные, существительное, причастие
			единственное :  прилагательные, существительное, причастие
			единственные :  прилагательные, существительное, причастие
			единственный :  прилаг
			{"ая", "ое", "ые", "ый"}
			г) возможно дело в том, в КАКОМ отделе алгоритмов находится причастие
	 ✔ 6. Ничего особенного, просто учитывай это, при построении предложения, если оно распознало там числительное, то пусть оддаст внимание и более положительный кеф : КОНКРЕТНО СЛОВАМ С ЧИСЛИТЕЛЬНЫМ 
	 ✔ 7. Союзы определены верно, единственное, если что-то и смущает, то это то, что с ними ещё куча других определений. И временами они даже кстати. Так что... 
		 Просто при работе с ними, должно сначала быть внимание на то, что это союз, а уже потом всё остальное типа
	 ✔ 8. Все предлоги верно. И всё что с ними рядом удали. Предлоги вообще стоит отдельно добавить.
	 ✔ 9. Будем считать что тут вообще всё идеально

	*/



	//2 очистка причастий
	if (its.find("2") != -1 && its.find("3") != -1 && message.find("нн") == -1 && message.find("ющи") == -1) //ВСЕ СЛОВА, которые это имеют - НЕ являются причастиями
		its.erase(its.find('2'), 1);
	
	//5 очистка существительных в наречиях (4a коректировочка даже можно сказать типо походу)
	vector <string> ends = { "ая", "ое", "ые", "ие", "ый", "ий", "их", "ых", "ую"};
	bool pokazatel = 0; //помогающий 
	if (its.find("2") != -1 && its.find("4") != -1) //ВСЕ СЛОВА, которые это имеют
	{
		bool pokazatel = 0;
		for (int i = 0; i < ends.size(); i++) if (message.find(ends[i]) != -1 && message.size() - message.find(ends[i]) == 2) pokazatel = 1;//если слово имеет концовку, или имеет эти буквы НО не в качестве концовки
		if (pokazatel == 0) its.erase(its.find('4'), 1); //если такой концовки у него нету типо, то удалить существительное
		//if (pokazatel == 0) cout << message << ": \t" << ShoCeTake(its) << endl;
	}

	//NEW: если есть причастие и глагол, то убрать глагол
	if (its.find("2") != -1 && its.find("3") != -1) //ВСЕ СЛОВА, которые это имеют
	{
		its.erase(its.find('3'), 1); //убираем глагол
	}
	
	//8
	if (its.find("8") != -1) //ВСЕ СЛОВА, которые это имеют
	{
		its = "8";
		//cout << message << ": \t" << ShoCeTake(its) << endl;
	}

	return its;
}
string WhatIsWord(string message, int num = 0)
{
	//определяет что это за слово предпочтительно
	//наречие > сущществительное & глагол

	//для окончания abc.size() - abc.find(".") = 1 - это проверка окончания
	//								обрати внимание: 1 - размер окончания
	string its = "";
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
	vector <string> a, b, c, d, e, f, g, h, m, d1, e1, c1;
	a = { "1", "ее", "ие", "ые", "ое", "ими", "ыми", "ей", "ий", "ый", "ой", "ем", "им", "ым", "ом", "его", "ого", "ему", "ому", "их", "ых", "ую", "юю", "ая", "яя", "ою", "ею" };
	b = { "2", "ивш", "ывш", "ующ", "ем", "нн", "вш", "ющ", "ущи", "ющи", "ящий", "щих", "щие", "ляя" };
	c = { "3", "ила", "ыла", "ена", "ейте", "уйте", "ите", "или", "ыли", "ей", "уй", "ил", "ыл", "им", "ым", "ен", "ило", "ыло", "ено", "ят", "ует", "у","уют", "ит", "ыт", "ены", "ить", "ыть", "ишь", "ую", "ю", "ла", "на", "ете", "йте", "ли", "й", "л", "ем", "н", "ло", "ет", "ют", "ны", "ть", "ешь", "нно", "ёт" , "лся", "лась", "лось"};
	c1 = { "3", "ждё" , "респект", "рэспект" , "помн"}; //глаголы, которые начинаются на ... 
	d = { "4", "телеф","центр","а", "ев", "ов", "ье", "иями", "ями", "ами", "еи", "ии", "и", "ией", "ей", "ой", "ий", "й", "иям", "ям", "ием", "ем", "ам", "ом", "о", "у", "ах", "иях", "ях", "ы", "ь", "ию", "ью", "ю", "ия", "ья", "я", "ок", "мва", "яна", "ровать", "ег", "ги", "га", "сть", "сти"};
	d1 = { "4" , "енд" , "энд" , "бред", "век", "вес", "чер", "тве", "ле", "шек", "сне", "ект", "ех"}; //определение иностранных слов, которые кончаются на "енд", как существительных
	e = { "5", "крч" ,"кст","кста","кстати","очень","нько","чно", "еко", "соко", "боко", "роко", "имо", "мно", "жно", "жко", "ело", "тно", "льно", "здо", "зко", "шо", "хо", "но" , "ёд", "днём", "ещё", "ще", "нно"};
	e1 = { "5", "где" , "вообщем", "очень", "вобщем"};
	f = { "6", "один", "два", "две", "три", "четыре", "пять", "шесть", "восемь", "девять", "десять", "перв", "втор", "трет", "четвер", "пят", "шестой", "седьм", "восьм", "девят", "десят", "трём"};
	//удалено слово "семь"
	g = { "7", "хм", "хз","сверх","более", "помнится", "менее", "очень", "крайне", "скоре", "некотор", "кажд", "други", "котор", "когд", "однак", "если", "чтоб", "хот", "смотря", "как", "также", "так", "зато", "что", "или", "потом", "эт", "тог", "тоже", "словно", "ежели", "кабы", "коли", "ничем", "чем"};
	h = { "8", "в", "на", "по", "из", "через" , "перед", "с","б", "к","без", "за","о", "ради", "близ", "с" ,"за" ,"между" ,"вне", "среди", "над", "для", "у", "до", "из-под", "под" , "при", "из", "из-за", "про", "кроме", "сквозь", "от" };
	m = { "9", "я", "мы", "ты", "вы", "он", "она", "оно", "они", "себя", "мой", "наш", "твой", "ваш","меня", "мои", "твои", "свой", "кто", "что", "какой", "каков", "который", "чей", "сколько", "этот", "тот", "такой", "таков", "столько", "сам", "самый", "весь", "вся", "всё", "все", "всякий", "каждый", "любой", "иной", "никто", "ничто", "никакой", "ничей", "никоторый", "некого", "нечего", "некто", "нечто", "некоторый", "некий", "несколько", "кто-то", "что-то", "сколько-нибудь", "какой-либо", "кое-что", "чем-то", "чемто", "нём", "себе", "тебе"};
	vector <vector <string>> arrender = {a,e, d1 };//в конце
	vector <vector <string>> arrbeguner = {g, f , e1, c1}; //в начале
	vector <vector <string>> arrfinded = { d }; //просто найдено
	vector <vector <string>> arr40procents = { b ,c }; // от 40ка процентов слова
	vector <vector <string>> arronlycopy = { h,m }; //только точное совпадение

	//ender
	for (int i = 0; i < arrender.size(); i++) //для каждого массива
	{
		for (int j = 1; j < arrender[i].size(); j++) //для каждого окончания
		{
			if (arrender[i][j] == message)
				its += arrender[i][0];
			if (message != arrender[i][j]) //если это вообще не это слово
				if (message.find(arrender[i][j]) != -1)
					if (message.size() - message.find(arrender[i][j]) == arrender[i][j].size())  
						if (its.find(arrender[i][0]) == -1 || num == 1) //если такое уже есть, или если разрешены повторения
							its += arrender[i][0]; //шо це таке? запишем!
		}
	}
	//begun
	for (int i = 0; i < arrbeguner.size(); i++) //для каждого массива
	{
		for (int j = 1; j < arrbeguner[i].size(); j++) //для каждого окончания
		{
			if (message != arrbeguner[i][j]) //если это вообще не это слово
				if (message.find(arrbeguner[i][j]) == 0) 
					if (its.find(arrbeguner[i][0]) == -1 || num == 1) //если такое уже есть, или если разрешены повторения
						its += arrbeguner[i][0]; //шо це таке? запишем!
		}
	}
	//find
	for (int i = 0; i < arrfinded.size(); i++) //для каждого массива
	{
		for (int j = 1; j < arrfinded[i].size(); j++) //для каждого окончания
		{
			if (message != arrfinded[i][j]) //если это вообще не это слово
				if (message.find(arrfinded[i][j]) != -1) 
					if (its.find(arrfinded[i][0]) == -1 || num == 1) //если такое уже есть, или если разрешены повторения
						its += arrfinded[i][0]; //шо це таке? запишем!
		}
	}
	//find40%
	for (int i = 0; i < arr40procents.size(); i++) //для каждого массива
	{
		for (int j = 1; j < arr40procents[i].size(); j++) //для каждого окончания
		{
			if (message != arr40procents[i][j]) //если это вообще не это слово
				if (message.find(arr40procents[i][j]) != -1 && message.find(arr40procents[i][j]) > message.size()*0.5) //если окончание там присутствует от 40ка процов
					if (its.find(arr40procents[i][0]) == -1 || num == 1) //если такое уже есть, или если разрешены повторения
						its += arr40procents[i][0]; //шо це таке? запишем!
		}
	}
	//copy
	for (int i = 0; i < arronlycopy.size(); i++) //для каждого массива
	{
		for (int j = 1; j < arronlycopy[i].size(); j++) //для каждого окончания
		{
			if (message == arronlycopy[i][j])
				if (its.find(arronlycopy[i][0]) == -1 || num == 1) //если такое уже есть, или если разрешены повторения
					its += arronlycopy[i][0]; //шо це таке? запишем!
		}
	}

	//смех
	string axax = "ахпжрпэфе-"; //буквы из которых состоит смех типо походу наверное
	bool axaxCONTROL = 0; //засекает отсутствие смеха

	if (clearWord(message) != "эх" && clearWord(message) != "эхх" && message.find("пар") == -1 && message.find("реп") == -1 && message.find("афера") == -1
		&& message.find("жара") == -1 && message.find("же") == -1 && message.size() != 1)   //проверка на смех проводиться знания того, что это не "эх" и тд
	{
		for (int i = 0; i < message.size(); i++)
		{
			if (axax.find(message[i]) == -1) axaxCONTROL = 1; //засек
			else if (message[i] == 'м' && message.find('а') == -1)  axaxCONTROL = 1;
		}
		if (axaxCONTROL == 0) return "0"; //возврат смеха в ответ
	}
	//азаза
	axax = "аз";
	for (int i = 0; i < message.size(); i++)
	{
		if (axax.find(message[i]) == -1) axaxCONTROL = 1; //засек
	}
	if (axaxCONTROL == 0 && message.size() != 1) return "0"; //возврат смеха в ответ


	if (its == "") its = "-1"; //не определило шота

	//ПОКА ЧТО ТАК
	its = AreYouSure(its, message);

	return its;
}
string IsItDEISTVIE(string message)
{
	string its = "";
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
	vector <string> a, b, c, d, e, f, g, h, m, d1, e1, c1;
	a = { "1", "ее", "ие", "ые", "ое", "ими", "ыми", "ей", "ий", "ый", "ой", "ем", "им", "ым", "ом", "его", "ого", "ему", "ому", "их", "ых", "ую", "юю", "ая", "яя", "ою", "ею" };
	b = { "2", "ивш", "ывш", "ующ", "ем", "нн", "вш", "ющ", "ущи", "ющи", "ящий", "щих", "щие", "ляя" };
	c = { "3", "ила", "ыла", "ена", "ейте", "уйте", "ите", "или", "ыли", "ей", "уй", "ил", "ыл", "им", "ым", "ен", "ило", "ыло", "ено", "ят", "ует", "у","уют", "ит", "ыт", "ены", "ить", "ыть", "ишь", "ую", "ю", "ла", "на", "ете", "йте", "ли", "й", "л", "ем", "н", "ло", "ет", "ют", "ны", "ть", "ешь", "нно", "ёт" , "лся" };
	c1 = { "3", "ждё" , "респект", "рэспект" , "помн" }; //глаголы, которые начинаются на ... 
	d = { "4", "телеф","центр","а", "ев", "ов", "ье", "иями", "ями", "ами", "еи", "ии", "и", "ией", "ей", "ой", "ий", "й", "иям", "ям", "ием", "ем", "ам", "ом", "о", "у", "ах", "иях", "ях", "ы", "ь", "ию", "ью", "ю", "ия", "ья", "я", "ок", "мва", "яна", "ровать", "ег", "ги", "га", "сть", "сти" };
	d1 = { "4" , "енд" , "энд" , "бред", "век", "вес", "чер", "тве", "ле", "шек", "сне", "ект", "ех" }; //определение иностранных слов, которые кончаются на "енд", как существительных
	e = { "5", "крч" ,"кст","кста","кстати","нько","чно", "еко", "соко", "боко", "роко", "имо", "мно", "жно", "жко", "ело", "тно", "льно", "здо", "зко", "шо", "хо", "но" , "ёд", "днём", "ещё", "ще", "нно" };
	e1 = { "5", "где" , "вообщем", "вобщем" };
	f = { "6", "один", "два", "две", "три", "четыре", "пять", "шесть", "восемь", "девять", "десять", "перв", "втор", "трет", "четвер", "пят", "шестой", "седьм", "восьм", "девят", "десят", "трём" };
	//удалено слово "семь"
	g = { "7", "хм", "хз","сверх","более", "помнится", "менее", "очень", "крайне", "скоре", "некотор", "кажд", "други", "котор", "когд", "однак", "если", "чтоб", "хот", "смотря", "как", "также", "так", "зато", "что", "или", "потом", "эт", "тог", "тоже", "словно", "ежели", "кабы", "коли", "ничем", "чем" };
	h = { "8", "в", "на", "по", "из", "через" , "перед", "с","б", "к","без", "за","о", "ради", "близ", "с" ,"за" ,"между" ,"вне", "среди", "над", "для", "у", "до", "из-под", "под" , "при", "из", "из-за", "про", "кроме", "сквозь", "от" };
	m = { "9", "я", "мы", "ты", "вы", "он", "она", "оно", "они", "себя", "мой", "наш", "твой", "ваш", "свой", "кто", "что", "какой", "каков", "который", "чей", "сколько", "этот", "тот", "такой", "таков", "столько", "сам", "самый", "весь", "вся", "всё", "все", "всякий", "каждый", "любой", "иной", "никто", "ничто", "никакой", "ничей", "никоторый", "некого", "нечего", "некто", "нечто", "некоторый", "некий", "несколько", "кто-то", "что-то", "сколько-нибудь", "какой-либо", "кое-что", "чем-то", "чемто", "нём", "себе", "тебе" };
	vector <vector <string>> arrender = { c};//в конце

	vector <vector <string>> arrbeguner = { g, f , e1, c1 }; //в начале
	vector <vector <string>> arrfinded = { d }; //просто найдено
	vector <vector <string>> arr40procents = { b }; // от 40ка процентов слова
	vector <vector <string>> arronlycopy = { h,m }; //только точное совпадение

	//определяем члены предложения
	
	//сначала пробуем действие, чтобы понять что было сделано (сказуемое)
		
	//ender
	for (int i = 0; i < arrender.size(); i++) //для каждого массива
	{
		for (int j = 1; j < arrender[i].size(); j++) //для каждого окончания
		{
			if (message.find(arrender[i][j]) != -1)
				if (message.size() - message.find(arrender[i][j]) == arrender[i][j].size())
					if (its.find(arrender[i][0]) == -1) //если такое уже есть, или если разрешены повторения
						its += arrender[i][0]; //шо це таке? запишем!
		}
	}

	//потом пробуем прилагательные(определения)
	//определяем обстоятельства (наречия)
	//определяем дополнение
	//и наконец существительное(подлежащее)

	return " ";
}
string WhatIsSentence(string message)
{
	vector <string> words = razdel_3(message);
	for (int i = 0; i < words.size(); i++)
	{
		;//
	}
	return " ";
}
void make_justTEXT()
{
	ofstream fileo; //для записи
	string message; //

	ifstream file("data.txt"); //открыть файл с массивом
	if (!file) //если файл не открылся
	{
		cout << "File is not open\n\n"; //оповестить об этом
	}
	else //если же файл таки открылся
	{
		cout << "File is open!\n\n"; //оповестить об этом
	}

	fileo.open("text.txt");
	while (!file.eof()) //пока не закончится файл
	{
		getline(file, message); //получить строку из файла
		message += " "; //чтобы не ломалось в конце

		if (message.find("\"text\": ") != -1 && message[13] != '\"') //если оно видит что это текст. А также если оно шарит что это не пустая строка (13й символ не ' " ')
		{
			//строка всегда начинается вроде на 12м символе
			message = message.substr(12, message.size() - 2 - 12); //сообщением становится вырезанный кусочек из всей "кодовой" строки.
			while (message.find("\\\"") != -1) message.erase(message.find("\\\""), 1); //удаляет все "\" у скобочек ---> "
			if (message.size() != 0 && clearWord(message).size()!= 0) //если размер мессайджа не ноль
			{
				//cout << message; //на выводе будет всякий бред, это на так страшно. Главное что в файл норм скопировало вроде
				fileo << message << "~"; //в файлик вывод
				//cout << endl; //консолька отступ
				fileo << endl; //файл отступ
			}
		}
	}
	fileo.close(); //закрыть файл 2
	file.close(); //закрыть файл 1
}
void clear_justTEXT()
{
	ofstream fileo("textcopy.txt");
	ifstream file("textansi.txt");
	if (!file) cout << "textansi is not found.";
	string mes;
	while (!file.eof())
	{
		getline(file, mes);
		//mes += " ";
		if (clearWord(mes).size() != 0)
		{
			fileo << mes << endl;
		}
	}
	fileo.close(); file.close();

	fileo.open("textansi.txt");
	file.open("textcopy.txt");
	while (!file.eof())
	{
		getline(file, mes);
	//	mes += " ";
		fileo << mes << endl;
	}
	fileo.close(); file.close();
	remove("textcopy.txt");
}
void countsentences()
{
	ofstream fileo("consts.txt"); //открывает файл конст

	ifstream file("textansi.txt"); //использует цельный текст
	string message; int how = 0; //переменные
	while (!file.eof()) //пока файл не окончится
	{
		getline(file, message); //брать строку
		message += ""; //скорее всего бесполезная строка
		if (clearWord(message) != "") //если там есть слова
		{
			for (int i = 0; i < message.size(); i++) //для каждого символа
			{
				if (message[i] == '~') //если он тильда
				{
					how++; //плюс к счётчику
					message.erase(i, 1); //убрать тильду
				}
			}
			how += razdel(message, '.').size() - 1; //посчитать раздел по точке, добавить количество предложений в счётчик, кроме того что мы уже посчитали по тильде
		}
	}
	file.close(); //закрываем файл
	fileo << "sentences:" << how << "~" << endl; //записываем значение
	fileo.close(); //закрываем файл



}
void make_sentences01()
{
	//ПЕРЕМЕННЫЕ//
	ofstream fileo; //для записи файл
	string message; //сообщение
	int counter = 0; // считалка записанных строк
	string indexis; //индекс строки
	string indexisreply; //индекс строк-тревелинга
	bool finder; // вспомогательная штука для реплаев, чтобы оно не реплаило абы что
	vector <string> arr_of_id; //массивчик со всеми индексами сообщений
	vector <string> arr_of_id2; //индексы сообщений которые ОТВЕЧАЮТ (на другое сообщение)
	vector <string> arr_of_idreplyies; //адреса на которые отвечают сообщения
	vector <string> arr_of_str; //массивчик со всеми сообщениями(пар. arr_of_id )

	///ОТКРЫТИЕ ФАЙЛА
	ifstream file("data.txt"); //открыть файл с массивом
	if (!file) //если файл не открылся
	{
		cout << "File is not open\n\n"; //оповестить об этом
	}
	else //если же файл таки открылся
	{
		cout << "File is open!\n\n"; //оповестить об этом
	}

	fileo.open("sentences.txt"); //файл для записи

	while (!file.eof()) //пока не закончится файл
	{
		getline(file, message); //получить строку из файла
		message += " "; //чтобы не ломалось в конце
		finder = 0;
		if (message.find("\"id\": ") != -1) //если оно видит что это индекс, то оно записывает его в массив
		{
			//строка всегда начинается вроде на 9м символе
			indexis = message.substr(9, message.size() - 2 - 9); //сообщением становится вырезанный кусочек из всей "кодовой" строки.
		}

		if (message.find("\"reply_to_message_id\": ") != -1) //если оно видит что это индекс, то оно записывает его в массив
		{
			//строка всегда начинается вроде на 9м символе
			indexisreply = message.substr(26, message.size() - 2 - 26); //сообщением становится вырезанный кусочек из всей "кодовой" строки.
			//cout << indexisreply << endl;
			finder = 1;
		}

		if (message.find("\"text\": ") != -1 && message[13] != '\"') //если оно видит что это текст. А также если оно шарит что это не пустая строка (13й символ не ' " ')
		{
			// СТРОКА --> СООБЩЕНИЕ //строка всегда начинается вроде на 12м символе
			message = message.substr(12, message.size() - 2 - 12); //сообщением становится вырезанный кусочек из всей "кодовой" строки.
			while (message.find("\\\"") != -1) message.erase(message.find("\\\""), 1); //удаляет все "\" у скобочек ---> "
			if (message.size() != 0) //если размер мессайджа не ноль
			{
				arr_of_str.push_back(message);
				arr_of_id.push_back(indexis);
				counter += 1;
				if (finder == 1)
				{
					arr_of_idreplyies.push_back(indexisreply); //добавляем в список адреса на которые отвечают сообщения
					arr_of_id2.push_back(indexis); //как раз индексы тех сообщений для предыдущего массива ^
				}
			}
		}
	}

	//vector <char> symbols = { '.' , '!', '?',',' }; //список символов, которые подскажут где стоит обрывать и копировать ответы
	for (int n = 0; n < counter - 1; n++) //для каждого слова, из arr_of_str (или arr_of_id)
	{


		fileo << arr_of_str[n] << "~" << "-----" << arr_of_str[n + 1] << "~" << endl; //заполняет файл текстом
			/*

			for (int j = 0; j < symbols.size(); j++) //для всех символов-разделитителей
			if (arr_of_str[n].find(symbols[j]) != -1) //если в месейдже есть точки
			{
				vector <string> razdel_of_sent = razdel(arr_of_str[n], symbols[j]); //давай объявим вектор , в котором каждое предложение отдельно
				if (razdel_of_sent.size() > 1) //если там больше 1го предложения конечно же (ВТОРАЯ ПРОВЕРКА)
				{
					for (int k = 0; k < razdel_of_sent.size() - 1; k++) //для каждого предложения
					{
						fileo << razdel_of_sent[k] << "~" << "-----" << razdel_of_sent[k + 1] << "~" << endl; //заполняет файл текстом копиями текста (отдельными предложениями)
					}
					fileo << razdel_of_sent[razdel_of_sent.size() - 1] << "~" << "-----" << arr_of_str[n + 1] << "~" << endl; //добавляет отдельно ответ на последнее предложение (тоже копия, но нада)
				}
			}
			*/
		//потом сносим все реплаи на это сообщение, если такие есть
		while (isThere(arr_of_id[n], arr_of_idreplyies) != -1) //если на этот пост уже обращались
		{
			// arr_of_id[n]		- индекс сообщения к которому обращения
			// arr_of_idreplyies[isThere(arr_of_id[n], arr_of_idreplyies)] - индекс сообщения к которому обращение (только в другой базе данных)
			// arr_of_id2[isThere(arr_of_id[n], arr_of_idreplyies)]	- индекс сообщения которое обращается(благодаря тому, что arr_of_id2 и arr_of_idreplyies ПАРАЛЕЛЬНЫ)
			// arr_of_str[isThere(arr_of_id2[isThere(arr_of_id[n], arr_of_idreplyies)], arr_of_id)]	- сообщение которое обращается


			if (arr_of_str[isThere(arr_of_id2[isThere(arr_of_id[n], arr_of_idreplyies)], arr_of_id)].size() > 0)
			{
				fileo << arr_of_str[n] << "~" << "-----" << arr_of_str[isThere(arr_of_id2[isThere(arr_of_id[n], arr_of_idreplyies)], arr_of_id)] << "~" << endl;
			}
			//а теперь сносим это сообщение из всех баз данных

			int a, c;
			a = isThere(arr_of_id2[isThere(arr_of_id[n], arr_of_idreplyies)], arr_of_id);
			c = isThere(arr_of_id[n], arr_of_idreplyies);
			arr_of_id2.erase(arr_of_id2.begin() + c);
			arr_of_idreplyies.erase(arr_of_idreplyies.begin() + c);
		}
	}

	fileo.close(); //закрыть файл 2
	file.close(); //закрыть файл 1

}
void add_values_words()
{
	set <string> words;
	int num = 0;

	ofstream fileo; //для записи
	string message; //

	ifstream file("textansi.txt"); //открыть файл с массивом
	if (!file) //если файл не открылся
	{
		cout << "File is not open\n\n"; //оповестить об этом
	}
	else //если же файл таки открылся
	{
		cout << "File is open!\n\n"; //оповестить об этом
	}

	fileo.open("words.txt");
	while (!file.eof()) //пока не закончится файл
	{
		getline(file, message); //получить строку из файла
		message += " "; //чтобы не ломалось в конце
		if (isCodeThere(message) == false) //не пускает внутрь базы С++ //ОЩУТИМО ЗАМЕДЛЯЕТ РАБОТУ ПРОГРАММЫ (((
		{
			vector <string> arr = razdel(message); //разделить строку на слова


			for (int i = 0; i < arr.size(); i++) //для каждого слова
			{
				if (isCensored(arr[i]) == false) //если в слове нет цензуры
					words.insert(clearWord(arr[i])); //очистка
			}
		}
	}
	for (set <string>::iterator iter = words.begin(); iter != words.end(); iter++)
	{
		num += 1;
		fileo << num << ")"<< "value:" << *iter << "~" << endl;
	}

	fileo.close(); //закрыть файл 2
	file.close(); //закрыть файл 1
}

void add_manners_words()
{
	string message;
	ifstream file("words.txt"); //открыть файл с массивом
	ofstream fileo("words_copy.txt"); //открыть файл с массивом
	if (!file) //если файл не открылся
	{
		cout << "File is not open\n\n"; //оповестить об этом
	}
	else //если же файл таки открылся
	{
		cout << "File is open!\n\n"; //оповестить об этом
	}

	while (!file.eof()) //пока не закончится файл
	{
		getline(file, message); //получить строку из файла
		if (message.find("mannerly:") == -1 && message.find(")") != -1) //если там ещё нет маннер
		{
			//if (message.size() != 0) message.erase(message.size() - 1, 1); //Если нужна читаемость в том файле words.txt , то лучше закоментируй эту строку(добавит пробельчик)
			fileo << message << "mannerly:" << 1 << "~" << endl;
		}
		else fileo << message << endl;
	}

	file.close(); //закрыть файл 1
	fileo.close(); //закрыть файл 2

	file.open("words_copy.txt"); //открыть файл с массивом
	fileo.open("words.txt"); //открыть файл с массивом
	if (!file) //если файл не открылся
	{
		cout << "File is not open\n\n"; //оповестить об этом
	}
	else //если же файл таки открылся
	{
		cout << "File is open!\n\n"; //оповестить об этом
	}

	while (!file.eof()) //пока не закончится файл
	{
		getline(file, message); //получить строку из файла
		message += " "; //чтобы не ломалось в конце
		fileo << message << endl;
	}

	file.close(); //закрыть файл 1
	fileo.close(); //закрыть файл 2
	remove("words_copy.txt");
}

void add_occurence_words()
{
	string message; string message2;

	//сбор всех слов
	vector <string> words; vector <int> wordsamount;
	ifstream file("words.txt"); //открыть файл с массивом
	if (!file) //если файл не открылся
	{
		cout << "File is not open\n\n"; //оповестить об этом
	}
	else //если же файл таки открылся
	{
		cout << "File is open!\n\n"; //оповестить об этом
	}
	while (!file.eof())
	{
		getline(file, message2); //строка с цельного текста
		if (message2 != "")
		{
			message = message2.substr(message2.find("value:") + 6);
			message.pop_back();
			words.push_back(message); //сбор слов из общей строки
			wordsamount.push_back(0);
		}
	}
	file.close(); //закрыть файл 1
	cout << words.size() << " words.size() \n";
	
	//создание цельного текста
	string text = " ";
	ifstream filep;  filep.open("textansi.txt");
	//сбор цельного текста из файла
	while (!filep.eof())
	{
		getline(filep, message2); //строка с цельного текста
		message2 += " ";
		text += message2;
	}
	filep.close();
	cout << "Made fullness text\n";
	
	vector <string> textallwords = razdel_clear_words(text);
	for (int i = 0; i < textallwords.size(); i++)
	{
		for (int j = 0; j < words.size(); j++)
		{
			if (textallwords[i] == words[j])
			{
				wordsamount[j]++;
				break;
			}
		}
	}
	cout << "Counted\n";
	
	//запись в файл-копию
	ofstream fileo("words_copy.txt"); //открыть файл с массивом
	for (int i = 0; i < words.size(); i++)
	{
		fileo << i << ")value:" << words[i] << "~ occurence:" << wordsamount[i] << "~\n";
	}
	fileo.close(); //закрыть файл 2

	//перепись
	remove("words.txt");
	rename("words_copy.txt", "words.txt");
}
void add_words_afbef_new()
{
	string message; string message2;

	//сбор всех слов            массив для слов после              массив для слов до
	vector <string> words; vector <vector <string>> wafter; vector <vector <string>> wefore; 
	vector <vector <int>> sentences; //тут хранятся индексы, которые указывают на номер предложения в текст-массиве
	vector <double> wstart, wend; //вектора где хранится количество раз, когда слово было первым, а потом результат нужно разделить на количество предложений у этого слова
	vector <vector <double>> sfreq; //тут хранятся результаты частоты слова в предложениях
	vector <vector <double>> words_d_after, words_d_before; vector <int> occurence;
	ifstream file("words.txt"); //открыть файл с массивом
	if (!file) //если файл не открылся
	{
		cout << "File is not open\n\n"; //оповестить об этом
	}
	else //если же файл таки открылся
	{
		cout << "File is open!\n\n"; //оповестить об этом
	}
	while (!file.eof())
	{
		getline(file, message2); //строка с цельного текста
		if (message2 != "")
		{
			message = message2.substr(message2.find("value:") + 6);
			message = message.substr(0, message.find('~'));
			words.push_back(message); //сбор слов из общей строки
			occurence.push_back(stoi(message2.substr(message2.find("occurence:") + 10).substr(0, message2.find('~'))));

			wafter.push_back({});
			wefore.push_back({});
			sentences.push_back({});
			wstart.push_back(0);
			wend.push_back(0);
			sfreq.push_back({});
			words_d_after.push_back({});
			words_d_before.push_back({});
		}
	}
	file.close(); //закрыть файл 
	cout << words.size() << " words.size() \n";

	//создание цельного текста
	string text = " ";
	ifstream filep;  filep.open("textansi.txt");
	//сбор цельного текста из файла
	while (!filep.eof())
	{
		getline(filep, message2); //строка с цельного текста
		message2 += " ";
		text += message2;
	}
	filep.close();
	cout << "Made fullness text\n";

	//Итог здесь: есть words где все слова. есть text где весь текст
	
	vector <string> alltext = razdel_3_more(text, { '!','.','~','?' });
	vector <vector <string>> alltext_bywords;
	for (int i = 0; i < alltext.size(); i++) alltext_bywords.push_back(razdel_clear_words(alltext[i])); 
	cout << "\nHade the vectors of text\n";



	//Итог: у нас есть все предложения как отдельный массив с предложениями, так и массив со словами в них
	int num;
	for (int i = 0; i < alltext_bywords.size(); i++)
	{
		for (int j = 0; j < alltext_bywords[i].size(); j++)
		{
			num = isThere(alltext_bywords[i][j], words); //номер найденного слова в базе слов
			//cout << alltext_bywords[i][j] << " " << num << endl;
			if (num != -1)
			{
				if (isThereInt(i, sentences[num]) == -1) {
														sentences[num].push_back(i); //записываем номер предложения где оно встретилось
														sfreq[num].push_back(1); //частота в предложениях
													} 
				else									sfreq[num][sfreq[num].size() - 1]++;
				if (alltext_bywords[i].size()!=j+1)		wafter[num].push_back(alltext_bywords[i][j + 1]); //записываем следующее слово
				else									wend[num]++; //слово последнее? +1 бал
				if (j!=0)								wefore[num].push_back(alltext_bywords[i][j - 1]); //записываем предыдущее слово
				else									wstart[num]++; //слово первое? +1 бал			
				if (j == 1)								wstart[num] += 0.625; //слово второе? +0.625
				if (j == alltext_bywords[i].size() - 2)	wend[num] += 0.625; //слово предпоследнее? +0.625
			}
		}
	}
	cout << "done.";

	//sfreq
	for (int i = 0; i < words.size(); i++)
	{
		for (int j = 0; j < sfreq[i].size(); j++)
		{
			sfreq[i][j] = (double)sfreq[i][j] / alltext_bywords[sentences[i][j]].size();
		}
	}

	ofstream fileo("wordscopy.txt");
	//подсчёты dbefore,dafter
	for (int k = 0; k < words.size(); k++)
	{
		//wordsafter
		if (wafter[k].size() != 0)
		{
			for (int i = 0; i < wafter[k].size(); i++) //для каждого слова
			{
				double counter = 1;
				for (int j = i + 1; j < wafter[k].size() - 1; j++) //и всех последующих
				{
					if (clearWord(wafter[k][i]) == clearWord(wafter[k][j])) //если находит совпадение
					{
						wafter[k].erase(wafter[k].begin() + j); //убрали этот элемент значит
						j--;//чтобы не перескакивало
						counter += 1;//добавляем в статистику циферку
					}
				}
				words_d_after[k].push_back(counter);//создаём ячейку под число
			}

			//сортировка
			double buff; // для временного хранения значения, при перезаписи
			string sbuff; // для временного хранения значения, при перезаписи
			for (int i = 0; i < words_d_after[k].size() - 1; i++) // 
			{
				for (int j = words_d_after[k].size() - 1; j > i; j--)
				{
					if (words_d_after[k][j] > words_d_after[k][j - 1])
					{
						buff = words_d_after[k][j - 1];
						sbuff = wafter[k][j - 1];
						words_d_after[k][j - 1] = words_d_after[k][j];
						wafter[k][j - 1] = wafter[k][j];
						words_d_after[k][j] = buff;
						wafter[k][j] = sbuff;
					}
				}
			}
			//ревёрс массива

			//очистка, чтобы осталось только 15 элементов максимум
			while (wafter[k].size() > 15)
			{
				wafter[k].erase(wafter[k].begin() + 15);
				words_d_after[k].erase(words_d_after[k].begin() + 15);
			}	//очистка элемента
			words_d_after[k] = balanceperc(words_d_after[k]);//перевод в систему до 1-го
		}

		//wordsbefore
		if (wefore[k].size() != 0)
		{
			for (int i = 0; i < wefore[k].size(); i++) //для каждого слова
			{
				double counter = 1;
				for (int j = i + 1; j < wefore[k].size() - 1; j++) //и всех последующих
				{
					if (clearWord(wefore[k][i]) == clearWord(wefore[k][j])) //если находит совпадение
					{
						cout << "Нашло.";
						wefore[k].erase(wefore[k].begin() + j); //убрали этот элемент значит
						j--;//чтобы не перескакивало
						counter += 1;//добавляем в статистику циферку
					}
				}
				words_d_before[k].push_back(counter);//создаём ячейку под число
			}

			//сортировка
			double buff; // для временного хранения значения, при перезаписи
			string sbuff; // для временного хранения значения, при перезаписи
			for (int i = 0; i < words_d_before[k].size() - 1; i++) // 
			{
				for (int j = words_d_before[k].size() - 1; j > i; j--)
				{
					if (words_d_before[k][j] > words_d_before[k][j - 1])
					{
						buff = words_d_before[k][j - 1];
						sbuff = wefore[k][j - 1];
						words_d_before[k][j - 1] = words_d_before[k][j];
						wefore[k][j - 1] = wefore[k][j];
						words_d_before[k][j] = buff;
						wefore[k][j] = sbuff;
					}
				}
			}

			//очистка, чтобы осталось только 15 элементов максимум
			while (wefore[k].size() > 15)
			{
				wefore[k].erase(wefore[k].begin() + 15); words_d_before[k].erase(words_d_before[k].begin() + 15); //очистка элемента
			}
			words_d_before[k] = balanceperc(words_d_before[k]); //перевод в систему до 1-го
		}


		//запись
		if (sentences[k].size()!=0)
		fileo << k << ")value:" << words[k] << "~ occurence:" << occurence[k] << "~"
			<< " f_beginner:" << wstart[k] / sentences[k].size() << "~"
			<< " f_ender:" << wend[k] / sentences[k].size() << "~"
			<< " sfreq:" << average(sfreq[k]) << "~"
			<< " wordsafter:";
		else 
			fileo << k << ")value:" << words[k] << "~ occurence:" << occurence[k] << "~"
			<< " f_beginner:" << "~"
			<< " f_ender:"  << "~"
			<< " sfreq:" << average(sfreq[k]) << "~"
			<< " wordsafter:";
		for (int i = 0; i < wafter[k].size(); i++)
		{
			fileo << wafter[k][i]; if (i != wafter[k].size() - 1) fileo << ",";
		}
		fileo << "~" << " words_d_after:";
		for (int i = 0; i < words_d_after[k].size(); i++)
		{
			fileo << words_d_after[k][i]; if (i != words_d_after[k].size() - 1) fileo << ",";
		}
		fileo << "~" << " wordsbefore:";
		for (int i = 0; i < wefore[k].size(); i++)
		{
			fileo << wefore[k][i]; if (i != wefore[k].size() - 1) fileo << ",";
		}
		fileo << "~" << " words_d_before:";
		for (int i = 0; i < words_d_before[k].size(); i++)
		{
			fileo << words_d_before[k][i]; if (i != words_d_before[k].size() - 1) fileo << ",";
		}
		fileo << "~" << endl;
		fileo << "sentences:" << endl;
		for (int i = 0; i < sentences[k].size(); i++) fileo << "-" << alltext[sentences[k][i]] << endl;
		fileo << endl;
	}
	fileo.close();
	cout << "wrote\n";
	remove("words.txt");
	rename("wordscopy.txt", "words.txt");
}
void add_words_af_bef_words()
{
	int num = 0;

	ifstream file("words.txt"); //отсюда брать слова
	ofstream fileo("words_copy.txt"); //открыть файл с массивом
	ifstream filep; //получение цельного текста ("textansi.txt")
	ifstream consts("consts.txt");

	string message_copyofstart; //для поддержания штанов и сохранения месайджа из файла со словами
	string message; //переменная для вызова строки иного файла
	//создание цельного текста
	string text = " ";

	//получение количества предложений
	getline(consts, message);
	message = message.substr(message.find("sentences:") + 10);//начинаем строку от параметра
	int sentences_counter = stoi(message.substr(0, message.find("~"))); //получаем значений до знака "~"
	consts.close();

	double f_beginner_counter; //как часто бывало первыми двумя словами (позже)/общее количество предложений
	double f_ender_counter; ////как часто бывало последними двумя словами (позже)/общее количество предложений

	double sfreq;
	double counter_ofwordin_sentence; //считалка НУЖНОГО слова в предложении
	//size of array is razdel(message).size(); считалка всех слов
	vector <double> arrofslash; //сюда записываем все результаты деления слова в предложении, а потом отсюда найдём аварейдж
	vector <string> sentences; //сюда просто складывай предложения в которых встречалось слово

	vector <string> wordsafter; //сюда слова(первые 2 слова после ворда)
	vector <double> words_d_after; //сюда позже цифры(а ещё позже их сортировка паралельно-связанная типо)
	vector <string> wordsbefore; //аналогично
	vector <double> words_d_before; //аналогично

		//прогон по файлу со словами
	while (!file.eof()) //для всех слов
	{
		sentences.clear(); //очищаем массив с предложениями для каждого нового слова
		wordsafter.clear(); wordsbefore.clear(); words_d_after.clear(); words_d_before.clear(); arrofslash.clear();

		getline(file, message); //строка со словом
		message += " ";
		message_copyofstart = message.substr(0, message.rfind("~") + 1) + " ";
		if (message.find("value:") != -1) //если там вообще есть слово
		{
			string word = message.substr(message.find("value:") + 6, message.find("~") - 6 - message.find("value:")); //"видит" слово

			//прогон по файлу с цельным текстом
			filep.open("textansi.txt");
			f_beginner_counter = 0; f_ender_counter = 0; //обнуление значений для конкретно этого слова
			while (!filep.eof())
			{
				counter_ofwordin_sentence = 0; //обнуление кунтера для каждой строки
				getline(filep, message); //строка с цельного текста
				message += " ";
				if (clearWord(message).find(word) != -1) //чтобы лишний раз не перенапрягать коммандами комп, пусть для начала проверит предложение на наличие такого слова вовсе
				{
					//получение параметров узнаваемости слов в начале или в конце
					vector <string> arr = razdel(message);
					if (arr.size() != 0) //для всех строк, чьё количество в словах НЕ ноль
					{
						if (clearWord(arr[0]) == word) f_beginner_counter++; //если первое слово такое же как в условии то, плюсик ему в начало
						if (arr.size() > 1) if (clearWord(arr[1]) == word) f_beginner_counter++; //если второе слово такое же как в условии то, плюсик ему в начало
						if (clearWord(arr[arr.size() - 1]) == word) f_ender_counter++; //если последнее слово совпало, то плюсик ему в конец
						if (arr.size() > 1) if (clearWord(arr[arr.size() - 2]) == word) f_ender_counter++;//если предпоследнее слово совпало, то плюсик ему в конец
					}
					for (int i = 0; i < arr.size(); i++) if (clearWord(arr[i]) == word)  //если оно находит здесь это слово
					{
						counter_ofwordin_sentence++;//найти все совпадения со словом
						//wordsafter+
						if (i != arr.size() - 1) //если i это не последнее слово типоу здесь
						{
							arr[i];
							if (clearWord(arr[i + 1]).size() != 0) wordsafter.push_back(clearWord(arr[i + 1])); //добавить слово после него
							//if (i != arr.size() - 2) if (clearWord(arr[i + 2]).size() != 0) wordsafter.push_back(clearWord(arr[i + 2])); //и не предпоследнее
						}
						//wordsbefore+
						if (i != 0) //если i это не первое слово типоу здесь
						{
							if (clearWord(arr[i - 1]).size()!=0) wordsbefore.push_back(clearWord(arr[i - 1])); //добавить слово перед ним
							//if (i != 1) if (clearWord(arr[i - 2]).size() != 0) wordsbefore.push_back(clearWord(arr[i - 2])); //и не второе слово
						}
					}
					if (counter_ofwordin_sentence > 0) //если это слово здесь обнаружено (возможно бесполезная проверка)
					{
						sentences.push_back(message); //то в массив предложений мы добавляем это предложение
						arrofslash.push_back(counter_ofwordin_sentence / arr.size()); //а в массив соотношений добавляем соотношение этого слова к количеству слов в предложении
					}
				}

			}
			filep.close();
			//вот тут файл с цельным текстом закрывается

			//расчёт среднего значения sfreq
			double sum = 0;
			for (int i = 0; i < arrofslash.size(); i++) sum += arrofslash[i];
			sfreq = sum / arrofslash.size();

			//убрать одинковые сентенсы
			for (int i = 0; i < sentences.size(); i++) //для каждого слова
			{
				//убрал снизу "-1", мб ошибку вызовет типо
				for (int j = i + 1; j < sentences.size(); j++) //и всех последующих
				{
					if (clearWord(sentences[i]) == clearWord(sentences[j])) //если находит совпадение
					{
						sentences.erase(sentences.begin() + j); //убрали этот элемент значит
						j--;//чтобы не перескакивало
					}
				}
			}

			//wordsafter
			if (wordsafter.size() != 0)
			{
				for (int i = 0; i < wordsafter.size(); i++) //для каждого слова
				{
					double counter = 1;
					for (int j = i + 1; j < wordsafter.size() - 1; j++) //и всех последующих
					{
						if (clearWord(wordsafter[i]) == clearWord(wordsafter[j])) //если находит совпадение
						{
							wordsafter.erase(wordsafter.begin() + j); //убрали этот элемент значит
							j--;//чтобы не перескакивало
							counter += 1;//добавляем в статистику циферку
						}
					}
					words_d_after.push_back(counter);//создаём ячейку под число
				}
				
				//сортировка
				double buff; // для временного хранения значения, при перезаписи
				string sbuff; // для временного хранения значения, при перезаписи
				for (int i = 0; i < words_d_after.size() - 1; i++) // 
				{
					for (int j = words_d_after.size() - 1; j > i; j--)
					{
						if (words_d_after[j] > words_d_after[j - 1])
						{
							buff = words_d_after[j - 1];
							sbuff = wordsafter[j - 1];
							words_d_after[j - 1] = words_d_after[j];
							wordsafter[j - 1] = wordsafter[j];
							words_d_after[j] = buff;
							wordsafter[j] = sbuff;
						}
					}
				}
				//ревёрс массива

				//очистка, чтобы осталось только 15 элементов максимум
				while (wordsafter.size() > 15) 
				{
					wordsafter.erase(wordsafter.begin() + 15); 
					words_d_after.erase(words_d_after.begin() + 15);
				}	//очистка элемента
				words_d_after = balanceperc(words_d_after);//перевод в систему до 1-го
			}

			//wordsbefore
			if (wordsbefore.size() != 0)
			{
				for (int i = 0; i < wordsbefore.size(); i++) //для каждого слова
				{
					double counter = 1;
					for (int j = i + 1; j < wordsbefore.size() - 1; j++) //и всех последующих
					{
						if (clearWord(wordsbefore[i]) == clearWord(wordsbefore[j])) //если находит совпадение
						{
							cout << "Нашло.";
							wordsbefore.erase(wordsbefore.begin() + j); //убрали этот элемент значит
							j--;//чтобы не перескакивало
							counter += 1;//добавляем в статистику циферку
						}
					}
					words_d_before.push_back(counter);//создаём ячейку под число
				}
				
				//сортировка
				double buff; // для временного хранения значения, при перезаписи
				string sbuff; // для временного хранения значения, при перезаписи
				for (int i = 0; i < words_d_before.size() - 1; i++) // 
				{
					for (int j = words_d_before.size() - 1; j > i; j--)
					{
						if (words_d_before[j] > words_d_before[j - 1])
						{
							buff = words_d_before[j - 1];
							sbuff = wordsbefore[j - 1];
							words_d_before[j - 1] = words_d_before[j];
							wordsbefore[j - 1] = wordsbefore[j];
							words_d_before[j] = buff;
							wordsbefore[j] = sbuff;
						}
					}
				}

				//очистка, чтобы осталось только 15 элементов максимум
				while (wordsbefore.size() > 15)
				{
					wordsbefore.erase(wordsbefore.begin() + 15); words_d_before.erase(words_d_before.begin() + 15); //очистка элемента
				}
				words_d_before = balanceperc(words_d_before); //перевод в систему до 1-го
			}

			fileo << message_copyofstart << "f_beginner:" << f_beginner_counter / sentences_counter << "~"
				<< " f_ender:" << f_ender_counter / sentences_counter << "~"
				<< " sfreq:" << sfreq << "~"
				<< " wordsafter:";
			for (int i = 0; i < wordsafter.size(); i++) 
			{
				fileo << wordsafter[i]; if (i != wordsafter.size() - 1) fileo << ",";
			}
			fileo << "~" << " words_d_after:";
			for (int i = 0; i < words_d_after.size(); i++) 
			{
				fileo << words_d_after[i]; if (i != words_d_after.size() - 1) fileo << ",";
			}
			fileo << "~" << " wordsbefore:";
			for (int i = 0; i < wordsbefore.size(); i++) 
			{
				fileo << wordsbefore[i]; if (i != wordsbefore.size() - 1) fileo << ",";
			}
			fileo << "~" << " words_d_before:";
			for (int i = 0; i < words_d_before.size(); i++)
			{
				fileo << words_d_before[i]; if (i!= words_d_before.size()-1) fileo << ",";
			}
			fileo << "~" << endl;
			fileo << "sentences:" << endl;
			for (int i = 0; i < sentences.size(); i++) fileo << "-" << sentences[i] << endl;
			fileo << endl;
		}
		num++;
		cout << num << ") Done!" << endl;
	}
	file.close(); //закрыть файл 1
	fileo.close(); //закрыть файл 2

	
	////////////////////КОПИРОВАНИЕ////////////////////////
	file.open("words_copy.txt"); //открыть файл с массивом
	fileo.open("words.txt"); //открыть файл с массивом
	if (!file) //если файл не открылся
	{
		cout << "File is not open\n\n"; //оповестить об этом
	}
	else //если же файл таки открылся
	{
		cout << "File is open!\n\n"; //оповестить об этом
	}
	//копия
	while (!file.eof()) //пока не закончится файл
	{
		getline(file, message); //получить строку из файла
		//message += " "; //чтобы не ломалось в конце
		fileo << message << endl;
	}

	file.close(); //закрыть файл 1
	fileo.close(); //закрыть файл 2
	remove("words_copy.txt");
	
}
vector <double> get_status_A()
{
	cout << "wait near 5 minutes\nmaking statuses now\n...\n\n\n";
	vector <string> value;
	vector <double> status;
	vector <int> crazy;
	vector <double> f_beginner;
	vector <double> f_ender;
	vector <int> occurrence;
	vector <int> canchange; //сколько раз можно менять настроение слова "лавинами"
	// (изначально было 3 типа)7 "паралельных" вектора, для записи значений слов

	int smilenedovolen = 0;
	double koef1 = 1; //влияние смайлика

	string message;
	string messagehelper;
	vector <vector <int>> bufferofmesssints; //буфер для влияние смайлика "-_-", с номерами слов в векторах, которые просто оказались рядом типо
	ifstream file("words.txt");

	//уже нет лол
	//!!!!!!!!!!!-ПЕРЕД ИСПОЛЬЗОВАНИЕМ ЭТОЙ КОМАНДЫ ---> Стоит вручную внести значения status некоторых слов -!!!!!!!!!!!!!!!! (мы прописали для этого отдельный код уже :) )
	//уже нет лол
	
	//получение базы слов их статусов и крейзи-статусов
	while (!file.eof())
	{
		getline(file, message);

		if (message.find("value:") != -1) //если там вообще есть слово
		{
			//value
			value.push_back(message.substr(message.find("value:") + 6, message.find("~") - 6 - message.find("value:"))); // добавляем слово в базу

			//status
			if (message.find("status:") == -1) status.push_back(5);// добавляем нейтральный status в базу
			else
			{
				messagehelper = message.substr(message.find("status:") + 7);//от статуса
				messagehelper = messagehelper.substr(0, messagehelper.find("~"));//до ~
				if (messagehelper.find('.') != -1) messagehelper[messagehelper.find('.')] = ','; //решает проблему с тем, что при смене языка, stod вместо "." воспринимает как разделитель ","
				if (messagehelper.size() != 0) status.push_back(stod(messagehelper)); // добавляем status в базу
				else status.push_back(5);// добавляем нейтральный status в базу
			}

			//crazy
			if (message.find("crazy:") == -1) crazy.push_back(0);// добавляем нейтральный crazy в базу
			else
			{
				messagehelper = message.substr(message.find("crazy:") + 6);//от крейзи
				messagehelper = messagehelper.substr(0, messagehelper.find("~"));//до ~
				if (messagehelper.size() != 0) crazy.push_back(stod(messagehelper)); // добавляем crazy в базу
				else crazy.push_back(0);// добавляем нейтральный crazy в базу
			}

			//f_beginner
			if (message.find("f_beginner:") == -1) f_beginner.push_back(0);// добавляем нейтральный crazy в базу
			else
			{
				messagehelper = message.substr(message.find("f_beginner:") + 11);//от крейзи
				messagehelper = messagehelper.substr(0, messagehelper.find("~"));//до ~
				if (messagehelper.find('.') != -1) messagehelper[messagehelper.find('.')] = ','; //решает проблему с тем, что при смене языка, stod вместо "." воспринимает как разделитель ","
				if (messagehelper.size() != 0) f_beginner.push_back(stod(messagehelper)); // добавляем crazy в базу
				else f_beginner.push_back(0);// добавляем нейтральный crazy в базу
			}

			//f_ender
			if (message.find("f_ender:") == -1) f_ender.push_back(0);// добавляем нейтральный crazy в базу
			else
			{
				messagehelper = message.substr(message.find("f_ender:") + 8);//от крейзи
				messagehelper = messagehelper.substr(0, messagehelper.find("~"));//до ~
				if (messagehelper.find('.') != -1) messagehelper[messagehelper.find('.')] = ','; //решает проблему с тем, что при смене языка, stod вместо "." воспринимает как разделитель ","
				if (messagehelper.size() != 0) f_ender.push_back(stod(messagehelper)); // добавляем crazy в базу
				else f_ender.push_back(0);// добавляем нейтральный crazy в базу
			}
			//occurrence
			if (message.find("occurrence:") == -1) occurrence.push_back(0);// добавляем нейтральный crazy в базу
			else
			{
				messagehelper = message.substr(message.find("occurrence:") + 11);//от крейзи
				messagehelper = messagehelper.substr(0, messagehelper.find("~"));//до ~
				if (messagehelper.size() != 0) occurrence.push_back(stoi(messagehelper)); // добавляем crazy в базу
				else occurrence.push_back(0);// добавляем нейтральный crazy в базу
			}
			//canchange
			canchange.push_back(0); //добавим нулей всемк
		}
	}
	file.close();
	//сейчас в памяти все слова и их значения в статусах и крейзах





	//расчёт средних фбегиннеров и фендеров и встречаемости
	double df_beginner = 0; //средние значения начал типо
	double df_ender = 0;
	double df_occurrence = 0;
	for (int i = 0; i < f_beginner.size(); i++)
	{
		df_beginner += f_beginner[i];
		df_ender += f_ender[i];
		df_occurrence += occurrence[i];
	}
	df_beginner /= f_beginner.size();
	df_ender /= f_ender.size();
	df_occurrence /= occurrence.size();

	fstream consts("consts.txt");
	consts << "f_beginner_average:" << df_beginner << endl;
	consts << "f_ender_average:" << df_ender << endl;
	consts << "occurrence_average:" << df_occurrence << endl;
	consts.close();




	////////////////// оценка слов ///////////////////

	//теперь мы ищем слова с "плохим" и "хорошим" "вайбом"
	int nums = 0; //считалка строк
	file.open("textansi.txt"); //открытие цельного текста
	while (!file.eof())
	{
		nums++;
		getline(file, message); //строка
		message += " ";//для того чтобы не ломалось при "разделе"
	//	if (nums % 1000 == 0) cout << message << endl; //каждую сотую строку выводить
		vector <string> arr = razdel(message); //массив со словами
		vector <string> arrclean; //те же слова, только "чистые"
		vector <int> arrcleanint; //массив где хранятся индексы на эти слова в векторах
		int wordindex;
		for (int i = 0; i < arr.size(); i++) if (clearWord(arr[i]) != "")
		{
			wordindex = isThere(clearWord(arr[i]), value);
			if (wordindex != -1)
			{
				arrclean.push_back(clearWord(arr[i]));
				arrcleanint.push_back(wordindex); //сохраним индекс слова
			}
		}

		//буферизация
		bufferofmesssints.push_back(arrcleanint);
		if (bufferofmesssints.size() > 3) { bufferofmesssints.erase(bufferofmesssints.begin()); } //если в буфере окажется больше двух элементов, то мы убираем первый член
		//(тут учитывается что иногда попадёт и этот смайл потому оно будет считать и эту строку типо)


/////ВЛИЯНИЕ////

		//влияние 3 скобочки типо)))
		if (message.find(")))") != -1) for (int i = 0; i < arrcleanint.size(); i++) if (status[arrcleanint[i]] < 8) status[arrcleanint[i]] *= 1.45;
		//влияние 2 скобочки типо))
		else if (message.find("))") != -1) for (int i = 0; i < arrcleanint.size(); i++) if (status[arrcleanint[i]] < 8) status[arrcleanint[i]] *= 1.4;
		//влияние смайлика :)
		else if (message.find(":)") != -1) for (int i = 0; i < arrcleanint.size(); i++) status[arrcleanint[i]] *= 1.35;
		//влияние скобочки в конце предложений коротких типо)
		else if (arr[arr.size() - 1].find(")") != -1) for (int i = 0; i < arrcleanint.size(); i++) status[arrcleanint[i]] *= 1.3;

		//влияние точки в конце предложений коротких типо
		if (arr.size() < 10 && arr[arr.size() - 1].find(".") != -1) for (int i = arrcleanint.size() - 1; i >= 0; i--) status[arrcleanint[i]] *= 0.95;

		//влияние скобочки в конце предложений коротких типо(
		if (arr[arr.size() - 1].find("(") != -1) for (int i = arrcleanint.size() - 1; i >= 0; i--) if (status[arrcleanint[i]] < 8) status[arrcleanint[i]] *= 0.9;

		if (message.find("не") != -1)//влияние слова нет на окружающую среду
		{
			for (int k = 0; k < arrcleanint.size(); k++)  status[arrcleanint[k]] *= 0.9; //предыдущие слова тоже дебяфятся
			for (int k = 0; k < bufferofmesssints.size(); k++) for (int l = 0; l < bufferofmesssints[k].size(); l++)  status[bufferofmesssints[k][l]] *= 0.975; //предыдущие слова тоже дебяфятся
		}

		//непремечательные сообщения стремятся к 5 
		//логика: в непремечательных сообщениях "крутые" слова не используются
		if (message.find("не") == -1 && message.find(".") == -1 && message.find("!") == -1 && message.find("(") == -1 && message.find(")") == -1) //если ничем не выделяется
			for (int i = 0; i < arrcleanint.size(); i++)
			{
				if (status[arrcleanint[i]] > 6) status[arrcleanint[i]] = specaverage(status[arrcleanint[i]], status[arrcleanint[i]] - 3.6); //то с девяток спускаем на середину
				else if (status[arrcleanint[i]] < 4) status[arrcleanint[i]] = specaverage(status[arrcleanint[i]], status[arrcleanint[i]] + 3.6); //то с единиц поднимаем на середину
			}


		//"плохие" слова 
		vector <string> badwords{ "re"};
		for (int i = 0; i < arrclean.size(); i++) for (int f = 0; f < badwords.size(); f++) if (arrclean[i].find(badwords[f]) != -1 && canchange[arrcleanint[i]] < 2) status[arrcleanint[i]] *= 0.65;  //они априори единицы
		else if (value[arrcleanint[i]][0] == 'у' && value[arrcleanint[i]][1] == 'ч')status[arrcleanint[i]] *= 0.65; //слова связанные с учёбой

		//"хорошие" слова 
		vector <string> goodwords{ "супер" };
		for (int i = 0; i < arrclean.size(); i++) for (int f = 0; f < goodwords.size(); f++) if (arrclean[i].find(goodwords[f]) != -1 && canchange[arrcleanint[i]] < 2) status[arrcleanint[i]] *= 1.27; //они априори единицы

		/////ЭКСПЕРЕМЕНТАЛЬНО/////
		//влияние 2х слов в предложении
		if (arrclean.size() == 2) for (int k = 0; k < arrcleanint.size(); k++) status[k] *= 0.95;

		/////ЭКСПЕРЕМЕНТАЛЬНО/////
		//влияние 6 слов в предложении
		if (arrclean.size() == 6) for (int k = 0; k < arrcleanint.size(); k++) status[k] *= 0.98;

		//влияние знака восклицания 	//тест влияния восклицательного знака === после 5 + 0.5 === до -0.5
		if (message.find("!") != -1) for (int i = 0; i < arrcleanint.size(); i++)
		{
			if (status[arrcleanint[i]] >= 5)status[arrcleanint[i]] += 0.5;
			else status[arrcleanint[i]] -= 0.5;
		}

		//отсюда вырезаны "лавины"
		//отсюда вырезаны crazy

	}
	file.close();
	//сейчас в памяти разово изменённые значения
	//вывод 1
	//for (int i = 0; i < value.size(); i++) if (status[i] > 9) status[i] = 9; else if (status[i] < 1)status[i] = 1; //уравнялка
	//for (int i = 0; i < value.size(); i++)  if (status[i] > 7) cout << value[i] << ":\t" << status[i] <<endl;//<< "\t::\t" << crazy[i] << endl; //вывод
	//cout << endl << endl << "\\\\\\\\\\\\\\\\\\\\\ < 3 \\\\\\\\\\\\\\\\\\\\\\" << endl;
	//for (int i = 0; i < value.size(); i++)  if (status[i] < 3) cout << value[i] << ":\t" << status[i] << endl;//<< "\t::\t" << crazy[i] << endl; //вывод

	//cout << "\n\n\n\n\t---\n\n\n\n";






	////////////////// "лавины" ///////////////////

	nums = 0;
	file.open("textansi.txt"); //открытие цельного текста
	while (!file.eof())
	{
		nums++;
		getline(file, message); //строка
		message += " ";//для того чтобы не ломалось при "разделе"
		if (nums % 1000 == 0) cout << message << endl; //каждую сотую строку выводить
		vector <string> arr = razdel(message); //массив со словами
		vector <string> arrclean; //те же слова, только "чистые"
		vector <int> arrcleanint; //массив где хранятся индексы на эти слова в векторах
		int wordindex;
		for (int i = 0; i < arr.size(); i++) if (clearWord(arr[i]) != "")
		{
			wordindex = isThere(clearWord(arr[i]), value);
			if (wordindex != -1)
			{
				arrclean.push_back(clearWord(arr[i]));
				arrcleanint.push_back(wordindex); //сохраним индекс слова
			}
		}

		//буферизация
		bufferofmesssints.push_back(arrcleanint);
		if (bufferofmesssints.size() > 3) { bufferofmesssints.erase(bufferofmesssints.begin()); } //если в буфере окажется больше двух элементов, то мы убираем первый член
		//(тут учитывается что иногда попадёт и этот смайл потому оно будет считать и эту строку типо)


		//коефициенты смайлика типа
		koef1 = 1;
		if (smilenedovolen != 0)
		{
			koef1 = 0.95;
			smilenedovolen--;
		}

		//влияние предыдущей строки
		int buffkef = 0; int averhelp = 0;
		if (bufferofmesssints.size() != 0) for (int l = 0; l < bufferofmesssints.size(); l++)
			if (bufferofmesssints[l].size() != 0)
				for (int d = 0; d < bufferofmesssints[l].size() - 1; d++)
				{
					buffkef += status[bufferofmesssints[l][d]];
					averhelp++;
				}
		if (averhelp != 0)
		{
			if (buffkef / averhelp >= 7) koef1 *= 1.05;
			if (buffkef / averhelp <= 3) koef1 *= 0.95;
		}

		//лавиныыы
		for (int i = 0; i < arrclean.size(); i++)
		{

			//	Итак сейчас будут существовать 2 индекса:
			//	i - индекс по предложению,
			//	j - индекс по предложению для окружающих слов,

			if (status[arrcleanint[i]] >= 7 || status[arrcleanint[i]] <= 2)//если статус достаточно высок чтобы начать изменения окружающей среды
			{
				//меняем статусы окружающих слов

				//слова ДО этого слова:
				int j = i;
				while (j != 0)
				{
					j--;//это индекс слова перед тем что меняет окружение //j=i-1
					if (occurrence[arrcleanint[j]] < df_occurrence * 1.5 && canchange[arrcleanint[j]] < 2) //если оно встречается не часто
					{
						status[arrcleanint[j]] = specaverage(status[arrcleanint[j]], status[arrcleanint[j + 1]]) * koef1;//находит новое значение муда для этого словца)
						canchange[arrcleanint[j]]++;
					}
				}
				//слова после этого слова:
				j = i;
				while (j != arrclean.size() - 1)
				{
					j++;//это индекс слова перед тем что меняет окружение        //даёт возможность меняться до 2х раз слову типа
					if (occurrence[arrcleanint[j]] < df_occurrence * 1.5 && canchange[arrcleanint[j]] < 2) //если оно встречается не часто
					{
						status[arrcleanint[j]] = specaverage(status[arrcleanint[j]], status[arrcleanint[j - 1]]) * koef1;
						canchange[arrcleanint[j]]++;
					}
				}
				break; //Решает эту "проблему" - (ЭТОТ КОД ПОЛУЧАЕТСЯ ДЛЯ КАЖДОГО СЛОВА ДЕЛАЕТ "лавину", А НЕ ДЛЯ ОДНОГО)
			}
		}


		//влияние смайлика на оценку слов
		if (message.find("-_-") != -1)
		{
			smilenedovolen = 3; //если находит смайлик то начинается неприятное влияние на окружающую среду слов типо
			for (int i = 0; i < bufferofmesssints.size(); i++) for (int j = 0; j < bufferofmesssints[i].size(); j++)  status[bufferofmesssints[i][j]] *= 0.95; //для каждого слова будет снижено значение
			bufferofmesssints.clear(); //буфер очищаем чтобы повторно случайно не понизить слова
		}




		//crazy
		int crazycunter = 0;
		int wordind = 0; //индекс слова в индексах
		for (int i = 0; i < arr.size(); i++) if (isThere(clearWord(arr[i]), arrclean) != -1)
		{
			crazycunter = howcrazy(arr[i]);
			if (arr.size() > 9) crazycunter++; //длинное предложение
			if (status[arrcleanint[wordind]] > 7.5 || status[arrcleanint[wordind]] < 2.5) crazycunter++; //если статус пикует

			if (i == 0 || i == 1) if (f_beginner[arrcleanint[wordind]] < df_beginner * 0.95) crazycunter++; //если слово обычно не упомянается в начала, но упомянулось
			if (i == arr.size() - 1 || i == arr.size() - 2) if (f_ender[arrcleanint[wordind]] < df_ender * 0.95) crazycunter++; //если слово обычно не упомянается в конце, но упомянулось

																															  //влияние точки в конце предложений коротких типо
			if (arr.size() < 10 && arr[arr.size() - 1].find(".") != -1) crazycunter++;

			if (message.find("!!!") != -1 || message.find(")))") != -1) crazycunter++; //если найдёт знаки восклицания или скобочки типо
			if (crazycunter > 5) crazycunter = 5; //ограничение по крейзи шкале
			if (crazy[arrcleanint[wordind]] < crazycunter) crazy[arrcleanint[wordind]] = crazycunter; //переназначение
			wordind++;//увеличить индекс по ворду на один, чтобы оно просто брало следующее слово в арреклине
			//int wordind = isThere(clearWord(arr[i]), value);
		}

		//лавины теперь стоит назначить словам рядом которые ходят с ними
		for (int i = 0; i < arrclean.size(); i++)
		{
			if (crazy[arrcleanint[i]] > 1)//если статус достаточно высок чтобы начать изменения окружающей среды
			{
				//меняем статусы окружающих слов

				//слова ДО этого слова:
				int j = i;
				while (j != 0)
				{
					j--;//это индекс слова перед тем что меняет окружение //j=i-1
					if (crazy[arrcleanint[j]] < crazy[arrcleanint[j + 1]]) crazy[arrcleanint[j]] = crazy[arrcleanint[j + 1]] - 1; //если соседний элемент меньше по шкале крейзи, то он преобретает такое же значение как и у слова рядом, только на 1 меньше
				}
				//слова после этого слова:
				j = i;
				while (j != arrclean.size() - 1)
				{
					j++;//это индекс слова перед тем что меняет окружение
					if (crazy[arrcleanint[j]] < crazy[arrcleanint[j - 1]]) crazy[arrcleanint[j]] = crazy[arrcleanint[j - 1]] - 1;
				}
				//тут крезики будут идти от всех слов
			}
		}
	}
	file.close();




		//балансировка границ переменных
		for (int i = 0; i < value.size(); i++) if (status[i] > 9) status[i] = 9; else if (status[i] < 1)status[i] = 1; //уравнялка статусов от 1 до 9
		for (int i = 0; i < status.size(); i++) if (crazy[i] > 5) crazy[i] = 5; //уравнялка крейзи до 5
		//вывод 2
		//for (int i = 0; i < value.size(); i++)  if (status[i] > 7) cout << value[i] << ":\t" << status[i] << endl;//<< "\t::\t" << crazy[i] << endl; //вывод
		//for (int i = 0; i < value.size(); i++)  if (status[i] < 3) cout << value[i] << ":\t" << status[i] << endl;//<< "\t::\t" << crazy[i] << endl; //вывод
		//cout << "\n\n\n\n\t---\n\n\n\n";
		//cout << "\n\n\n\n\t---\n\n\n\n";
		//cout << "\n\n\n\n\t---\n\n\n\n";
		
		//запись в файл (крейзиков)
		string messagehelper2;
		ofstream filik("wordsbuff.txt");
		file.open("words.txt");
		while (!file.eof()) 
		{
			getline(file, message); //строка
			if (message.find("value:") != -1)
			{
				messagehelper = message.substr(message.find("value:") + 6);//от слова
				messagehelper = messagehelper.substr(0, messagehelper.find("~"));//до ~
				//взято слово из строки
				if (isThere(messagehelper, value) != -1) //если слово есть
				{
					if (message.find("crazy:") == -1) //если нету статуса
						filik << message << " crazy:" << crazy[isThere(messagehelper, value)] << "~" << endl;
					else //а если есть
					{
						messagehelper2 = message.substr(message.find("crazy:") + 6);//от слова
						messagehelper2 = messagehelper2.substr(messagehelper2.find("~") + 1);//оставшийся строка после тильды
						filik << message.substr(0, message.find("crazy:")) << " crazy:" << crazy[isThere(messagehelper, value)] << "~" << messagehelper2 << endl;
					}
				}
				else 			filik << message << endl; //перезапись 
			}
			else 			filik << message << endl; //перезапись 
		}
		filik.close();
		file.close();
		remove("words.txt"); rename("wordsbuff.txt", "words.txt");
		return status;
	//	for (int i = 0; i < value.size(); i++) cout << value[i] << ":\t" << status[i] << endl;//<< "\t::\t" << crazy[i] << endl; //вывод

}
vector <double> get_status_B()
{
	//строка для оценки
	string message = "всё ясно."; // "hello"; // попробуй "всё ясно."
	//razdel_3(message);  return (0);
	vector <string> value;
	vector <vector <double>> status_story;
	vector <double> status;

	//int smilenedovolen = 0;
	//double koef1 = 1; //влияние смайлика

	string messagehelper;
	//vector <vector <int>> bufferofmesssints; //буфер для влияние смайлика "-_-", с номерами слов в векторах, которые просто оказались рядом типо


	//получение базы слов и статусов для них
	ifstream file("words.txt");
	while (!file.eof())
	{
		getline(file, message);

		if (message.find("value:") != -1) //если там вообще есть слово
		{
			//value
			value.push_back(message.substr(message.find("value:") + 6, message.find("~") - 6 - message.find("value:"))); // добавляем слово в базу
			//status_story
			status_story.push_back({});//создание ячейки в стори для этого слова как раз типо

			if (message.find("status:") != -1)
			{
				messagehelper = message.substr(message.find("status:") + 7);//от статуса
				messagehelper = messagehelper.substr(0, messagehelper.find("~"));//до ~
				if (messagehelper.find('.') != -1) messagehelper[messagehelper.find('.')] = ','; //решает проблему с тем, что при смене языка, stod вместо "." воспринимает как разделитель ","
				if (messagehelper.size() != 0) status_story[status_story.size() - 1].push_back(stod(messagehelper)); // добавляем существующий status в базу
			}
		}
	}
	file.close();
	//сейчас в памяти все слова и их значения в статусах и крейзах

	int num = 0;
	file.open("textansi.txt");
	while (!file.eof())
	{
		num++; if (num % 1000 == 0) cout << num / 1000 << " - ";
		getline(file, message); //получаем строку
		message = message.substr(0, message.find("~"));//обрезаем на тильде
		message += " "; //чтобы не ломалось в разделе
		//cout << WhatIsMood(message) << " : " << message << endl; //выводим результаты

		double mark = WhatIsMood(message); //запись оценки
		vector <string> arr = razdel(message); //экономия памяти в виде создания переменной типо хех
		int helpint;
		for (int i = 0; i < arr.size(); i++)
		{
			helpint = isThere(clearWord(arr[i]), value); //индекс в парал. векторах
			if (helpint != -1) //исключает ошибку отсутствия этого слова
				status_story[helpint].push_back(mark); //берётся нужная ячейка и туда добавляется нужное число
		}
	}
	cout << endl;
	double sum;
	for (int i = 0; i < value.size(); i++) //для каждого слова
	{
		sum = 0;
		for (int j = 0; j < status_story[i].size(); j++) //и всех его оценок
		{
			sum += status_story[i][j];
		}
		status.push_back(sum / status_story[i].size());
		//		cout << value[i] << " : " << status[i] << endl;
	}
	file.close();
	return status;
}
void add_mood_words()
{

	//получение базы слов
	ifstream file("words.txt"); string message; vector <string> value;
	while (!file.eof())
	{
		getline(file, message);

		if (message.find("value:") != -1) //если там вообще есть слово
		{
			value.push_back(message.substr(message.find("value:") + 6, message.find("~") - 6 - message.find("value:"))); // добавляем слово в базу
		}
	}
	file.close();

	vector <double> status, a, b;
	a = get_status_A();//получение настроения слов методом "лавин"
	b = get_status_B();//получение настроения слов методом "встречаемости"

	if (a.size() == b.size()) //если массивы совпадают по размеру
		for (int i = 0; i < a.size(); i++) status.push_back((a[i] + b[i]) / 2); //среднее из обоих вариантов, хотя может кому-то стоит отдать преимущество
	else { cout << "Wake up now"; return; } //сообщение об ошибке

	//вывод
	for (int i = 0; i < value.size(); i++) //для каждого слова
	{
	//	status.push_back(1);
		cout << value[i] << " : " << status[i] << endl;
	}


	string messagehelper; 	string messagehelper2;
	//запись в файл (статусов)
	ofstream filik("wordsbuff.txt");
	file.open("words.txt");
	while (!file.eof())
	{
		//cout << 1;
		getline(file, message); //строка
		if (message.find("value:") != -1)
		{
			messagehelper = message.substr(message.find("value:") + 6);//от слова
			messagehelper = messagehelper.substr(0, messagehelper.find("~"));//до ~
			//взято слово из строки - messagehelper
			if (isThere(messagehelper, value) != -1) //если такое слово есть в базе тип
			{
				if (message.find("status:") == -1)//если нету статуса
					filik << message << " status:" << status[isThere(messagehelper, value)] << "~" << endl;
				else //а если есть
				{
					messagehelper2 = message.substr(message.find("status:") + 7);//от слова
					messagehelper2 = messagehelper2.substr(messagehelper2.find("~") + 1);//оставшийся строка после тильды
					filik << message.substr(0, message.find("status:")) << " status:" << status[isThere(messagehelper, value)] << "~" << messagehelper2 << endl;
				}
			}
			else 			filik << message << endl; //перезапись 
		}
		else 			filik << message << endl; //перезапись 
	}
	filik.close();
	file.close();
	remove("words.txt"); rename("wordsbuff.txt", "words.txt");

	//ввод статусов и крейзиков в результат. Причём крейзики можешь ввести сразу в А модуле. А уже статусы тут
}
void add_grammar_words()
{
	//получение базы слов
	ifstream file("words.txt"); string message; vector <string> value;
	while (!file.eof())
	{
		getline(file, message);

		if (message.find("value:") != -1) //если там вообще есть слово
		{
			value.push_back(message.substr(message.find("value:") + 6, message.find("~") - 6 - message.find("value:"))); // добавляем слово в базу
		}
	}
	file.close();


	//определение
	for (int k = 0; k < value.size(); k++)
	{
		//ShoCeTake(WhatIsWord(value[k]));
		//	if (WhatIsWord(value[k])== "3") //то, что имеет ТОЛЬКО этот параметр в слове
		//	if (WhatIsWord(value[k]).find("2") != -1 && WhatIsWord(value[k]).find("4") != -1) //ВСЕ СЛОВА, которые это имеют
		//cout << value[k] << " : \t" << ShoCeTake(WhatIsWord(value[k])) << endl; //вывод
	}

	string messagehelper; 	string messagehelper2;
	//запись в файл (статусов)
	ofstream filik("wordsbuff.txt"); //сюда
	file.open("words.txt"); //отсюда
	while (!file.eof())
	{
		getline(file, message); //строка
		if (message.find("value:") != -1)
		{
			messagehelper = message.substr(message.find("value:") + 6);//от слова
			messagehelper = messagehelper.substr(0, messagehelper.find("~"));//до ~
			//взято слово из строки
			if (isThere(messagehelper, value) != -1)
			{
				if (message.find("grammar:") == -1) //если нету статуса
					filik << message << " grammar:" << WhatIsWord(value[isThere(messagehelper, value)]) << "~" << endl;
				else //а если есть
				{
					messagehelper2 = message.substr(message.find("grammar:") + 8);//от слова
					messagehelper2 = messagehelper2.substr(messagehelper2.find("~") + 1);//оставшийся строка после тильды
					filik << message.substr(0, message.find("grammar:")) << " grammar:" << WhatIsWord(value[isThere(messagehelper, value)]) << "~" << messagehelper2 << endl;
				}
			}
			else 			filik << message << endl; //перезапись 
		}
		else 			filik << message << endl; //перезапись 
	}
	filik.close();
	file.close();
	remove("words.txt"); rename("wordsbuff.txt", "words.txt");

}
void add_obscene_words()
{
	string message, str;
	//получение файла с матами
	ifstream file("mats.txt");
	if (!file) cout << "Отстутствует mats.txt";
	while (!file.eof())
	{
		getline(file, message);
		str += message;
	}
	file.close();
	vector <string> mats = razdel_3_more(str, {' ', ','}); //получение вектора с матюками
	cout << "\ndone\n";
	

	ofstream fileo("wordsbuff.txt");
	string messagehelper = "", value = "", messagehelper2 = "";
	//сравнение
	file.open("words.txt");
	while (!file.eof())
	{
		getline(file, message);
		if (message.find("value:") != -1) //если там вообще есть слово
		{
			//value
			messagehelper = message.substr(message.find("value:") + 6);//от статуса
			messagehelper = messagehelper.substr(0, messagehelper.find("~"));//до ~
			value = clearWord(messagehelper); bool mat = 0;
			for (int i = 0; i < mats.size(); i++)
				if
					(
						value == mats[i]
						||
						value.find(mats[i]) != -1 && mats[i].size() + 1 == value.size()
						) mat = 1;
			if (value == "чмок") mat = 0;
			if (message.find("obscene:") == -1) //если нету матстатуса
				fileo << message << " obscene:" << mat << "~" << endl;
			else //а если есть
			{
				messagehelper2 = message.substr(message.find("obscene:") + 8);//от слова
				messagehelper2 = messagehelper2.substr(messagehelper2.find("~") + 1);//оставшийся строка после тильды
				fileo << message.substr(0, message.find("obscene:")) << " obscene:" << mat << "~" << messagehelper2 << endl;
			}
		}
		else fileo << message << endl; //перезапись 
	}

	file.close(); fileo.close();
	remove("words.txt"); rename("wordsbuff.txt", "words.txt");

}
void make_poryadok_words()
{
	ifstream file("words.txt");
	ofstream fileo("wordsbuff.txt");
	string message = "", messagehelper = "";
	//	value, obscene, status, crazy, f_beginner, f_ender, occurrence, sfreq, wordsafter, words_d_after, wordsbefore, words_d_before, grammar;
	//ОДИН ПРОБЕЛ ДОПУСКАЙ
	while (!file.eof())
	{
		getline(file, message);
		if (message.find("value:") != -1) //если там вообще есть слово
		{
			//value
			messagehelper = message.substr(0, message.find("~") + 1);//до ~
			fileo << messagehelper << " ";

			//obscene
			messagehelper = message.substr(message.find("obscene:")); //обрезаем от начала значения
			messagehelper = messagehelper.substr(0, messagehelper.find("~") + 1);//до ~
			fileo << messagehelper << " ";

			//status
			messagehelper = message.substr(message.find("status:")); //обрезаем от начала значения
			messagehelper = messagehelper.substr(0, messagehelper.find("~") + 1);//до ~
			fileo << messagehelper << " ";

			//crazy
			messagehelper = message.substr(message.find("crazy:")); //обрезаем от начала значения
			messagehelper = messagehelper.substr(0, messagehelper.find("~") + 1);//до ~
			fileo << messagehelper << " ";

			//f_beginner
			messagehelper = message.substr(message.find("f_beginner:")); //обрезаем от начала значения
			messagehelper = messagehelper.substr(0, messagehelper.find("~") + 1);//до ~
			fileo << messagehelper << " ";

			//f_ender
			messagehelper = message.substr(message.find("f_ender:")); //обрезаем от начала значения
			messagehelper = messagehelper.substr(0, messagehelper.find("~") + 1);//до ~
			fileo << messagehelper << " ";
			
			//occurrence
			messagehelper = message.substr(message.find("occurence:")); //обрезаем от начала значения
			messagehelper = messagehelper.substr(0, messagehelper.find("~") + 1);//до ~
			fileo << messagehelper << " ";

			//sfreq
			messagehelper = message.substr(message.find("sfreq:")); //обрезаем от начала значения
			messagehelper = messagehelper.substr(0, messagehelper.find("~") + 1);//до ~
			fileo << messagehelper << " ";

			//wordsafter
			messagehelper = message.substr(message.find("wordsafter:")); //обрезаем от начала значения
			messagehelper = messagehelper.substr(0, messagehelper.find("~") + 1);//до ~
			fileo << messagehelper << " ";

			//words_d_after
			messagehelper = message.substr(message.find("words_d_after:")); //обрезаем от начала значения
			messagehelper = messagehelper.substr(0, messagehelper.find("~") + 1);//до ~
			fileo << messagehelper << " ";

			//wordsbefore
			messagehelper = message.substr(message.find("wordsbefore:")); //обрезаем от начала значения
			messagehelper = messagehelper.substr(0, messagehelper.find("~") + 1);//до ~
			fileo << messagehelper << " ";

			//words_d_before
			messagehelper = message.substr(message.find("words_d_before:")); //обрезаем от начала значения
			messagehelper = messagehelper.substr(0, messagehelper.find("~") + 1);//до ~
			fileo << messagehelper << " ";

			//grammar
			messagehelper = message.substr(message.find("grammar:")); //обрезаем от начала значения
			messagehelper = messagehelper.substr(0, messagehelper.find("~") + 1);//до ~
			fileo << messagehelper << " ";

			fileo << endl;
		}
		else fileo << message << endl; //перезапись 
	}

	file.close(); fileo.close();
	remove("words.txt"); rename("wordsbuff.txt", "words.txt");
}

void deleteWord(string valnum = "k~r~a~k~o~z~yabra~")
{
	vector <char> numbers{ '1','2','3','4','5','6','7','8','9','0' };
	bool script = 0; //переключатель между режимом поиска по номерку или по вал'ю(0-num,1-value)
	//если найдёт хоть что-нибудь кроме циферок, то это строка, а значит value
	for (int i = 0; i < valnum.size(); i++)
	{
		if (isThereChar(valnum[i], numbers) == -1) script = 1;
	}

	ofstream fileo; //для записи
	string message; //
	bool saw = false; //"до" или "после" встречи с нужным словом

	ifstream file("words.txt"); //открыть файл с массивом
	if (!file) //если файл не открылся
	{
		cout << "File is not open\n\n"; //оповестить об этом
	}
	else //если же файл таки открылся
	{
		cout << "File is open!\n\n"; //оповестить об этом
	}

	fileo.open("words_copy.txt"); 
	while (!file.eof()) //пока не закончится файл
	{
		getline(file, message); //получить строку из файла
		//message += " "; //чтобы не ломалось в конце

		if (message.find(")") != -1) //если оно видит что это номер
		{
			string num = message.substr(0, message.find(")")); //"видит" номер слова
			//"123"
			string value; //"slovo"
			if (script == 0)
			{
				if (num != valnum && saw == false) //если размер мессайджа не ноль
					fileo << message << endl; //файл ввод
				else if
					(num == valnum) {
					saw = true; continue;
				}
				else if (num != valnum && saw == true)
				{
					fileo << stoi(num) - 1 << ")" << message.substr(message.find(")") + 1) << endl;
				}
			}
			else if (script == 1)
			{
				value = message.substr(message.find("value:") + 6, message.find("~")-6- message.find("value:")); //"видит" слово
				cout << value << endl;
				if (value != valnum && saw == false) //если размер мессайджа не ноль
					fileo << message << endl; //файл ввод
				else if //если не увидело ТО САМОЕ СЛОВО, то меняем параметр и пропуск хода
					(value == valnum) {saw = true; continue;}
				else if (value != valnum && saw == true)
				{//ввод
					fileo << stoi(num) - 1 << ")" << "value:" << value << "~" << endl;
				}
			}

		}
	}
	fileo.close(); //закрыть файл 2
	file.close(); //закрыть файл 1

	file.open("words_copy.txt"); //открыть файл 
	if (!file) //если файл не открылся
	{
		cout << "File is not open\n\n"; //оповестить об этом
	}
	else //если же файл таки открылся
	{
		cout << "File is open!\n\n"; //оповестить об этом
	}

	fileo.open("words.txt");
	while (!file.eof()) //пока не закончится файл
	{
		getline(file, message); //получить строку из файла
		//message += " "; //чтобы не ломалось в конце
		fileo << message << endl;
	}
	fileo.close(); //закрыть файл 2
	file.close(); //закрыть файл 1
	remove("words_copy.txt"); //удаляет файл-копию
}

void MoveFiles()
{
	ifstream file; //читаем
	ofstream fileo; //выводим

	string message, src;
	vector <string> filenames{ "words","mats","sentences" };
	for (int i = 0; i < 3; i++)
	{
		file.open(filenames[i] + ".txt");
		fileo.open(filenames[i] +"copy.txt");
		while (!file.eof())
		{
			getline(file, message);
			fileo << message << endl;
		}
		file.close(); fileo.close();
	}
	remove("D:\\vadymkon\\Проги\\SoMerson\\code\\FormulatorSTART\\FormulatorSTART\\FormulatorSTART\\words.txt");
	remove("D:\\vadymkon\\Проги\\SoMerson\\code\\FormulatorSTART\\FormulatorSTART\\FormulatorSTART\\sentences.txt");
	rename("wordscopy.txt", "D:\\vadymkon\\Проги\\SoMerson\\code\\FormulatorSTART\\FormulatorSTART\\FormulatorSTART\\words.txt");
	rename("matscopy.txt", "D:\\vadymkon\\Проги\\SoMerson\\code\\FormulatorSTART\\FormulatorSTART\\FormulatorSTART\\mats.txt");
	rename("sentencescopy.txt", "D:\\vadymkon\\Проги\\SoMerson\\code\\FormulatorSTART\\FormulatorSTART\\FormulatorSTART\\sentences.txt");
}

void ANALYSER()
{
	
	make_justTEXT(); //делает цельный текст, где в конце каждого сообщения знак "~", да не по порядку, но там меньше операций, так что для цельника лучше использовать этот вариант
	
	//text.txt --> textansi.txt (просто копируется)
	string strrr;
	ifstream file("text.txt");
	ofstream fole("textansi.txt");
	while (!file.eof())
	{
		getline(file, strrr);
		fole << strrr << endl;
	}
	file.close(); fole.close();
	
	clear_justTEXT(); //убирает знаки вопроса которые появляются после перекодировки в ANSI
	MakeSentencesPRO(); //делает файл sentences.txt , в котором собраны все варианты "вопросов" и все варианты "ответов" (при работе с ними помни, что ответов на один и тот же вопрос может быть несколько :) )
	

	add_values_words(); //добавляет в пустой файл words значения values разные слова. Единственное: оно считает однокоренные слова - разными словами типо)
	//deleteWord("1"); //удаляет строку с определённым num или value. ОЧЕНЬ МОЩНАЯ КОММАНДА. И ПОСЛЕ НЕЁ ЕСЛИ ЧЁТО НАДО ВОССТАНОВИТЬ - НУЖНО СЧИТАТЬ ЗАНОВО. БУДЬ АККУРАТЕН С НЕЙ!

	// НЕНУЖНАЯ ШТУКА ПОХОДУ ))) // add_manners_words(); //добавляет к строке "mannnerly:1~" в последствии которое стоит будет изменить

	add_occurence_words(); //считает сколько раз слово попадалось в цельном тексте

	//deleteWord("1"); deleteWord("1"); deleteWord("1"); deleteWord("1");
	
	
	countsentences(); //считаем количество предложений в общем тексте 
	
	add_words_afbef_new(); //добавляет f_beginner, f_ender, wordsafter,wordsbefore,их частоты,sfreq

	add_mood_words(); //добавляет словам оценку их настроения, а также крейзи-статусы
	add_grammar_words(); //добавляет словам их части речи
	add_obscene_words(); //определяет матное слово или нет
	make_poryadok_words(); //перекладывает свойства в "правильном" порядке ПОКА ЧТО СОЗДАЁТ НОВЫЙ ФАЙЛ

	cout << "\n Analysing is done! \n";
	MoveFiles();
}

void tmain()
{
	setlocale(LC_ALL, "Russian"); //русский
	SetConsoleCP(1251); //укр
	SetConsoleOutputCP(1251); //укр

	// MakeSentencesPRO(); //отдельно создать MakeSentences
	MakeSentencesPRO_OnlyS(); //отдельно создать с_сентенсы
	//ANALYSER();
	
	//make_justTEXT(); //делает цельный текст, где в конце каждого сообщения знак "~", да не по порядку, но там меньше операций, так что для цельника лучше использовать этот вариант
	//clear_justTEXT(); //убирает знаки вопроса которые появляются после перекодировки в ANSI
	//MakeSentencesPRO(); //делает файл sentences.txt , в котором собраны все варианты "вопросов" и все варианты "ответов" (при работе с ними помни, что ответов на один и тот же вопрос может быть несколько :) )
	
	/*на этом этапе лёгкий трабл, нужно сделать чтобы text.txt был в кодировке ansi, иначе оно не будет читать файл нормально типа)
	РУЧНОЙ СПОСОБ РЕШЕНИЯ: пересохранить файл в кодировке ANSI с помощью блокнота
	АВТО РЕШЕНИЕ: разобраться как сохранять файл в кодировке, в которой тебе нужно и написать соответствующий код
	НОВОЕ РЕШЕНИЕ: начиная с изменённого файла - ОНО СОХРАНЯЕТ САМО В ANSI. ЕЕЕЕЕЕЕЕЕЕЕЕЕЕЕЕЕЕЕЕЕЕ! 
	Итог: какой-нибудь начальный файл можно поменять типо data.txt, но я бы лучше по прежнему пересохранял бы text.txt
	text.txt --> textansi.txt

	*/

	//add_values_words(); //добавляет в пустой файл words значения values разные слова. Единственное: оно считает однокоренные слова - разными словами типо)
	//deleteWord("1"); //удаляет строку с определённым num или value. ОЧЕНЬ МОЩНАЯ КОММАНДА. И ПОСЛЕ НЕЁ ЕСЛИ ЧЁТО НАДО ВОССТАНОВИТЬ - НУЖНО СЧИТАТЬ ЗАНОВО. БУДЬ АККУРАТЕН С НЕЙ!

	// НЕНУЖНАЯ ШТУКА ПОХОДУ ))) // add_manners_words(); //добавляет к строке "mannnerly:1~" в последствии которое стоит будет изменить
	
	//add_occurence_words(); //считает сколько раз слово попадалось в цельном тексте

	//deleteWord("1"); deleteWord("1"); deleteWord("1"); deleteWord("1");
	//countsentences(); //считаем количество предложений в общем тексте
	//add_words_afbef_new();//добавляет f_beginner, f_ender, wordsafter,wordsbefore,их частоты,sfreq
	//add_mood_words(); //добавляет словам оценку их настроения, а также крейзи-статусы
	//add_grammar_words(); //добавляет словам их части речи
	//add_obscene_words(); //определяет матное слово или нет
	//make_poryadok_words(); //перекладывает свойства в "правильном" порядке ПОКА ЧТО СОЗДАЁТ НОВЫЙ ФАЙЛ

}

/*

ТУТ СОБРАН СТАРЫЙ КОД, ОТКУДА МОЖНО ЧЕРПАТЬ ЧТО-ТО НАПРИМЕР

while (message.size() > 1) //
{
	string word; //объява слова
	for (int i = 0; i < message.find(" ", message.find(" ")); i++) //для каждого слова - его сборка
	{
	word += message[i]; //сборка по букве
	message.erase(message.begin() + i); //удаление этой буквы из месейджа

	i--; //итер--, шоб работало нормально

	}
	message.erase(message.begin() + 0); //удаление первого элемента в месейдже, чтобы избежать "колапса" программы

		word.erase(word.begin() + 0); //удаление первой буквы в слове(главное условие)

		cout << word << " "; //в консольку вывод
	fileo << word << " "; //в файлик вывод
	if (message.size() < 1) break; //в если месейдж меньше 1 то брик
}
	*/
	//cout << endl; //консолька отступ
	//fileo << endl; //файл отступ
