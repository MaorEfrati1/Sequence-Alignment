#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#include <mpi.h>
#include "cFunctions.h"
#define TABLE_LEN 676
#define SIZE_OF_MAIN_SEQUENSES 3000
double time; // calculate serial and parallel times

int main(int argc, char *argv[])
{
	char **seq2Arr; // sequence string array to compare with first sequence
	char mainSequence[SIZE_OF_MAIN_SEQUENSES];
	int numOfSeq; // number of sequences from file
	int chunk;
	int *scoreTable; // score table
	int *kArr;
	int *scoreArr;
	int *offsetArr;
	int myRank, numProc;

	MPI_Init(&argc, &argv);
	MPI_Comm_rank(MPI_COMM_WORLD, &myRank);
	MPI_Comm_size(MPI_COMM_WORLD, &numProc);
	scoreTable = (int *)malloc(sizeof(int) * TABLE_LEN);

	if (myRank == 0)
	{
		if (argc > 2)
		{
			// read score Table from file
			if (!readScoreTable(scoreTable, argv[1]))
			{
				MPI_Abort(MPI_COMM_WORLD, 1);
			}

			// read seq from File
			readFromFile(argv[2], mainSequence, &numOfSeq, &seq2Arr);
		}
		else
		{
			printf("\nError with reading files\n");
		}

		scoreArr = (int *)malloc(sizeof(int) * numOfSeq);
		kArr = (int *)malloc(sizeof(int) * numOfSeq);
		offsetArr = (int *)malloc(sizeof(int) * numOfSeq);

		// broadcast scoreTable
		MPI_Bcast(scoreTable, TABLE_LEN, MPI_INT, 0, MPI_COMM_WORLD);

		// Start Time
		time = MPI_Wtime();

		// broadcast numOfSeq
		MPI_Bcast(&numOfSeq, 1, MPI_INT, 0, MPI_COMM_WORLD);

		// broadcast mainSequence
		MPI_Bcast(mainSequence, sizeof(mainSequence), MPI_CHAR, 0, MPI_COMM_WORLD);

		// broadcast seq2Arr
		int lin_siz[numOfSeq];
		for (int i = 0; i < numOfSeq; i++)
		{
			lin_siz[i] = (int)strlen(seq2Arr[i]) + 1;
		}
		MPI_Bcast(&lin_siz, numOfSeq, MPI_INT, 0, MPI_COMM_WORLD);

		for (int i = 0; i < numOfSeq; i++)
		{
			MPI_Bcast(seq2Arr[i], lin_siz[i], MPI_CHAR, 0, MPI_COMM_WORLD);
		}

		chunk = (numOfSeq / (numProc - 1));
		int remainder = (numOfSeq % (numProc - 1));

		// collect results
		for (int i = 1; i < numProc; i++)
		{
			int valsToAccept = chunk;
			if (i == numProc - 1)
			{
				valsToAccept = chunk + remainder;
			}

			if ((numProc - 1) > numOfSeq)
			{
				if (myRank <= numOfSeq)
				{
					valsToAccept = 1;
					chunk = 1;
				}
				else
				{
					chunk = 0;
					valsToAccept = 0;
				}
			}
			MPI_Recv(scoreArr + (i - 1) * (chunk), valsToAccept, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
			MPI_Recv(offsetArr + (i - 1) * (chunk), valsToAccept, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
			MPI_Recv(kArr + (i - 1) * (chunk), valsToAccept, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
		}

		//  show results
		for (int i = 0; i < numOfSeq; i++)
		{
			printf("\nSequence Number: %d. \nBest score Alignment=%d, offset=%d, k=%d \n", i + 1, scoreArr[i], offsetArr[i], kArr[i]);
		}
		printf("\n\nTime for parallel is: %lf\n", MPI_Wtime() - time);
	}
	else
	{

		// broadcast scoreTable
		MPI_Bcast(scoreTable, TABLE_LEN, MPI_INT, 0, MPI_COMM_WORLD);

		// broadcast numOfSeq
		MPI_Bcast(&numOfSeq, 1, MPI_INT, 0, MPI_COMM_WORLD);
		scoreArr = (int *)malloc(sizeof(int) * numOfSeq);
		kArr = (int *)malloc(sizeof(int) * numOfSeq);
		offsetArr = (int *)malloc(sizeof(int) * numOfSeq);

		// broadcast mainSequence
		MPI_Bcast(mainSequence, sizeof(mainSequence), MPI_CHAR, 0, MPI_COMM_WORLD);

		// broadcast seq2Arr
		int lin_siz[numOfSeq];
		MPI_Bcast(&lin_siz, numOfSeq, MPI_INT, 0, MPI_COMM_WORLD);

		seq2Arr = (char **)malloc((numOfSeq) * sizeof(char *));
		for (int i = 0; i < numOfSeq; i++)
		{
			seq2Arr[i] = (char *)malloc(sizeof(char) * lin_siz[i]);
			MPI_Bcast(seq2Arr[i], lin_siz[i], MPI_CHAR, 0, MPI_COMM_WORLD);
		}

		// Split sequences to chanks
		chunk = numOfSeq / (numProc - 1); // numProc = 2 or more , master's chunk is divided between all other procs
		int start = (myRank - 1) * chunk;
		int end = myRank * chunk;

		// Handle reminder
		if (myRank == numProc - 1)
		{
			end = numOfSeq;
		}

		// more proc than compare seq
		if ((numProc - 1) > numOfSeq)
		{
			if (myRank <= numOfSeq)
			{
				chunk = 1;
				start = myRank - 1;
				end = myRank;
				prepareCalc(mainSequence, seq2Arr, lin_siz, scoreTable, start, end, scoreArr, kArr, offsetArr);
			}
			else
			{
				chunk = 0;
				start = 0;
				end = 0;
			}
		}
		else
		{
			prepareCalc(mainSequence, seq2Arr, lin_siz, scoreTable, start, end, scoreArr, kArr, offsetArr);
		}

		// at this point , each proccess knows it's start index , end index , num of seqs , main seq , array of sequences to compare
		// return results to master
		MPI_Send(scoreArr + (myRank - 1) * (chunk), end - start, MPI_INT, 0, 0, MPI_COMM_WORLD);
		MPI_Send(offsetArr + (myRank - 1) * (chunk), end - start, MPI_INT, 0, 0, MPI_COMM_WORLD);
		MPI_Send(kArr + (myRank - 1) * (chunk), end - start, MPI_INT, 0, 0, MPI_COMM_WORLD);
	}

	MPI_Finalize();
	freeMemory(seq2Arr, numOfSeq, scoreArr, kArr, offsetArr, scoreTable);

	return 0;
}
