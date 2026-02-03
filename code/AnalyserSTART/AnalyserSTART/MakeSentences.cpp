#include "..\..\FormulatorSTART\FormulatorSTART\FormulatorSTART\randelem.cpp"

using namespace std;

int isThereInt(int b, vector<int> a)
{
	for (int i = 0; i < a.size(); i++)
	{
		if (a[i] == b) return i;
	}
	return -1;
}
string getparam(string str,string param)
{
		return str.substr(str.find(param) + param.size() + 1).substr(0, str.substr(str.find(param) + param.size() + 1).size() - 1);
}
vector <string> takeVAPROS(string str)
{
	//[S]
	//~Зачем тебе моя жопа? А, малолетний проказник?~-----Сук~
	if (str[0]!='[')
	return razdel_3(str.substr(1,str.find("~-----")-1), '~');
	else 
	return razdel_3(str.substr(4, str.find("~-----")-4), '~');
}
vector <string> takeATVET(string test1)
{
	return razdel_2(test1.substr(test1.find("-----")+5,test1.size()-1-(test1.find("-----") + 5)), '~');
}
string takeOTMETKI(string str)
{
	if (str[0] != '[') return "";
	else return str.substr(0,3);
}
bool isNewDialog(string a, string b)
{//прошло ли 5 часов между сообщениями(приблизительно)

	string str; //вспомогалка
	if (a.substr(0, a.find("T")-3) != b.substr(0, b.find("T")-3)) return 1; //если месяц отличается, то ретюрн 1
	int maxinterval = 360; //5 часов (уже 6)
	int amin, bmin; //обьява
	//для а
	str = a.substr(a.find("T") + 1); //берёт только время
	amin = 0 + stoi(str.substr(0, 2))*60 + stoi(str.substr(3, 2)); //считает минуты и часы
	str = a.substr(a.find("T") - 2, 2); //берёт день
	amin += (stoi(str) - 1) * 24 * 60; //досчитывает день
	//аналогично для б
	str = b.substr(a.find("T") + 1); //
	bmin = 0 + stoi(str.substr(0, 2)) * 60 + stoi(str.substr(3, 2));
	str = b.substr(b.find("T") - 2, 2); //берёт день
	bmin += (stoi(str) - 1) * 24 * 60; //досчитывает день
	//cout << endl << amin << "   " << bmin;
	//cout << abs(amin - bmin);
	if (abs(amin - bmin) > maxinterval) return 1; //если разница больше
	else return 0;
}
bool pusto_arr(vector <string> a)
{
	for (int i = 0; i < a.size(); i++)
	{
		if (clearWord(a[i]) != "" || a[i].find(")")!=-1 ) return 0;
	}
	return 1;
}
bool pusto(vector <string> a, vector <string> b)
{
	if (pusto_arr(a) == 0 && pusto_arr(b) == 0) return 0;
	else return 1;
}

int isThereVectorStr(vector <string> b, vector <vector <string>> a)
{
	for (int i = a.size()-1; i >= 0; i--)
	{
		if (a[i] == b) return i;
	}
	return -1;
}
void CheckLastMemberReverse(vector <vector <string>>& vapros, vector <vector <string>>& atvet, vector <string>& otmetki, vector <vector <string>>&optdata, vector <vector <int>>& optdatavoc) //удаление копий и ссылки добавляет
{
	
	if (vapros.size() == 1 || vapros.size() == 0) return;
	int num = isThereVectorStr(vapros[vapros.size() - 1], optdata); //понадобится позже
	vector <string> helpera = { "*" + to_string(num) };
	if (num != -1) //если это что-то из оптимизированного
	{
		for (int i = optdatavoc[num].size()-1; i >= 0; i--)
		{
			if (vapros[optdatavoc[num][i]] == helpera && atvet[atvet.size() - 1] == atvet[optdatavoc[num][i]]) //ищем совпадение и по ссылке и по атвету
			{
				//стираем последний член
				vapros.erase(vapros.begin() + (vapros.size() - 1));
				atvet.erase(atvet.begin() + (vapros.size() - 1));
				otmetki.erase(otmetki.begin() + (vapros.size() - 1));
				return;
			}
		}
	}
	else for(int i = vapros.size() - 2; i >= 0; i--) //ищем не по ссылкам
	{
		if (vapros[vapros.size() - 1] == vapros[i]) //если последний равен предыдущему (если такое уже было)
		{
			if (atvet[atvet.size() - 1] == atvet[i]) //если и атвет такой уже был
			{
				//стираем последний член
				vapros.erase(vapros.begin() + (vapros.size() - 1));
				atvet.erase(atvet.begin() + (vapros.size() - 1));
				otmetki.erase(otmetki.begin() + (vapros.size() - 1));
				return; 
			}
			/* ссылочная система (не работает)
			else //если атвет другой, а вопрос прежний, то оптимизируем систему отсылок
			{
				if (num != -1)//если  такое уже есть в базе
				{
					vapros[vapros.size() - 1] = { "*" + to_string(num) };
					vapros[i] = { "*" + to_string(num) };
					optdatavoc[num].push_back(i); 
					optdatavoc[num].push_back(vapros.size() - 1);
					return;
				}
				else
				{
					//в случае если такого вапроса ещё нет в оптимизаторе
					optdata.push_back(vapros[i]); //новая отметка
					optdatavoc.push_back({}); //новый слот
					vapros[vapros.size() - 1]	= { "*" + to_string(optdata.size() - 1) };
					vapros[i]					= { "*" + to_string(optdata.size() - 1) };
					optdatavoc[optdata.size() - 1].push_back(i); 
					optdatavoc[optdata.size() - 1].push_back(vapros.size() - 1);
					return;
				}
			}
			*/
		}
	}
	/*
	if (num != -1)
	{
		vapros[vapros.size() - 1] = { "*" + to_string(num) }; //то сохраняем как ссылку на адрес в оптдате
		optdatavoc[num].push_back(vapros.size() - 1);
		return;
	} 
	*/
}

