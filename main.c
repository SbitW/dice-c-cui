#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
int grandom(int, int);
int main(int argc, char *argv[]){
	if(argc > 3){
		printf("引数の数が異常です\n");
		return 1; 
	}
	int res = 0;
	int num1 = 1;
	int num2 = 6;
	switch(argc){
		case 1:
			break;
		case 2:
			num2 = atoi(argv[1]);
			break;
		case 3:
			num1 = atoi(argv[1]);
			num2 = atoi(argv[2]);
			break;
		default:
			printf("引数の数が異常です\n");
			return 1;
	}
	struct timespec ts;
	timespec_get(&ts, TIME_UTC);
	srand((unsigned int)ts.tv_sec ^ (unsigned int)ts.tv_nsec ^ (unsigned int)getpid());
	if(num1 > num2){
		printf("最小値が最大値より大きくなっています\n");
		return 1;
	}	
	res = grandom(num1, num2);
	printf("%d\n", res);
	return 0;
}
int grandom(int min, int max){
	return min + (int)(rand() * (max - min + 1.0) / (1.0 + RAND_MAX));
}
