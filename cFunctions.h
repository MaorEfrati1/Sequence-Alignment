#pragma once

struct score
{
	int n; // offset
	int k; //  mutant parameter
	int score;
} typedef Score;

char *MS(char *seq, int lin_siz, int k);
int convertCharToInt(char ch);
char convertIntToChar(int n);
void prepareCalc(char *mainSequence, char **seq2Arr, int *lin_siz, int *table, int start, int end, int *scoreArr, int *kArr, int *offsetArr);
int calcScore(char *mainSequence, char *secondSequence, int lin_siz, int *table, int offset, int k);
int readScoreTable(int *scoreTable, char *fileName);
void readSequenses(int *numOfSeq, char **seq2Arr, char *mainSequence);
void makeUpperStr(char *str);
void freeMemory(char **seq2Arr, int size, int *scoreArr, int *kArr, int *offsetArr, int *scoreTable);

// serial
char *MS_s(char *seq, int k);
void prepareCalcS(char *mainSequence, char **seq2Arr, int *table, int start, int end, int *scoreArr, int *kArr, int *offsetArr);
int calcScoreS(char *mainSequence, char *secondSequence, int *table, int offset, int k);
void readFromFile(const char *filename, char *mainSequence, int *numOfSeq, char ***seq2Arr);
