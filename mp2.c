#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 3
#define WIDTH 4
#define RUNS 1

extern void imgCvtGrayInttoFloat(int size, int* pixels, float* result);

void generateInput(int height, int width, int *pixels) {
	int i, j;

	srand(time(NULL));

	for(i = 0; i < height; i++) {
		for(j = 0; j < width; j++) {
			pixels[i * width + j] = rand() % 256;
		}
	}
}

void printInput(int height, int width, int *pixels) {
	int i, j;

	for(i = 0; i < height; i++) {
		for(j = 0; j < width; j++) {
			printf("%d ", pixels[i * width + j]);
		}
		printf("\n");
	}
}

void printOutput(int height, int width, float *pixels) {
	int i, j;

	for(i = 0; i < height; i++) {
		for(j = 0; j < width; j++) {
			printf("%.2f ", pixels[i * width + j]);
		}
		printf("\n");
	}
}


int main() {
	//store input
	int size = HEIGHT * WIDTH;
	int* pixels = (int*)malloc(size*sizeof(int));
	float* result = (float*)malloc(size*sizeof(float));
	float* resultC = (float*)malloc(size*sizeof(float));
	
	int i, j;
	
	clock_t start, end;
	double averageTime;

	generateInput(HEIGHT, WIDTH, pixels);
	
	start = clock();
	for(i = 0; i < RUNS; i++) {
		imgCvtGrayInttoFloat(size, pixels, result);
	}
	end = clock();
	averageTime = ((double)(end - start)) / CLOCKS_PER_SEC / RUNS;

	// Calculate output in C (CORRECTNESS CHECK)
	for(i = 0; i < HEIGHT; i++) {
		for(j = 0; j < WIDTH; j++) {
			resultC[i * WIDTH + j] = pixels[i * WIDTH + j] / 255.0;
		}
	}

	printf("INPUT (height = %d, width = %d): \n", HEIGHT, WIDTH);
	printInput(HEIGHT, WIDTH, pixels);
	printf("\nRESULT: \n");
	printOutput(HEIGHT, WIDTH, result);
	printf("\nCORRECTNESS CHECK (conversion in C): \n");
	printOutput(HEIGHT, WIDTH, resultC);
	printf("\nAVERAGE EXECUTION TIME (%d run/s): %.6lf ms\n", RUNS, averageTime * 1000);
	
	free(result);
	free(resultC);
	free(pixels);
	
	return 0;
}


/*
	nasm -f win64 asmfile.asm
	gcc -c cfile.c -o cfile.obj -m64
	gcc cfile.obj asmfile.obj -o cfile.exe -m64
	cfile.exe
*/
