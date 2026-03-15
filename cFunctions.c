#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cFunctions.h"
#include <omp.h>
#include <ctype.h>
#include <limits.h>

#define TABLE_LEN 676
#define SIZE_OF_SEQUENSES 2000
#define SIZE_OF_MAIN_SEQUENSES 3000

void readFromFile(const char *filename, char *mainSequence, int *numOfSeq, char ***seq2Arr)
{
  FILE *file = fopen(filename, "r");

  if (file == NULL)
  {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }

  // Read the main sequence
  // *mainSequence = (char *)malloc(sizeof(char) * SIZE_OF_MAIN_SEQUENSES);
  if (mainSequence == NULL)
  {
    perror("Memory allocation error - main sequence");
    exit(EXIT_FAILURE);
  }
  if (fscanf(file, "%s", mainSequence) != 1)
  {
    fprintf(stderr, "Error reading the main sequence from the file.\n");
    exit(EXIT_FAILURE);
  }

  // Determine the number of sequences
  if (fscanf(file, "%d", numOfSeq) != 1)
  {
    fprintf(stderr, "Error reading the number of sequences from the file.\n");
    exit(EXIT_FAILURE);
  }

  // Allocate memory for the array of sequences
  *seq2Arr = (char **)malloc(*numOfSeq * sizeof(char *));
  if (*seq2Arr == NULL)
  {
    perror("Memory allocation error - array of sequences");
    exit(EXIT_FAILURE);
  }

  // Read the additional sequences
  for (int i = 0; i < *numOfSeq; ++i)
  {
    (*seq2Arr)[i] = (char *)malloc(SIZE_OF_SEQUENSES * sizeof(char));
    if ((*seq2Arr)[i] == NULL)
    {
      perror("Memory allocation error");
      exit(EXIT_FAILURE);
    }
    if (fscanf(file, "%s", (*seq2Arr)[i]) != 1)
    {
      fprintf(stderr, "Error reading sequence %d from the file.\n", i + 1);
      exit(EXIT_FAILURE);
    }
  }

  // Close the file
  fclose(file);
}

int readScoreTable(int *scoreTable, char *fileName)
{
  FILE *ptr;
  int num;

  // Opening file in reading mode
  ptr = fopen(fileName, "r");

  if (NULL == ptr)
  {
    ptr = fopen("tableDef.txt", "r");

    if (NULL == ptr)
    {
      printf("\nFile can't be opened! \n");
      return 0;
    }
  }

  int counter = 0;

  while (fscanf(ptr, "%d", &num) == 1)
  {
    scoreTable[counter++] = num;
  }

  // Closing the file
  fclose(ptr);

  for (int i = counter; i < TABLE_LEN; i++)
  {
    scoreTable[i] = 0;
  }
  return 1;
}

void readSequenses(int *numOfSeq, char **seq2Arr, char *mainSequence)
{
  // compare sequences
  for (int i = 0; i < *numOfSeq; i++)
  {
    printf("\n%d)Please enter a sequence:", i + 1);
    seq2Arr[i] = (char *)malloc(sizeof(char) * SIZE_OF_SEQUENSES);
    scanf("%s", seq2Arr[i]);
    makeUpperStr(seq2Arr[i]);
  }
}

void makeUpperStr(char *str)
{
  for (int i = 0; i < strlen(str); i++)
    str[i] = toupper(str[i]);
}

char *MS(char *seq, int lin_siz, int k)
{
  char *newSeq = (char *)malloc(sizeof(*newSeq) * (lin_siz));
  if (!newSeq)
  {
    printf("memory allocation failed");
  }

  strcpy(newSeq, seq);
  if (k == lin_siz)
    return newSeq;

  for (int i = k; i < lin_siz; i++)
  {
    int n = convertCharToInt(newSeq[i]) + 1;
    if (n == 91) // beyond Z
      n -= 26;
    newSeq[i] = convertIntToChar(n);
  }
  return newSeq;
}

int convertCharToInt(char ch)
{
  return (int)ch;
}

char convertIntToChar(int n)
{
  return (char)n;
}

int calcScore(char *mainSequence, char *secondSequence, int lin_siz, int *table, int offset, int k)
{
  int score = 0;
  char *newSecondSequence = MS(secondSequence, lin_siz, k);
  for (int i = 0; i < lin_siz - 1; i++)
  {
    int row = convertCharToInt(mainSequence[i + offset]) - 65;
    int col = convertCharToInt(newSecondSequence[i]) - 65;
    score += (table[row * 26 + col]);
  }
  return score;
}

