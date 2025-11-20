#include "sentence.h"
#include "functions.h"
#include "global_functions.h"
#include <iostream>
using namespace std;

int main()
{
	int rows = 5;
	int cols = 100; 
	sentence mySentence(rows, cols);
	menu(mySentence);

	return 0;
}