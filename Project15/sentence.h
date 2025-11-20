#pragma once

class sentence
{
	private:
		char** sentences;
		int rows;
		int cols;
		char** UpperCase;
		char** LowerCase;

public:
	sentence();
	sentence(int r, int c);
		~sentence();
		void readFile();	
		void writeFile() const;
		void toUppercase();
		void toLowercase();
		void SearchWord();
		int FrequencyAnalysis();
		void CompareSentences(const char* filename1,const  char* filename2);
		void concentanteSentences(const char*filename1,const char* filename2, const char* filename3);
		void printSentence() const;
		
		
};
