#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 4
#define WIDTH 4
#define RUNS 1

extern void imgCvtGrayInttoFloat(int size, int* pixels, float* result);

int main() {
	//store input
	int size = HEIGHT * WIDTH;
	int pixels[HEIGHT][WIDTH];
	float* result = (float*)malloc(size*sizeof(float));
	float resultC[HEIGHT][WIDTH];
	int i, j;
	
	clock_t start, end;
	double averageTime;
	
	srand(time(NULL));
	

	printf("INPUT (height = %d, width = %d): \n", HEIGHT, WIDTH);
	for(i = 0; i < HEIGHT; i++) {
		for(j = 0; j < WIDTH; j++) {
			pixels[i][j] = rand() % 256;
			printf("%d ", pixels[i][j]);
		}
		printf("\n");
	} 
	
	start = clock();
	for(i = 0; i < RUNS; i++) {
		imgCvtGrayInttoFloat(size, &pixels[0][0], result);
	}
	end = clock();

	
	printf("\nRESULT: \n");
	//display output
	for(i = 0; i < HEIGHT; i++) {
		for(j = 0; j < WIDTH; j++) {
			printf("%.2f ", result[i * WIDTH + j]);
		}
		printf("\n");
	}

	printf("\nCORRECTNESS CHECK (conversion in C): \n");
	for(i = 0; i < HEIGHT; i++) {
		for(j = 0; j < WIDTH; j++) {
			resultC[i][j] = pixels[i][j] / 255.0;
			printf("%.2f ", resultC[i][j]);
		}
		printf("\n");
	}

	averageTime = ((double)(end - start)) / CLOCKS_PER_SEC / RUNS;
	printf("\nAVERAGE EXECUTION TIME (%d run/s): %lf", RUNS, averageTime);
	
	free(result);
	
	return 0;
}



