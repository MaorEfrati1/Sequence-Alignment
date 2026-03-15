#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "cFunctions.h"
#define TABLE_LEN 676
#define SIZE_OF_MAIN_SEQUENSES 3000

int main(int argc, char *argv[])
{
    // Time Start
    double time = 0.0;
    clock_t begin = clock();

    char **seq2Arr; // sequence string array to compare with first sequence
    char mainSequence[SIZE_OF_MAIN_SEQUENSES];
    int numOfSeq; // number of sequences from file
    int chunk;
    int *scoreTable; // score table
    int *kArr;
    int *scoreArr;
    int *offsetArr;

    scoreTable = (int *)malloc(sizeof(int) * TABLE_LEN);

    // read score Table from file
    if (!readScoreTable(scoreTable, argv[1]))
    {
        fprintf(stderr, "Read Score Table error\n");
    }

    // Main seq
    printf("\nPlease Enter The Main Sequence:\n");
    scanf("%s", mainSequence);
    makeUpperStr(mainSequence);

    // read number Of Sequences from user
    printf("\nPlease enter number of sequences to compare with main sequence:\t");
    scanf("%d", &numOfSeq);

    // read sequences from user
    seq2Arr = (char **)malloc((numOfSeq) * sizeof(char *));

    scoreArr = (int *)malloc(sizeof(int) * numOfSeq);
    kArr = (int *)malloc(sizeof(int) * numOfSeq);
    offsetArr = (int *)malloc(sizeof(int) * numOfSeq);
    readSequenses(&numOfSeq, seq2Arr, mainSequence);

    prepareCalcS(mainSequence, seq2Arr, scoreTable, 0, numOfSeq, scoreArr, kArr, offsetArr);

    //  show results
    for (int i = 0; i < numOfSeq; i++)
    {
        printf("\nBest score Alignment=%d,k=%d,offset=%d", scoreArr[i], kArr[i], offsetArr[i]);
    }

    // Time End
    clock_t end = clock();
    time += (double)(end - begin) / CLOCKS_PER_SEC;
    printf("\n\nTime for parallel is: %lf\n", time);

    freeMemory(seq2Arr, numOfSeq, scoreArr, kArr, offsetArr, scoreTable);
    return 0;
}