void prepareCalc(char *mainSequence, char **seq2Arr, int *lin_siz, int *table, int start, int end, int *scoreArr, int *kArr, int *offsetArr)
{
#pragma omp parallel for
  for (int i = start; i < end; i++)
  {
    int maxOffset = (strlen(mainSequence) + 1) - lin_siz[i];
    int maxk = lin_siz[i];

    // if seq 2 Longer than main Sequence
    if ((strlen(mainSequence) + 1) < lin_siz[i]) // remove after adding check to input
    {
      fprintf(stderr, "\nCompare error!\nSequence for compare Longer than the Main Sequence \n\n");
      fprintf(stderr, "Sequence Number: %d\n\n", i);
      scoreArr[i] = -100000000;
      kArr[i] = -100000000;
      offsetArr[i] = -100000000;
    }

    // if seq 2 equal to main Sequence
    else if ((strlen(mainSequence) + 1) == lin_siz[i])
    {
      scoreArr[i] = calcScore(mainSequence, seq2Arr[i], lin_siz[i], table, 0, maxk);
      kArr[i] = lin_siz[i];
      offsetArr[i] = 0;
    }

    // if seq 2 shorter
    else
    {
      Score *localScores = (Score *)malloc(sizeof(Score) * (maxOffset + 1) * (maxk + 1));
      int maxScore = INT_MIN;
#pragma omp parallel for reduction(max : maxScore)
      for (int p = 0; p <= maxOffset; p++)
      {
        for (int k = 0; k <= maxk; k++)
        {
          int tempScoreVal = calcScore(mainSequence, seq2Arr[i], lin_siz[i], table, p, k);
          struct score tempScore = {p, k, tempScoreVal};
          localScores[p * (maxk + 1) + k] = tempScore;
          if (tempScore.score > maxScore)
            maxScore = tempScore.score;
        }
      }

// locating the best k and offset
#pragma omp parallel for
      for (int j = 0; j < (maxk + 1) * (maxOffset + 1); j++)
      {
        if (localScores[j].score == maxScore)
        {
          scoreArr[i] = localScores[j].score;
          kArr[i] = localScores[j].k;
          offsetArr[i] = localScores[j].n;
          j = (maxk + 1) * (maxOffset + 1); // kill loop
        }
      }
    }
  }
}

void freeMemory(char **seq2Arr, int size, int *scoreArr, int *kArr, int *offsetArr, int *scoreTable)
{
  for (int i = 0; i < size; i++)
  {
    free(seq2Arr[i]);
  }

  free(seq2Arr);
  free(scoreArr);
  free(kArr);
  free(offsetArr);
  free(scoreTable);
}

// Serial******************************************************************************************8

char *MS_S(char *seq, int k)
{
  char *newSeq = (char *)malloc(sizeof(*newSeq) * (strlen(seq) + 1));
  if (!newSeq)
  {
    printf("memory allocation failed");
  }

  strcpy(newSeq, seq);
  if (k == strlen(seq))
    return newSeq;

  for (int i = k; i < strlen(newSeq); i++)
  {
    int n = convertCharToInt(newSeq[i]) + 1;
    if (n == 91) // beyond Z
      n -= 26;
    newSeq[i] = convertIntToChar(n);
  }
  return newSeq;
}

int calcScoreS(char *mainSequence, char *secondSequence, int *table, int offset, int k)
{
  int score = 0;
  char *newSecondSequence = MS_S(secondSequence, k);
  for (int i = 0; i < strlen(secondSequence); i++)
  {
    int row = convertCharToInt(mainSequence[i + offset]) - 65;
    int col = convertCharToInt(newSecondSequence[i]) - 65;
    score += (table[row * 26 + col]);
  }
  return score;
}

void prepareCalcS(char *mainSequence, char **seq2Arr, int *table, int start, int end, int *scoreArr, int *kArr, int *offsetArr)
{
  for (int i = start; i < end; i++)
  {
    int maxOffset = strlen(mainSequence) - strlen(seq2Arr[i]);

    int maxk = strlen(seq2Arr[i]);

    // if seq 2 Longer than main Sequence
    if (strlen(mainSequence) < strlen(seq2Arr[i])) // remove after adding check to input
    {
      fprintf(stderr, "\nCompare error!\nSequence for compare Longer than the Main Sequence \n\n");
      fprintf(stderr, "Sequence Number: %d\n\n", i);
      scoreArr[i] = -100000000;
      kArr[i] = -100000000;
      offsetArr[i] = -100000000;
    }

    // if seq 2 equal to main Sequence
    else if (strlen(mainSequence) == strlen(seq2Arr[i]))
    {
      scoreArr[i] = calcScoreS(mainSequence, seq2Arr[i], table, 0, maxk);
      kArr[i] = strlen(seq2Arr[i]);
      offsetArr[i] = 0;
    }

    // if seq 2 shorter
    else
    {
      Score *localScores = (Score *)malloc(sizeof(Score) * (maxOffset + 1) * (maxk + 1));
      int maxScore = INT_MIN;
      for (int p = 0; p <= maxOffset; p++)
      {
        for (int k = 0; k <= maxk; k++)
        {
          int tempScoreVal = calcScoreS(mainSequence, seq2Arr[i], table, p, k);
          struct score tempScore = {p, k, tempScoreVal};
          localScores[p * (maxk + 1) + k] = tempScore;
          if (tempScore.score > maxScore)
            maxScore = tempScore.score;
        }
      }

      // locating the best k and offset
      for (int j = 0; j < (maxk + 1) * (maxOffset + 1); j++)
      {
        if (localScores[j].score == maxScore)
        {
          scoreArr[i] = localScores[j].score;
          kArr[i] = localScores[j].k;
          offsetArr[i] = localScores[j].n;
          j = (maxk + 1) * (maxOffset + 1); // kill loop
        }
      }
    }
  }
}
