#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int rand_int(int min, int max) {
	srand(time(NULL));
	return (int)(rand() % (max - min) + min);
}

int main() {
	char map[] = {
		'+','-','-','-','-','-','-','+','\n',
		'|','@','.','.','.','h','.','|','\n',
		'|','.','.','.','.','.','s','|','\n',
		'|','.','s','.','s','.','.','|','\n',
		'|','.','.','.','.','h','.','|','\n',
		'+','-','-','-','-','-','-','+','\n',
		'\0'
	};
	int enemies = 3;
	int pos = 10;
	int health = 100;
	int gold = 0;
	int enemy_dir = 0;
	char key;
	while(1) {
		system("clear");
		fflush(stdout);
		printf("w: up, a: left, s:down, d: right, Control + C to quit.\n");
		printf("%s", map);
		printf("Health: %d Gold: %d\n", health, gold);
		enemy_dir = 0;
		if(map[pos + 1] == 's') enemy_dir = 1;
		if(map[pos - 1] == 's') enemy_dir = -1;
		if(map[pos + 9] == 's') enemy_dir = 9;
		if(map[pos - 9] == 's') enemy_dir = -9;
		if(enemy_dir != 0) {
			printf("You encounter the snake. f: fight, m: flee ");
			key = getchar();
			if(key == '\n') key = getchar();
			if(key == 'f') {
				printf("You attack the snake. It has been defeated.\n");
				gold += 20;
				map[pos + enemy_dir] = '.';
				enemies = 0;
				for(int i = 0; i < 54; i++) {
					if(map[i] == 's' || map[i] == 'h') {
						printf("There are still monsters around here.\n");
						goto move_loop;
					}
					else continue;
					if(i == 52) {
						if(enemies < 1) {
							printf("There are no monsters left. You won!\n");
							printf("Finished with %d health and %d gold.\n", health, gold);
							exit(0);
						}
						else {
							printf("There are still monster bodies around here.\n");
							goto move_loop;
						}
					}
				}
			}
			else {
				printf("You did not attack the snake. It bit you and you have fallen.\n");
				health = 0;
				printf("RIP - Player\n");
				printf("  Died to snake with %d gold.\n", gold);
				exit(0);
			}
		}
		enemy_dir = 0;
		if(map[pos + 1] == 'h') enemy_dir = 1;
		if(map[pos - 1] == 'h') enemy_dir = -1;
		if(map[pos + 9] == 'h') enemy_dir = 9;
		if(map[pos - 9] == 'h') enemy_dir = -9;
		if(enemy_dir != 0) {
			printf("You are approached by the hobgoblin. f: fight, m: flee ");
			key = getchar();
			if(key == '\n') key = getchar();
			if(key == 'f') {
				printf("You attack the hobgoblin. It has lost health.\n");
				health -= rand_int(20, 60);
				if(health < 1) {
					printf("The hobgoblin attacked you. You have died.\n");
					printf("RIP - Player\n");
					printf("  Died to hobgoblin with %d gold\n");
					exit(0);
				}
				printf("The hobgoblin attacks you. You are losing health.\n");
				map[pos + enemy_dir] = '.';
				key = getchar();
				if(key == '\n') key = getchar();
				if(key == 'f') {
					printf("You attack the hobgoblin. You have defeated the hobgoblin.\n");
					for(int i = 0; i < 54; i++) {
						if(map[i] == 's' || map[i] == 'h') {
							printf("There are still monsters around here.\n");
							goto move_loop;
						}
						else continue;
						if(i == 52) {
							printf("There are no monsters left. You won!\n");
							printf("Finished with %d health and %d gold.\n", health, gold);
							exit(0);
						}
					}
				}	
				else {
					printf("The hobgoblin attacked you. You have died.\n");
					printf("RIP - Player\n");
					printf("  Died to hobgoblin with %d gold\n.", gold);
					exit(0);
				}
			}
			else {
				printf("You exit the fight.\n");
				goto move_loop;
			}
		}
		move_loop:
		key = getchar();
		if(key == '\n') key = getchar();
		switch(key) {
			case 'w':
			if(pos > 18) {
				map[pos] = '.';
				pos -= 9;
				map[pos] = '@';
			}
			break;
			case 'a':
			if(pos % 9 != 1) {
				map[pos] = '.';
				pos -= 1;
				map[pos] = '@';
			}
			break;
			case 's':
			if(pos < 34) {
				map[pos] = '.';
				pos += 9;
				map[pos] = '@';
			}
			break;
			case 'd':
			if(pos % 9 != 6) {
				map[pos] = '.';
				pos += 1;
				map[pos] = '@';
			}
			break;
			default:
			printf("Invalid command\n");
			break;
		}
	
	}
	return 0;
}
