#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <conio.h>

#include "schedulegenerator.h"
#include "matchpredictor.h"

#define NUM_TEAMS 8

void dec2romanstr(char* string) {
	int num = atoi(string);
	int del[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1}; // Key value in Roman counting
	char * sym[] = { "M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I" }; //Symbols for key values
	char res[64] = "\0";         //result string
	int i = 0;                   //
	while (num) {                 //while input number is not zero
		while (num / del[i]) {      //while a number contains the largest key value possible
			strcat(res, sym[i]); //append the symbol for this key value to res string
			num -= del[i];       //subtract the key value from number
		}
		i++;                     //proceed to the next key value
	}
	for (int i = 0; i < strlen(res); i++) {
		string[i] = res[i];
	}
}

int main(void) {
	srand(time(NULL));
	char copy_buffer[4000] = "";
	printf("Please enter year: ");
	char yearroman[50];
	fgets(yearroman, 50, stdin);
	printf("Please enter first striker: ");
	char buffer[1600] = "";
	char curr_striker[50];
	char year[100] = "YEAR ";
	dec2romanstr(yearroman);
	strcat(year, yearroman);
	for (int i = 0; i < NUM_TEAMS * 2; i++) {
		fgets(curr_striker, 50, stdin);
		int pos = strlen(curr_striker);
		curr_striker[pos - 1] = '\0';
		char tnum[40];
		itoa(i + 1, tnum, 10);
		strcat(buffer, tnum);
		strcat(buffer, " ");
		if (i < 9) {
			strcat(buffer, " ");
		}
		strcat(buffer, curr_striker);
		strcat(buffer, " - 0\n");
		if (i < NUM_TEAMS * 2 - 1) {
			printf("Please enter next striker (#%i): ", i + 2);
		}
	}
	int teams[NUM_TEAMS];
	int teams2[NUM_TEAMS];
	for (int i = 0; i < NUM_TEAMS; i++) {
		char input[50];
		printf("Please enter teams in Premier Division (%i of 8): ", i + 1);
		fgets(input, 50, stdin);
		teams[i] = atoi(input);
	}
	for (int i = 0; i < NUM_TEAMS; i++) {
		char input[50];
		printf("Please enter teams in Division One (%i of 8): ", i + 1);
		fgets(input, 50, stdin);
		teams[i] = atoi(input);
	}
	sprintf(copy_buffer, "%s\n\n", year);
	bprint_all(teams, NUM_TEAMS, "Premier Division", copy_buffer + strlen(copy_buffer));
	bprint_all(teams2, NUM_TEAMS, "Division One", copy_buffer + strlen(copy_buffer));
	sprintf(copy_buffer + strlen(copy_buffer), "Play-off\nTBD vs. TBD\n\n");
	int remaining = 8;
	sprintf(copy_buffer + strlen(copy_buffer), "Cup\n\nRound 1 (MD2)\n");
	int teamscpy[NUM_TEAMS];
	int teams2cpy[NUM_TEAMS];
	for (int i = 0; i < NUM_TEAMS; i++) {
		teamscpy[i] = teams[i];
		teams2cpy[i] = teams2[i];
	}
	while (remaining > 0) {
		const int h = rand() % remaining;
		const int a = rand() % remaining;
		sprintf(copy_buffer + strlen(copy_buffer), "%i vs. %i\n", teamscpy[h], teams2cpy[a]);
		if (h != remaining) {
			teamscpy[h] = teamscpy[remaining - 1];
		}
		if (a != remaining) {
			teams2cpy[a] = teams2cpy[remaining - 1];
		}
		remaining--;
	}
	remaining = 4;
	sprintf(copy_buffer + strlen(copy_buffer), "\nRound 2 (MD3)\n");
	for (int i = 0; i < remaining; i++) {
		sprintf(copy_buffer + strlen(copy_buffer), "TBD vs. TBD\n");
	}
	remaining /= 2;
	sprintf(copy_buffer + strlen(copy_buffer), "\nSemi-final (MD5)\n");
	for (int i = 0; i < remaining; i++) {
		sprintf(copy_buffer + strlen(copy_buffer), "TBD vs. TBD\n");
	}
	remaining /= 2;
	sprintf(copy_buffer + strlen(copy_buffer), "\nFinal (MD6)\n");
	for (int i = 0; i < remaining; i++) {
		sprintf(copy_buffer + strlen(copy_buffer), "TBD vs. TBD\n");
	}
	sprintf(copy_buffer + strlen(copy_buffer), "\nGolden Boot\n1. TBD\n2. TBD\n3. TBD\n\nGoals by each team's striker\n");
	sprintf(copy_buffer + strlen(copy_buffer), "%s", buffer);
	sprintf(copy_buffer + strlen(copy_buffer), "\nMidfielders/defenders:\n\n\nFINAL EARNINGS:\n");
	for (int i = 1; i < NUM_TEAMS * 2 + 1; i++) {
		char league[50];
		bool prem = false;
		for (int j = 0; j < NUM_TEAMS; j++) {
			if (teams[j] == i) {
				prem = true;
				break;
			}
		}
		if (prem) {
			strcpy(league, "Premier Division");
		} else {
			strcpy(league, "Division One");
		}
		sprintf(copy_buffer + strlen(copy_buffer), "%-3iCup: TBD %s: TBD\n", i, league);
	}

	printf("%s", copy_buffer);

	printf("Copying to clipboard...\n");
	OpenClipboard(NULL);
	EmptyClipboard();

	HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, strlen(copy_buffer) + 1);
	memcpy(GlobalLock(mem), copy_buffer, strlen(copy_buffer) + 1);

	GlobalUnlock(mem);

	SetClipboardData(CF_TEXT, mem);
	CloseClipboard();
	printf("Done!\n");
	printf("Press any key to continue...");
	_getch();
}