/*
 * Copyright (C) 2026 @SbitW
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://gnu.org>.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>
int grandom(int, int);
int parseInt(const char*, int*);
int main(int argc, char *argv[]){
	if(argc > 4){
		fprintf(stderr, "引数の数が異常です\n");
		return 1; 
	}
	int res = 0;
	int times = 1;
	int num1 = 1;
	int num2 = 6;
	switch(argc){
		case 1:
			break;
		case 2:
			if(parseInt(argv[1], &times) != 0){
				fprintf(stderr, "回数: %s は異常な値です\n", argv[1]);
				return 1;
			}
			break;
		case 3:
			if(parseInt(argv[1], &times) != 0){
				fprintf(stderr, "回数: %s は異常な値です\n", argv[1]);
				return 1;
			}
			if(parseInt(argv[2], &num2) != 0){
				fprintf(stderr, "上限値: %s は異常な値です\n", argv[2]);
				return 1;
			}
			break;
		case 4:
			if(parseInt(argv[1], &times) != 0){
				fprintf(stderr, "回数: %s は異常な値です\n", argv[1]);
				return 1;
			}
			if(parseInt(argv[2], &num1) != 0){
				fprintf(stderr, "下限値: %s は異常な値です\n", argv[2]);
				return 1;
			}
			if(parseInt(argv[3], &num2) != 0){
				fprintf(stderr, "上限値: %s は異常な値です\n", argv[3]);
				return 1;
			}
			break;
		default:
			fprintf(stderr, "引数の数が異常です\n");
			return 1;
	}
	struct timespec ts;
	timespec_get(&ts, TIME_UTC);
	srand((unsigned int)ts.tv_sec ^ (unsigned int)ts.tv_nsec ^ (unsigned int)getpid());
	if(num1 > num2){
		fprintf(stderr, "最小値が最大値より大きくなっています\n");
		return 1;
	}
	if(times < 1){
		fprintf(stderr, "回数が1未満です\n");
		return 1;
	}
	for(int i = 0; i < times; i++){
		res = grandom(num1, num2);
		printf("%d\n", res);
	}	
	return 0;
}
int grandom(int min, int max){
	return min + (int)(rand() * (max - min + 1.0) / (1.0 + RAND_MAX));
}
int parseInt(const char *input, int *output){
	char *end;
	errno = 0;
	long lnum = strtol(input, &end, 10);
	if(errno != 0
		|| end == input
		|| *end != '\0'
		|| lnum < INT_MIN
		|| lnum > INT_MAX){
			return 1;
		}
	*output = (int)lnum;
	return 0;
}
