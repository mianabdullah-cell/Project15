#include "global_functions.h"
#include "functions.h"
#include <iostream>
#include <fstream>
using namespace std;	

void menu(sentence s1)
{ 
	char choice;
	do {
		cout << "Menu Options:" << endl;
		cout << "R. Read File" << endl;
		cout << "W. Write in File" << endl;
		cout << "U. Convert to Uppercase" << endl;
		cout << "L. Convert to Lowercase" << endl;
		cout << "S. Search Word" << endl;
		cout << "F. Frequency Analysis" << endl;
		cout << "C. Compare Sentences and write in file" << endl;
		cout << "T. Concatenate Sentences and write in file" << endl;
		cout << "D. Display Sentences" << endl;
		cout << "E. Exit" << endl;
		cin >> choice;

		switch (choice) {
		case 'R':
			case 'r':
			s1.readFile();
			break;
			case 'W':
			case 'w':
				s1.writeFile();
				break;
			case 'U':
				case 'u':
				s1.toUppercase();
				break;
				case 'L':	
				case 'l':
					s1.toLowercase();
					break;
				case 'S':	
				case 's':	
					s1.SearchWord();
					break;
				case 'F':
					case 'f':
					s1.FrequencyAnalysis();
					break;
					case 'C':
					case 'c':
						s1.CompareSentences("sentence.txt", "sentence2.txt");
						break;
					case 'T':
						case 't':
						s1.concentanteSentences("sentence.txt", "sentence2.txt", "concatenated.txt");
						break;
						case 'D':
							case 'd':
							s1.printSentence();
							break;
							case 'E':
								case 'e':
								cout << "Exiting the program." << endl;
								cout << "Thank you!" << endl;
								break;
								default:
									cout << "Invalid choice. Please try again." << endl;
									break;
		}
	} while (choice != 'E' && choice != 'e');
}
int Total_Rows(const char*filename)
{
	ifstream finn;
	finn.open(filename);
	if (!finn)
	{
		cout << "Error opening file!" << endl;
		return 0;
	}
	char line[100];
	int rowCount = 0;
	while (finn.getline(line,100)) {
		rowCount++;
	}
	
	return rowCount;
}
void copyCharArray(char** &destination, const char* source, int size,int rowNo)
{
	int k = 0;
	for (int i = 0; i < size - 1 && source[i] != '\0'; i++)
	{
		destination[rowNo][i] = source[i];
		k = i;
	}
	destination[rowNo][k] = '\0'; // Ensure null-termination
}