bool isNumber(string str)
{
	if (str.size() == 0) return 0;
	vector <char> numbers{ '1', '2', '3', '4', '5', '6', '7', '8', '9', '0' };
	for (int i = 0; i < str.size(); i++)
	{
		if (isThereChar(str[i], numbers)==-1) return 0;
	}
	return 1;
}

void MakeSentencesPRO1()
{
	//языки
	setlocale(LC_ALL, "Russian"); //русский
	SetConsoleCP(1251); //укр
	SetConsoleOutputCP(1251); //укр

	/*cout << isNewDialog("2022-06-14T23:15:00", "2022-06-14T23:15:05");
	return(0);*/
	
	vector <vector <string>> vapros, atvet;
	vector <string> otmetki; //паралельная история к вопрос/ответам

	//паралельные вектора
	vector <string>
		message, //сообщение
		adressant, //отправитель
		dates; //дата отправки
	vector <int>
		messageid, // id сообщения
		replyid; //полученное сообщение
	vector <bool> StartedInWhole, NeverGonnaGiveYouUp; //логические дыры и новые диалоги
	bool isReply = 0, logicwhole = 1, wholevlianie = 0;
	string str, param; //вспомогательная строка
	string id, date, from_id, text, reply_to_message_id; //буфферные значения

	ifstream file("data.txt");
	while (!file.eof())
	{
		getline(file, str);

		//получение данных

		//id
		param = "\"id\":";
		if (str.find(param) != -1)
		{
			id = getparam(str, param);
			isReply = 0; //с каждым новым сообщением реплай обнуляется
			if (wholevlianie == 1) logicwhole = 0;
			else wholevlianie = 1;
		}
		//date
		param = "\"date\":";
		if (str.find(param) != -1) date = getparam(str, param).substr(1, getparam(str, param).size() - 2);
		//from_id
		param = "\"from_id\":";
		if (str.find(param) != -1) from_id = getparam(str, param).substr(1, getparam(str, param).size() - 2);
		//reply_to_message_id
		param = "\"reply_to_message_id\":";
		if (str.find(param) != -1)
		{
			reply_to_message_id = getparam(str, param);
			isReply = 1; //если реплай слуучился, то мы об этом говорим
		}
		// ЛОГИЧЕСКИЕ ДЫРЫ  "media_type": "voice_message" 
		if (str.find("voice_message") != -1 || str.find("video_message") != -1)// || str.find("\"file\"")!=-1)
		{
			logicwhole = 1;
			wholevlianie = 0;
		}
		//text
		param = "\"text\":";
		if (str.find(param) != -1)
		{
			text = getparam(str, param);
			if (text.size() > 0) text = text.substr(1);
		}

		//заносим значения
		if (text.size() != 0)
		{
			message.push_back(text);
			adressant.push_back(from_id);
			dates.push_back(date);
			if (isReply == 1) replyid.push_back(stoi(reply_to_message_id)); //если реплай случился
			else replyid.push_back(-1); //если нет
			messageid.push_back(stoi(id));
			StartedInWhole.push_back(logicwhole); //записать началось ли после гс
			text = "";
		}
	}
	file.close();

	//добавляем в диалог сообщения отмеченные из своего лагеря
	for (int i = message.size() - 1; i >= 0; i--)
	{
		if (replyid[i] != -1 && isThereInt(replyid[i], messageid) != -1)
		{
			if (adressant[i] == adressant[isThereInt(replyid[i], messageid)]) //адресанты совпадают
			//cout << message[i] << " : TO : " << message[isThereInt(replyid[i], messageid)] << endl;
			{
				if (clearWord(message[i]) != "")
				{
					//ставим на i место отмеченное сообщение и смещаем всё остальное вправо
					message.insert(message.begin() + i, message[isThereInt(replyid[i], messageid)]);
					adressant.insert(adressant.begin() + i, adressant[isThereInt(replyid[i], messageid)]);
					dates.insert(dates.begin() + i, dates[i]); //одновременно отправлено 2 сообщения по сути
					messageid.insert(messageid.begin() + i, messageid[isThereInt(replyid[i], messageid)]);
					replyid.insert(replyid.begin() + i, -1);
					replyid[i + 1] = -1; //реплай использован(одноразовый)
					StartedInWhole.insert(StartedInWhole.begin() + i, StartedInWhole[i]);
					StartedInWhole[i] = 0; //так как сдвигается, он уже не после логической дырки
					i++; //чтобы не случилось пропусков
					//cout << "i";
				}
				else
				{
					message[i] = message[isThereInt(replyid[i], messageid)]; //заменяем месейдж
					dates[i] = dates[isThereInt(replyid[i], messageid)]; //заменяем месейдж
					replyid[i] = -1;
				}
			}
		}
	}


	//избавляемся прямых ответов на чужой лагерь
	for (int i = message.size() - 1; i >= 0; i--)
	{
		if (replyid[i] != -1 && isThereInt(replyid[i], messageid) != -1)
		{
			if (adressant[i] != adressant[isThereInt(replyid[i], messageid)]) //adressant[isThereInt(replyid[i], messageid)] - адресант сообщения на которое отвечают //adressant[i] - адресант сообщения которое отвечает
			//cout << message[i] << " : TO : " << message[isThereInt(replyid[i], messageid)] << endl;
			{
				//пополнение базы данных
				vapros.push_back({});//создание слота
				vapros[vapros.size() - 1].push_back(message[isThereInt(replyid[i], messageid)]);
				atvet.push_back({});//создание слота
				atvet[atvet.size() - 1].push_back(message[i]);
				otmetki.push_back("[S]");

				//удаляем message[i] 
				message.erase(message.begin() + i);
				adressant.erase(adressant.begin() + i);
				dates.erase(dates.begin() + i);
				messageid.erase(messageid.begin() + i);
				replyid.erase(replyid.begin() + i);
				StartedInWhole.erase(StartedInWhole.begin() + i); //тут можно так делать
				i++;
			}
		}
		else if (replyid[i] != -1 && isThereInt(replyid[i], messageid) == -1) //если это ответа на гс, видео, или чёт такое, чего нету в реплайИД
		{ //ДОБАВИЛ
			//cout << message[i] << " " << replyid[i] << isThereInt(replyid[i], messageid) << endl;
				//удаляем message[i] 
			message.erase(message.begin() + i);
			adressant.erase(adressant.begin() + i);
			dates.erase(dates.begin() + i);
			messageid.erase(messageid.begin() + i);
			replyid.erase(replyid.begin() + i);
			StartedInWhole.erase(StartedInWhole.begin() + i); //тут можно так делать
			i++;
		}
	}

	//создание начал диалога
	NeverGonnaGiveYouUp.push_back(1); //для первого сообщение очевидно
	for (int i = 1; i < dates.size(); i++)
	{
		NeverGonnaGiveYouUp.push_back(0); //изначально это НЕ НОВЫЙ ДИАЛОГ
		if (isNewDialog(dates[i - 1], dates[i]) == 1) NeverGonnaGiveYouUp[i] = 1; //но если всё таки
		//if (NeverGonnaGiveYouUp[i] == 1) cout << message[i] << endl;
	}
	

	////проверочная шняга
	//for (int i = 0; i < message.size(); i++)
	//{
	//	if (NeverGonnaGiveYouUp[i] == 1)
	//	{
	//		cout << message[i] << endl;
	//	}
	//}
	//return(0);

	/*
	//существительные контекста одного диалога(не сработало из-за кривого WhatIsWord)
	for (int i = 0; i < NeverGonnaGiveYouUp.size(); i++)
	{
		if (NeverGonnaGiveYouUp[i] == 1) cout << endl << endl;
		vector <string> arr = razdel_clear_words(message[i]);
		for (int j = 0; j < arr.size(); j++)
		{
			if (WhatIsWord(arr[j])[0] == '4') cout << arr[j] << " - ";
		}
	}
	*/

	//соеденение бутербродов
	
	vector <string> arr; //вспомогательный массив
	vector <int> numbinmessage; //НОВЫЙ ВСПОМОГАТЕЛЬНЫЙ МАССИВ
	int num = vapros.size(); //это начало бутербродов (до этого идут прямые ответы)
	int ind;
	//cout << vapros.size() << " " << atvet.size() << " " << otmetki.size();
	//vapros.clear(); atvet.clear(); otmetki.clear();//это временное обнуление
	for (int i = 0; i < message.size() - 1; i++)
	{
		if (arr.size() == 0) { arr.push_back(message[i]); numbinmessage.push_back(i); }
		if (adressant[i] == adressant[i + 1] && NeverGonnaGiveYouUp[i + 1] != 1 && StartedInWhole[i + 1] != 1) { arr.push_back(message[i + 1]);  numbinmessage.push_back(i + 1); }
		else
		{
			if (vapros.size() > atvet.size()) atvet.push_back(arr);
			if (NeverGonnaGiveYouUp[i + 1] != 1 && StartedInWhole[i + 1] != 1) { vapros.push_back(arr); otmetki.push_back(""); }
			else if (adressant[i] == adressant[i + 1] && vapros.size() == atvet.size() || NeverGonnaGiveYouUp[i + 1] == 1)
			{
				if (StartedInWhole[numbinmessage[0]] == 1)
				{
					vapros.push_back({ "" });
					atvet.push_back(arr);
					otmetki.push_back("");
				}
				else
				{
					vapros.push_back(arr);
					atvet.push_back({ "" });
					otmetki.push_back("");
				}

			}
			else
			{
				vapros.push_back(arr); otmetki.push_back("");
			}

			//расставляем Nки
			for (int j = 0; j < arr.size(); j++)
			{
				ind = numbinmessage[j];
				if (NeverGonnaGiveYouUp[ind] == 1) otmetki[otmetki.size() - 1] = "[N]";
				else if (StartedInWhole[ind] == 1) otmetki[otmetki.size() - 1] = "[L]";
			}

			arr.clear(); numbinmessage.clear();
			arr.push_back(message[i + 1]);  numbinmessage.push_back(i + 1);

		}
	}
	if (vapros.size() > atvet.size()) {vapros.pop_back(); otmetki.pop_back();} //убираем в случае какахи
	
	
	//создание доп-связей(картинка)
	vector <string> a, b;
	//б - отвечает
	//а - бутер на который отвечают
	for (int j = 0; j < vapros.size(); j++)
	{
		a = vapros[j]; b = atvet[j];
		if (a.size() != 0 && b.size() != 0 && pusto(a,b)==0) //если они не пустые
		{
			for (int i = 0; i < b.size(); i++)
			{
				if (i == 0)
				{
					if (a.size() > 1)
					{
						//1)
						atvet.push_back(b); //означает что весь бутер это ответ на...
						vapros.push_back({}); //слот
						for (int k = 1; k < a.size(); k++) vapros[vapros.size() - 1].push_back(a[k]); //добавляет не только 1, а сразу весь бутер после 1
						otmetki.push_back("");

						//2)
						if (a.size() - 1 != 1)
						{
							atvet.push_back(b); //означает что весь бутер это ответ на...
							vapros.push_back({ a[a.size() - 1] });
							otmetki.push_back("");
						}
					}
				}
				if (b.size() > 1)
				{
					if (i == b.size() - 1) //для последнего члена
					{
						//1)
						atvet.push_back({ b[i] }); //ответ это последний член
						vapros.push_back(a);//добавляет весь бутер 
						otmetki.push_back("");
						//2)
						if (a.size() - 1 != 0)  //последнее на последнее
						{
							atvet.push_back({ b[i] }); //ответ это последний член
							vapros.push_back({ a[a.size() - 1] }); //вапрос это последний член
							otmetki.push_back("");
						} 
						
					}
					if (b.size() - 1 != 1 && i == 1) //для второго члена
					{
						atvet.push_back({});//слот
						for (int k = 1; k < b.size(); k++) atvet[atvet.size()-1].push_back(b[k]); //весь бутер от 1
						vapros.push_back({ a[a.size() - 1] }); //вапрос это последний член
						otmetki.push_back("");
					}
				}
			}
		}
	}

	cout << "1 more time\n";
	//удаление повторов
	for (int i = 0; i < vapros.size()-1; i++) //оригиналы
	{
		for (int j = i+1; j < vapros.size(); j++) //копии
		{
			if (vapros[j] == vapros[i] && atvet[j] == atvet[i]) //если совпало то удалить
			{
					vapros.erase(vapros.begin() + j);
					atvet.erase(atvet.begin() + j);
					otmetki.erase(otmetki.begin() + j);
					j--;
					//cout << i << endl;
			}
		}
	}
	cout << "1 more time\n";
	//удаление фраз без ответов
	for (int i = 0; i < vapros.size() - 1; i++) //оригиналы
	{
		if (pusto_arr(atvet[i]) == 1 && otmetki[i] == "")
		{
			vapros.erase(vapros.begin() + i);
			atvet.erase(atvet.begin() + i);
			otmetki.erase(otmetki.begin() + i);
			i--;
			//cout << i << endl;
		}
	}
	cout << "and some time\n";

	//for (int j = 0; j < 1000; j++) 
	//{ 
	//	cout << otmetki[j]; 
	//	for (int i = 0; i < vapros[j].size(); i++) 
	//		cout << vapros[j][i] << "~"; 
	//	cout << endl << "There" << endl; 
	//	for (int i = 0; i < atvet[j].size(); i++) 
	//		cout << atvet[j][i] << "~"; 
	//	cout << "\n\n"; 
	//}
	cout << vapros.size() << " " << atvet.size() << " " << otmetki.size() << endl;
	
	//запись в файл
	int j;
	ofstream fileo("sentences.txt");
	while (vapros.size()!=0)
	{
		j = getrandnumb(0, vapros.size() - 1);
		fileo << otmetki[j] << "~";
		for (int i = 0; i < vapros[j].size(); i++)
			fileo << vapros[j][i] << "~";
		fileo << "-----";
		for (int i = 0; i < atvet[j].size(); i++)
			fileo << atvet[j][i] << "~";
		fileo << endl;

		vapros.erase(vapros.begin() + j);
		atvet.erase(atvet.begin() + j);
		otmetki.erase(otmetki.begin() + j);

	}
	fileo.close();
	cout << "end part1\n";
	
	//optimization

	file.open("sentences.txt");
	while(!file.eof())
	{
	getline(file, str);
	if (str != "")
	{
		vapros.push_back(takeVAPROS(str));
		atvet.push_back(takeATVET(str));
		otmetki.push_back(takeOTMETKI(str));
	}
	}
	file.close();
	for (int i = 0; i < vapros.size()-1; i++) //оригиналы
	{
		if (vapros[i].size()!=0) if (vapros[i][0][0] != '*')
		for (int j = i+1; j < vapros.size(); j++) //копии
		{
			if (vapros[j] == vapros[i]) //если совпало то удалить
			{
					vapros[j] = { "*" + to_string(i) }; //присвоить номер оригинала фразы
			}
		}
	}
	int optiter = 0;
	for (int i = 0; i < vapros.size() - 1; i++) //оригиналы
	{
		if (vapros[i].size()!=0) if (vapros[i][0][0] == '*') optiter++;
	}
	cout << endl << optiter << " of " << atvet.size() << endl;

	//запись обратно в файлик
	fileo.open("sentences.txt");
	for (int j = 0; j < atvet.size(); j++)
	{
		//j = getrandnumb(0, vapros.size() - 1);
		fileo << otmetki[j] << "~";
		for (int i = 0; i < vapros[j].size(); i++)
			fileo << vapros[j][i] << "~";
		fileo << "-----";
		for (int i = 0; i < atvet[j].size(); i++)
			fileo << atvet[j][i] << "~";
		fileo << endl;

	//	vapros.erase(vapros.begin() + j);
	//	atvet.erase(atvet.begin() + j);
	//	otmetki.erase(otmetki.begin() + j);

	}
	fileo.close();
	cout << "\nend_optimization";
}


