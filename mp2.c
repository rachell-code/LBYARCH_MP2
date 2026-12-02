// Rachel Alba
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 4
#define WIDTH 4
#define RUNS 30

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

void convertToFloat(int height, int width, int *pixels, float *resultC) {
	int i, j;
	for(i = 0; i < height; i++) {
		for(j = 0; j < width; j++) {
			resultC[i * width + j] = pixels[i * width + j] / 255.0;
		}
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
	double averageTime, averageTimeC;

	generateInput(HEIGHT, WIDTH, pixels);
	
	start = clock();
	for(i = 0; i < RUNS; i++) {
		imgCvtGrayInttoFloat(size, pixels, result);
	}
	end = clock();
	averageTime = ((double)(end - start)) / CLOCKS_PER_SEC / RUNS;

	// Calculate output in C (CORRECTNESS CHECK)
	convertToFloat(HEIGHT, WIDTH, pixels, resultC);

	/*
	start = clock();
	for(i = 0; i < RUNS; i++) {
		convertToFloat(HEIGHT, WIDTH, pixels, resultC);
	}
	end = clock();
	averageTimeC = ((double)(end - start)) / CLOCKS_PER_SEC / RUNS;
	*/ 

	printf("INPUT (height = %d, width = %d): \n", HEIGHT, WIDTH);
	printInput(HEIGHT, WIDTH, pixels);
	printf("\nRESULT: \n");
	printOutput(HEIGHT, WIDTH, result);
	printf("\nCORRECTNESS CHECK (conversion in C): \n");
	printOutput(HEIGHT, WIDTH, resultC);
	printf("\nAVERAGE EXECUTION TIME (x86)(%d run/s): %.6lf ms\n", RUNS, averageTime * 1000);
	//printf("\nAVERAGE EXECUTION TIME (C)(%d run/s): %.6lf ms\n", RUNS, averageTimeC * 1000);
	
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
