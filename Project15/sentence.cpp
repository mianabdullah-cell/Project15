#include "sentence.h"
#include "functions.h"
#include "global_functions.h"
#include <fstream>
#include <iostream>
using namespace std;


sentence::sentence()
{
	rows = 0;
	cols = 0;
	sentences = nullptr;
	UpperCase = nullptr;
	LowerCase = nullptr;
}
sentence::sentence(int r, int c)
{
	rows = r;
	cols = c;
	sentences = new char* [rows];
	UpperCase = new char* [rows];
	LowerCase = new char* [rows];
	for (int i = 0; i < rows; i++)
	{
		sentences[i] = new char[cols];
		UpperCase[i] = new char[cols];
		LowerCase[i] = new char[cols];
	}
	
}
sentence::~sentence()
{
	for (int i = 0; i < rows; i++)
	{
		delete[] sentences[i];
		delete[] UpperCase[i];
		delete[] LowerCase[i];
	}
	delete[] sentences;
	delete[] UpperCase;
	delete[] LowerCase;
}
void sentence::readFile()
{
	ifstream fin;
	fin.open("sentence.txt");
	if (!fin)
	{
		cout << "Error opening file!" << endl;
		return;
	}
	
	char temp[100];
	int rowNo = 0;
	rowNo=Total_Rows("sentence.txt");
	rows = rowNo;
	for (int i = 0; i < rows; i++)
	{
		fin.getline(temp, 100);
		copyCharArray(sentences, temp, cols,i);
		
	}
	fin.close();
}
void sentence::writeFile() const
{
	ofstream fout;
	fout.open("output.txt");
	if (!fout)
	{
		cout << "Error opening file!" << endl;
		return;
	}
	for (int k = 0; k < rows; k++)
	{
		for (int i = 0; sentences[k][i] != '\0'; i++)
		{
			fout << sentences[k][i];
		}
		fout << endl;
	}
	fout.close();
}
void sentence::toUppercase()
{
	int r = 0;
	for (int k = 0; k < rows; k++)
	{
		for (int i = 0; sentences[k][i] != '\0'; i++)
		{
			if (sentences[k][i] >= 'a' && sentences[k][i] <= 'z')
			{
				UpperCase[k][i] = sentences[k][i] - 32;
			}
			else
			{
				UpperCase[k][i] = sentences[k][i];
			}
			r = i;
		}
		UpperCase[k][r+1] = '\0';
	}
}
void sentence::toLowercase()
{
	int r = 0;
	for (int k = 0; k < rows; k++)
	{
		for (int i = 0; sentences[k][i] != '\0'; i++)
		{
			if (sentences[k][i] >= 'A' && sentences[k][i] <= 'Z')
			{
				LowerCase[k][i] = sentences[k][i] + 32;
			}
			else
			{
				LowerCase[k][i] = sentences[k][i];
			}
			r = i;
		}
		LowerCase[k][r + 1] = '\0';
			
	}
}
void sentence::SearchWord()
{
	char word[100] = {};
	cout << "Enter the word to search: ";
	cin >> word;
	bool found = false;
	for (int j = 0; j < rows; j++)
	{
		for (int i = 0;sentences[j][i]!='\0'; i++)
		{
			if(word[0]==sentences[j][i])
			{
				int k = 0;
				int temp = i;
				while (word[k] != '\0' && sentences[j][temp] != '\0' && word[k] == sentences[j][temp])
				{
					k++;
					temp++;
				}
				if (word[k] == '\0')
				{
					found = true;
					cout << "Word found in sentence " << j + 1 << " at position " << i + 1 << endl;
				}
			}
		}
	}
}
int  sentence::FrequencyAnalysis() 
{
	char word[100] = {};
	cout << "Enter the word to find frequency: ";
	cin >> word;
	int frequency = 0;
	for (int j = 0; j < rows; j++)
	{
		for (int i = 0; sentences[j][i] != '\0'; i++)
		{
			if (word[0] == sentences[j][i])
			{
				int k = 0;
				int temp = i;
				while (word[k] != '\0' && sentences[j][temp] != '\0' && word[k] == sentences[j][temp])
				{
					k++;
					temp++;
				}
				if (word[k] == '\0')
				{
					frequency++;
					
				}
			}
		}
	}
	cout << "The frequency of the word \"" << word << "\" is: " << frequency << endl;
	return frequency;
}
void sentence::CompareSentences(const char* filename1,const char* filename2)
{
	ifstream fin1(filename1);
	ifstream fin2(filename2);

	if (!fin1 || !fin2)
	{
		cout << "Error opening files!" << endl;
		return;
	}

	char line1[100], line2[100];
	char commonWords[100][100]; 
	int commonCount = 0;

	while (fin1.getline(line1, 100) && fin2.getline(line2, 100))
	{
		
		char word1[100][100];
		int w1 = 0, i = 0, j = 0;
		while (line1[i] != '\0')
		{
			if (line1[i] != ' ')
			{
				word1[w1][j++] = line1[i];
			}
			else
			{
				word1[w1][j] = '\0';
				w1++; j = 0;
			}
			i++;
		}
		word1[w1][j] = '\0';
		w1++;

		
		char word2[100][100];
		int w2 = 0; i = 0; j = 0;
		while (line2[i] != '\0')
		{
			if (line2[i] != ' ')
			{
				word2[w2][j++] = line2[i];
			}
			else
			{
				word2[w2][j] = '\0';
				w2++; j = 0;
			}
			i++;
		}
		word2[w2][j] = '\0';
		w2++;

		
		for (int a = 0; a < w1; a++)
		{
			for (int b = 0; b < w2; b++)
			{
				bool match = true;
				int k = 0;
				while (word1[a][k] != '\0' && word2[b][k] != '\0')
				{
					if (word1[a][k] != word2[b][k])
					{
						match = false;
						break;
					}
					k++;
				}
				if (match && word1[a][k] == '\0' && word2[b][k] == '\0')
				{
					
					int c = 0;
					while (word1[a][c] != '\0')
					{
						commonWords[commonCount][c] = word1[a][c];
						c++;
					}
					commonWords[commonCount][c] = '\0';
					commonCount++;
				}
			}
		}
	}

	
	cout << "Common words found:\n";
	for (int i = 0; i < commonCount; i++)
	{
		cout << commonWords[i] << endl;
	}

	
	ofstream fout("commonwords.txt");
	if (!fout)
	{
		cout << "Error opening output file!" << endl;
		return;
	}
	for (int i = 0; i < commonCount; i++)
	{
		fout << commonWords[i] << endl;
	}
	fout.close();

	fin1.close();
	fin2.close();
}
void sentence::concentanteSentences(const char*filename1,const char*filename2,const char*filename3)
{
	
		ifstream fin1(filename1);
		ifstream fin2(filename2);
		ofstream fout(filename3); 

		if (!fin1 || !fin2 || !fout) {
			cout << "Error opening one or more files!" << endl;
			return;
		}

		char line1[100], line2[100];

		while (fin1.getline(line1, 100) && fin2.getline(line2, 100)) {
			
			cout << line1 << " " << line2 << endl;

			fout << line1 << " " << line2 << endl;
		}

		fin1.close();
		fin2.close();
		fout.close();

		cout << "Concatenated sentences written to " << filename3 << endl;
	
}
void sentence::printSentence() const
{
	int k = 0;
	cout << "Original Sentences:" << endl;
	while (k < rows)
	{
		for (int i = 0; sentences[k][i] != '\0'; i++)
		{
			cout << sentences[k][i];
		}
		k++;
		cout << endl;
	}
	k = 0;
	cout << "After Converting to Uppercase:" << endl;
	while (k < rows)
	{
		for (int i = 0; UpperCase[k][i] != '\0'; i++)
		{
			cout << UpperCase[k][i];
		}
		k++;
		cout << endl;
	}
	k = 0;
	cout << "After Converting to Lowercase:" << endl;
	while(k<rows)
	{
		for (int i = 0; LowerCase[k][i] != '\0'; i++)
		{
			cout << LowerCase[k][i];
		}
		k++;
		cout << endl;
	}
}