void MakeSentencesPRO_OnlyS()
{
	//языки
	setlocale(LC_ALL, "Russian"); //русский
	SetConsoleCP(1251); //укр
	SetConsoleOutputCP(1251); //укр

	/*cout << isNewDialog("2022-06-14T23:15:00", "2022-06-14T23:15:05");
	return(0);*/

	vector <vector <string>> vapros, atvet, optdata; vector <vector <int>> optdatavoc;
	vector <string> otmetki; //паралельная история к вопрос/ответам

	//паралельные вектора
	vector <string>
		message, //сообщение
		adressant, //отправитель
		dates; //дата отправки
	vector <int>
		messageid, // id сообщения
		replyid; //полученное сообщение
	vector <bool> StartedInWhole, NeverGonnaGiveYouUp; //логические дыры и новые диалоги
	bool isReply = 0, logicwhole = 1, wholevlianie = 0;
	string str, param; //вспомогательная строка
	string id, date, from_id, text, reply_to_message_id; //буфферные значения

	ifstream file("datadoubt.txt");
	while (!file.eof())
	{
		getline(file, str);

		//получение данных

		//id
		param = "\"id\":";
		if (str.find(param) != -1)
		{
			id = getparam(str, param);
			isReply = 0; //с каждым новым сообщением реплай обнуляется

			if (wholevlianie == 1) logicwhole = 0;
			else wholevlianie = 1;

		}
		//date
		param = "\"date\":";
		if (str.find(param) != -1) date = getparam(str, param).substr(1, getparam(str, param).size() - 2);
		//from_id
		param = "\"from_id\":";
		if (str.find(param) != -1) from_id = getparam(str, param).substr(1, getparam(str, param).size() - 2);
		//reply_to_message_id
		param = "\"reply_to_message_id\":";
		if (str.find(param) != -1)
		{
			reply_to_message_id = getparam(str, param);
			isReply = 1; //если реплай слуучился, то мы об этом говорим
		}
		// ЛОГИЧЕСКИЕ ДЫРЫ  "media_type": "voice_message" 
		if (str.find("voice_message") != -1 || str.find("video_message") != -1
			|| str.find("photo") != -1 || str.find("forward") != -1 || str.find("video_file") != -1)// || str.find("\"file\"")!=-1)
		{
			logicwhole = 1;
			wholevlianie = 0;
		}
		if (str.find("forward") != -1 || str.find("photo") != -1) continue; //вырезаем полностью forward-сообщения (и фото-сообщения)

		//text
		param = "\"text\":";
		if (str.find(param) != -1)
		{
			text = getparam(str, param);
			if (text.size() > 0) text = text.substr(1);
		}

		//заносим значения
		if (text.size() != 0)
		{
			message.push_back(text);
			adressant.push_back(from_id);
			dates.push_back(date);
			if (isReply == 1) replyid.push_back(stoi(reply_to_message_id)); //если реплай случился
			else replyid.push_back(-1); //если нет
			messageid.push_back(stoi(id));
			StartedInWhole.push_back(logicwhole); //записать началось ли после гс
			text = "";
		}
	}
	file.close();


	//распостранит статус начавшегося в дыре для сообщений что после отмеченных сообщений в дырах
	for (int i = 0; i < message.size(); i++)
	{
		if (StartedInWhole[i] == 1) //все сообщения в дырах
			if (replyid[i] != -1) //если они отмеченные
				if (i != 0)//message.size() - 1) //и это не крайний член
					if (!isNewDialog(dates[i], dates[i - 1])) // а также если они с одного диалога
						StartedInWhole[i - 1] = 1; //распостранить статус
	}


	/////////////////////////////////////////////НАЧИНАЯ ОТСЮДА В ВАПРОС-ВЕКТОРЫ ПОПАДАЮТ ЗНАЧЕНИЯ/////////////////////////////

	//избавляемся прямых ответов на чужой лагерь
	for (int i = message.size() - 1; i >= 0; i--)
	{
		if (replyid[i] != -1 && isThereInt(replyid[i], messageid) != -1)
		{
			if (adressant[i] != adressant[isThereInt(replyid[i], messageid)]) //adressant[isThereInt(replyid[i], messageid)] - адресант сообщения на которое отвечают //adressant[i] - адресант сообщения которое отвечает
			//cout << message[i] << " : TO : " << message[isThereInt(replyid[i], messageid)] << endl;
			{
				//пополнение базы данных
				vapros.push_back({});//создание слота
				vapros[vapros.size() - 1].push_back(message[isThereInt(replyid[i], messageid)]);
				atvet.push_back({});//создание слота
				atvet[atvet.size() - 1].push_back(message[i]);
				otmetki.push_back("[S]");
				//if (i!=message.size()-1) if (StartedInWhole[i]==1) StartedInWhole[i + 1] = 1; //тогда статус дыры передастся следующему сообщению
				
				//удаляем message[i] 
				message.erase(message.begin() + i);
				adressant.erase(adressant.begin() + i);
				dates.erase(dates.begin() + i);
				messageid.erase(messageid.begin() + i);
				replyid.erase(replyid.begin() + i);
				StartedInWhole.erase(StartedInWhole.begin() + i); //тут можно так делать
				i++;

				CheckLastMemberReverse(vapros, atvet, otmetki, optdata, optdatavoc); //проверили базу данных (последний добавленный член)
			}
		}
		else if (replyid[i] != -1 && isThereInt(replyid[i], messageid) == -1) //если это ответа на гс, видео, или чёт такое, чего нету в реплайИД
		{ //ДОБАВИЛ
			//cout << message[i] << " " << replyid[i] << isThereInt(replyid[i], messageid) << endl;
				//удаляем message[i] 
			message.erase(message.begin() + i);
			adressant.erase(adressant.begin() + i);
			dates.erase(dates.begin() + i);
			messageid.erase(messageid.begin() + i);
			replyid.erase(replyid.begin() + i);
			StartedInWhole.erase(StartedInWhole.begin() + i); //тут можно так делать
			i++;
		}
	}

	cout << "1 more time\n";

	//удаление фраз без ответов
	for (int i = 0; i < vapros.size() - 1; i++) //оригиналы
	{
		if (pusto_arr(atvet[i]) == 1 && otmetki[i] == "")
		{
			vapros.erase(vapros.begin() + i);
			atvet.erase(atvet.begin() + i);
			otmetki.erase(otmetki.begin() + i);
			i--;
			//cout << i << endl;
		}
	}
	cout << "and some time\n";

	cout << vapros.size() << " " << atvet.size() << " " << otmetki.size() << endl;

	for (int i = 0; i < vapros.size()-1; i++)
	for (int k = i+1; k < vapros.size(); k++)
		if (vapros[i] == vapros[k] && atvet[i] == atvet[k])
		{
			vapros.erase(vapros.begin() + k);
			atvet.erase(atvet.begin() + k);
			otmetki.erase(otmetki.begin() + k);
			--k;
		}

	cout << "newsize: ";
	cout << vapros.size() << " " << atvet.size() << " " << otmetki.size() << endl;

	//запись в файл
	int j=0;
	ofstream fileo("s_sentences.txt");
	while (vapros.size() != 0)
	{
		//j = getrandnumb(0, vapros.size() - 1);
		fileo << otmetki[j] << "~";
		for (int i = 0; i < vapros[j].size(); i++)
			fileo << vapros[j][i] << "~";
		fileo << "-----";
		for (int i = 0; i < atvet[j].size(); i++)
			fileo << atvet[j][i] << "~";
		fileo << endl;

		vapros.erase(vapros.begin() + j);
		atvet.erase(atvet.begin() + j);
		otmetki.erase(otmetki.begin() + j);
	}
	fileo.close();
	cout << "\nSentences(only S version) done.\n";
}
void MakeSentencesPRO()
{
	//MakeSentencesPRO_OnlyS();
	//языки
	setlocale(LC_ALL, "Russian"); //русский
	SetConsoleCP(1251); //укр
	SetConsoleOutputCP(1251); //укр

	/*cout << isNewDialog("2022-06-14T23:15:00", "2022-06-14T23:15:05");
	return(0);*/

	vector <vector <string>> vapros, atvet, optdata; vector <vector <int>> optdatavoc;
	vector <string> otmetki; //паралельная история к вопрос/ответам

	//паралельные вектора
	vector <string>
		message, //сообщение
		adressant, //отправитель
		dates; //дата отправки
	vector <int>
		messageid, // id сообщения
		replyid; //полученное сообщение
	vector <bool> StartedInWhole, NeverGonnaGiveYouUp; //логические дыры и новые диалоги
	bool isReply = 0, logicwhole = 1, wholevlianie = 0;
	string str, param; //вспомогательная строка
	string id, date, from_id, text, reply_to_message_id; //буфферные значения

	ifstream file("data.txt");
	while (!file.eof())
	{
		getline(file, str);

		//получение данных

		//id
		param = "\"id\":";
		if (str.find(param) != -1)
		{
			id = getparam(str, param);
			isReply = 0; //с каждым новым сообщением реплай обнуляется

			if (wholevlianie == 1) logicwhole = 0;
			else wholevlianie = 1;
			
		}
		//date
		param = "\"date\":";
		if (str.find(param) != -1) date = getparam(str, param).substr(1, getparam(str, param).size() - 2);
		//from_id
		param = "\"from_id\":";
		if (str.find(param) != -1) from_id = getparam(str, param).substr(1, getparam(str, param).size() - 2);
		//reply_to_message_id
		param = "\"reply_to_message_id\":";
		if (str.find(param) != -1)
		{
			reply_to_message_id = getparam(str, param);
			isReply = 1; //если реплай слуучился, то мы об этом говорим
		}
		// ЛОГИЧЕСКИЕ ДЫРЫ  "media_type": "voice_message" 
		if (str.find("voice_message") != -1 || str.find("video_message") != -1 
			|| str.find("photo") != -1 || str.find("forward") != -1 || str.find("video_file") != -1)// || str.find("\"file\"")!=-1)
		{
			logicwhole = 1;
			wholevlianie = 0;
		}
		if (str.find("forward") != -1 || str.find("photo") != -1) continue; //вырезаем полностью forward-сообщения (и фото-сообщения)

		//text
		param = "\"text\":";
		if (str.find(param) != -1)
		{
			text = getparam(str, param);
			if (text.size() > 0) text = text.substr(1);
		}

		//заносим значения
		if (text.size() != 0)
		{
			message.push_back(text);
			adressant.push_back(from_id);
			dates.push_back(date);
			if (isReply == 1) replyid.push_back(stoi(reply_to_message_id)); //если реплай случился
			else replyid.push_back(-1); //если нет
			messageid.push_back(stoi(id));
			StartedInWhole.push_back(logicwhole); //записать началось ли после гс
			text = "";
		}
	}
	file.close();

	
	//распостранит статус начавшегося в дыре для сообщений что после отмеченных сообщений в дырах
	for (int i = 0; i < message.size(); i++)
	{
		if (StartedInWhole[i] == 1) //все сообщения в дырах
			if (replyid[i] != -1) //если они отмеченные
				if (i != 0)//message.size() - 1) //и это не крайний член
					if (!isNewDialog(dates[i],dates[i-1])) // а также если они с одного диалога
						StartedInWhole[i - 1] = 1; //распостранить статус
	}
	

	//добавляем в диалог сообщения отмеченные из своего лагеря (на которые мы сами уже ответили, они стают частью контекста)
	for (int i = message.size() - 1; i >= 0; i--)
	{
		if (replyid[i] != -1 && isThereInt(replyid[i], messageid) != -1)
		{
			if (adressant[i] == adressant[isThereInt(replyid[i], messageid)]) //адресанты совпадают
			//cout << message[i] << " : TO : " << message[isThereInt(replyid[i], messageid)] << endl;
			{
				if (clearWord(message[i]) != "")
				{
					//ставим на i место отмеченное сообщение и смещаем всё остальное вправо
					message.insert(message.begin() + i, message[isThereInt(replyid[i], messageid)]);
					adressant.insert(adressant.begin() + i, adressant[isThereInt(replyid[i], messageid)]);
					dates.insert(dates.begin() + i, dates[i]); //одновременно отправлено 2 сообщения по сути
					messageid.insert(messageid.begin() + i, messageid[isThereInt(replyid[i], messageid)]);
					replyid.insert(replyid.begin() + i, -1);
					replyid[i + 1] = -1; //реплай использован(одноразовый)
					StartedInWhole.insert(StartedInWhole.begin() + i, StartedInWhole[i]);
					StartedInWhole[i] = 0; //так как сдвигается, он уже не после логической дырки
					i++; //чтобы не случилось пропусков
					//cout << "i";
				}
				else
				{
					message[i] = message[isThereInt(replyid[i], messageid)]; //заменяем месейдж
					dates[i] = dates[isThereInt(replyid[i], messageid)]; //заменяем месейдж
					replyid[i] = -1;
				}
			}
		}
	}

	cout << "\nbase done.\n";

	/////////////////////////////////////////////НАЧИНАЯ ОТСЮДА В ВАПРОС-ВЕКТОРЫ ПОПАДАЮТ ЗНАЧЕНИЯ/////////////////////////////

	//избавляемся прямых ответов на чужой лагерь
	for (int i = message.size() - 1; i >= 0; i--)
	{
		if (replyid[i] != -1 && isThereInt(replyid[i], messageid) != -1)
		{
			if (adressant[i] != adressant[isThereInt(replyid[i], messageid)]) //adressant[isThereInt(replyid[i], messageid)] - адресант сообщения на которое отвечают //adressant[i] - адресант сообщения которое отвечает
			//cout << message[i] << " : TO : " << message[isThereInt(replyid[i], messageid)] << endl;
			{
				//пополнение базы данных
				vapros.push_back({});//создание слота
				vapros[vapros.size() - 1].push_back(message[isThereInt(replyid[i], messageid)]);
				atvet.push_back({});//создание слота
				atvet[atvet.size() - 1].push_back(message[i]);
				otmetki.push_back("[S]");
				//if (i!=message.size()-1) if (StartedInWhole[i]==1) StartedInWhole[i + 1] = 1; //тогда статус дыры передастся следующему сообщению

				//удаляем message[i] 
				message.erase(message.begin() + i);
				adressant.erase(adressant.begin() + i);
				dates.erase(dates.begin() + i);
				messageid.erase(messageid.begin() + i);
				replyid.erase(replyid.begin() + i);
				StartedInWhole.erase(StartedInWhole.begin() + i); //тут можно так делать
				i++;

				CheckLastMemberReverse(vapros, atvet, otmetki, optdata, optdatavoc); //проверили базу данных (последний добавленный член)
			}
		}
		else if (replyid[i] != -1 && isThereInt(replyid[i], messageid) == -1) //если это ответа на гс, видео, или чёт такое, чего нету в реплайИД
		{ //ДОБАВИЛ
			//cout << message[i] << " " << replyid[i] << isThereInt(replyid[i], messageid) << endl;
				//удаляем message[i] 
			message.erase(message.begin() + i);
			adressant.erase(adressant.begin() + i);
			dates.erase(dates.begin() + i);
			messageid.erase(messageid.begin() + i);
			replyid.erase(replyid.begin() + i);
			StartedInWhole.erase(StartedInWhole.begin() + i); //тут можно так делать
			i++;
		}
	}

	//создание начал диалога
	NeverGonnaGiveYouUp.push_back(1); //для первого сообщение очевидно
	for (int i = 1; i < dates.size(); i++)
	{
		NeverGonnaGiveYouUp.push_back(0); //изначально это НЕ НОВЫЙ ДИАЛОГ
		if (isNewDialog(dates[i - 1], dates[i]) == 1) NeverGonnaGiveYouUp[i] = 1; //но если всё таки
		//if (NeverGonnaGiveYouUp[i] == 1) cout << message[i] << endl;
	}


	////проверочная шняга
	//for (int i = 0; i < message.size(); i++)
	//{
	//	if (NeverGonnaGiveYouUp[i] == 1)
	//	{
	//		cout << message[i] << endl;
	//	}
	//}
	//return(0);

	/*
	//существительные контекста одного диалога(не сработало из-за кривого WhatIsWord)
	for (int i = 0; i < NeverGonnaGiveYouUp.size(); i++)
	{
		if (NeverGonnaGiveYouUp[i] == 1) cout << endl << endl;
		vector <string> arr = razdel_clear_words(message[i]);
		for (int j = 0; j < arr.size(); j++)
		{
			if (WhatIsWord(arr[j])[0] == '4') cout << arr[j] << " - ";
		}
	}
	*/

	//соеденение бутербродов

	vector <string> arr; //вспомогательный массив
	vector <int> numbinmessage; //НОВЫЙ ВСПОМОГАТЕЛЬНЫЙ МАССИВ
	int num = vapros.size(); //это начало бутербродов (до этого идут прямые ответы)
	int ind;
	//cout << vapros.size() << " " << atvet.size() << " " << otmetki.size();
	//vapros.clear(); atvet.clear(); otmetki.clear();//это временное обнуление
	for (int i = 0; i < message.size() - 1; i++)
	{
		if (arr.size() == 0) { arr.push_back(message[i]); numbinmessage.push_back(i); }
		if (adressant[i] == adressant[i + 1] && NeverGonnaGiveYouUp[i + 1] != 1 && StartedInWhole[i + 1] != 1) { arr.push_back(message[i + 1]);  numbinmessage.push_back(i + 1); }
		else
		{
			if (vapros.size() > atvet.size()) atvet.push_back(arr);
			if (NeverGonnaGiveYouUp[i + 1] != 1 && StartedInWhole[i + 1] != 1) { vapros.push_back(arr); otmetki.push_back(""); }
			else if (adressant[i] == adressant[i + 1] && vapros.size() == atvet.size() || NeverGonnaGiveYouUp[i + 1] == 1)
			{
				if (StartedInWhole[numbinmessage[0]] == 1)
				{
					vapros.push_back({ "" });
					atvet.push_back(arr);
					otmetki.push_back("");
				}
				else
				{
					vapros.push_back(arr);
					atvet.push_back({ "" });
					otmetki.push_back("");
				}

			}
			else
			{
				vapros.push_back(arr); otmetki.push_back("");
			}

			//расставляем Nки
			for (int j = 0; j < arr.size(); j++)
			{
				ind = numbinmessage[j];
				if (NeverGonnaGiveYouUp[ind] == 1) otmetki[otmetki.size() - 1] = "[N]";
				else if (StartedInWhole[ind] == 1) otmetki[otmetki.size() - 1] = "[L]";
			}

			arr.clear(); numbinmessage.clear();
			arr.push_back(message[i + 1]);  numbinmessage.push_back(i + 1);
			CheckLastMemberReverse(vapros, atvet, otmetki, optdata, optdatavoc); //проверили базу данных (последний добавленный член)
		}
	}
	if (vapros.size() > atvet.size()) { vapros.pop_back(); otmetki.pop_back(); } //убираем в случае какахи


	//создание доп-связей(картинка)
	vector <string> a, b;
	//б - отвечает
	//а - бутер на который отвечают
	for (int j = 0; j < vapros.size(); j++)
	{
		a = vapros[j]; b = atvet[j];
		//if (otmetki[j]!="[L]")
		if (a.size() != 0 && b.size() != 0 && pusto(a, b) == 0) //если они не пустые
		{
			for (int i = 0; i < b.size(); i++)
			{
				if (i == 0)
				{
					if (a.size() > 1)
					{
						//1)
						atvet.push_back(b); //означает что весь бутер это ответ на...
						vapros.push_back({}); //слот
						for (int k = 1; k < a.size(); k++) vapros[vapros.size() - 1].push_back(a[k]); //добавляет не только 1, а сразу весь бутер после 1
						otmetki.push_back("");
						CheckLastMemberReverse(vapros, atvet, otmetki, optdata, optdatavoc); //проверили базу данных (последний добавленный член)
						//2)
						if (a.size() - 1 != 1)
						{
							atvet.push_back(b); //означает что весь бутер это ответ на...
							vapros.push_back({ a[a.size() - 1] });
							otmetki.push_back("");
							CheckLastMemberReverse(vapros, atvet, otmetki, optdata, optdatavoc); //проверили базу данных (последний добавленный член)
						}
					}
				}
				if (b.size() > 1 && a.size() > 1) //(последний член никогда не отвечает на одиночное сообщение)
				{
					if (i == b.size() - 1 ) //для последнего члена 
					{
						//1)
						if (i != 1) //убираем ответ второго на первое
						{
						atvet.push_back({ b[i] }); //ответ это последний член
						vapros.push_back(a);//добавляет весь бутер 
						otmetki.push_back("");
						CheckLastMemberReverse(vapros, atvet, otmetki, optdata, optdatavoc); //проверили базу данных (последний добавленный член)
						}
						//2)
						if (a.size() - 1 != 0)  //последнее на последнее
						{
							atvet.push_back({ b[i] }); //ответ это последний член
							vapros.push_back({ a[a.size() - 1] }); //вапрос это последний член
							otmetki.push_back("");
							CheckLastMemberReverse(vapros, atvet, otmetki, optdata, optdatavoc); //проверили базу данных (последний добавленный член)
						}

					}
					if (b.size() != 2 && i == 1) //для второго члена (если отвечает не на единичное сообщение)
					{
						atvet.push_back({});//слот
						for (int k = 1; k < b.size(); k++) atvet[atvet.size() - 1].push_back(b[k]); //весь бутер от 1
						vapros.push_back({ a[a.size() - 1] }); //вапрос это последний член
						otmetki.push_back("");
						CheckLastMemberReverse(vapros, atvet, otmetki, optdata, optdatavoc); //проверили базу данных (последний добавленный член)
					}
				}
			}
		}
	}

	cout << "1 more time\n";
	
	//удаление фраз без ответов
	for (int i = 0; i < vapros.size() - 1; i++) //оригиналы
	{
		if (pusto_arr(atvet[i]) == 1 && otmetki[i] == "")
		{
			vapros.erase(vapros.begin() + i);
			atvet.erase(atvet.begin() + i);
			otmetki.erase(otmetki.begin() + i);
			i--;
			//cout << i << endl;
		}
	}
	cout << "and some time\n";

	cout << vapros.size() << " " << atvet.size() << " " << otmetki.size() << endl;

	//запись в файл
	int j = 0; //если без рандома (по порядку), то это всегда ноль
	ofstream fileo("sentences.txt");
	while (vapros.size() != 0)
	{
		//j = getrandnumb(0, vapros.size() - 1);
		fileo << otmetki[j] << "~";
			for (int i = 0; i < vapros[j].size(); i++)
				fileo << vapros[j][i] << "~";
		fileo << "-----";
		for (int i = 0; i < atvet[j].size(); i++)
			fileo << atvet[j][i] << "~";
		fileo << endl;

		vapros.erase(vapros.begin() + j);
		atvet.erase(atvet.begin() + j);
		otmetki.erase(otmetki.begin() + j);
	}
	fileo.close();
	cout << "\nSentences done.\n";
}