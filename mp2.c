#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 700
#define WIDTH 700
#define RUNS 30

extern void imgCvtGrayInttoFloat(int size, int* pixels, float* result);

int main() {
	//store input
	int size = HEIGHT * WIDTH;
	int pixels[HEIGHT][WIDTH];
	float* result = (float*)malloc(size*sizeof(float));
	int i, j;
	
	clock_t start, end;
	double averageTime;
	
	srand(time(NULL));
	

	/*printf("INPUT: \n");
	for(i = 0; i < HEIGHT; i++) {
		for(j = 0; j < WIDTH; j++) {
			pixels[i][j] = rand() % 256;
			printf("%d ", pixels[i][j]);
		}
		printf("\n");
	}*/ 
	
	start = clock();
	for(i = 0; i < RUNS; i++) {
		
		imgCvtGrayInttoFloat(size, &pixels[0][0], result);
		
	}
	end = clock();
	averageTime = ((double)(end - start)) / CLOCKS_PER_SEC / RUNS;
	printf("%lf", averageTime);
	
	
	/*
	printf("RESULT: \n");
	//display output
	for(i = 0; i < HEIGHT; i++) {
		for(j = 0; j < WIDTH; j++) {
			printf("%.2f ", result[i * WIDTH + j]);
		}
		printf("\n");
	}
	*/
	free(result);
	
	return 0;
}



