#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int main()
{
	string message, srcc;
	fstream file; //отсюда пишем 
	ofstream fole("data.txt"); //сюда пишем
	
	for (int i = 1; i < 150; i++) //150 здесь - это количество предпологаемых папок, если их больше : ставь число больше
	{
		file.open("D:\\vadymkon\\Проги\\SoMerson\\datacopy\\a ("+to_string(i)+ ")\\result.json");
		if (!file) { cout << i << "break"; break; }
		else
		{
			while (!file.eof())
			{
				getline(file, message);
				fole << message << endl;
			}
			file.close();
		}
		cout << i << endl;
	}
	
	fole.close();
	
	/*
	//это для сомнительных чатов откуда только прямое взять

	fole.open("datadoubt.txt");
	for (int i = 1; i < 150; i++) //150 здесь - это количество предпологаемых папок, если их больше : ставь число больше
	{
		file.open("D:\\vadymkon\\Проги\\SoMerson\\datadoubts\\a (" + to_string(i) + ")\\result.json");
		if (!file) { cout << i << "break"; break; }
		else
		{
			while (!file.eof())
			{
				getline(file, message);
				fole << message << endl;
			}
			file.close();
		}
		cout << i << endl;
	}
	fole.close();

	*/
}