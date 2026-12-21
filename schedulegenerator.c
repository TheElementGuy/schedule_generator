#include "schedulegenerator.h"

#include <stdio.h>
#include <string.h>

static void print_curr(int table[], int num_teams) {
	for (int i = 0; i < num_teams / 2; i++) {
		printf("%i vs. %i\n", table[i], table[4 + i]);
	}
}

static void bprint_curr(int table[], int num_teams, char* buffer) {
	for (int i = 0; i < num_teams / 2; i++) {
		sprintf(buffer + strlen(buffer), "%i vs. %i\n", table[i], table[4 + i]);
	}
}

static void cyclelist(int to_cycle[], int num_teams) {
	int width = num_teams / 2;
	int new_pos[num_teams];
	new_pos[0] = 0;
	for (int i = 1; i < num_teams; i++) {
		if (i < width - 1) {
			new_pos[i] = i + 1;
		} else if (i > width) {
			new_pos[i] = i - 1;
		} else if (i == width - 1) {
			new_pos[i] = num_teams - 1;
		} else if (i == width) {
			new_pos[i] = 1;
		}
	}
	int actual_new_pos[num_teams];
	for (int i = 0; i < num_teams; i++) {
		actual_new_pos[new_pos[i]] = i;
	}
	int temp[num_teams];
	for (int i = 0; i < num_teams; i++) {
		temp[i] = to_cycle[actual_new_pos[i]];
	}
	for (int i = 0; i < num_teams; i++) {
		to_cycle[i] = temp[i];
	}
}

static void cycle(int table[], int num_teams) {
	int copy[num_teams];
	for (int i = 0; i < num_teams; i++) {
		copy[i] = table[i];
	}
	cyclelist(table, num_teams);
}

void print_all(const int teams[], int num_teams, const char* league_name) {
	printf("%s\nTeam  Pts  GD\n", league_name);
	int table[num_teams];
	for (int i = 0; i < num_teams; i++) {
		table[i] = teams[i];
		printf("%-6i0   +0\n", table[i]);
	}
	printf("\nSchedule\n~~~~~~~~\n\n");
	for (int i = 0; i < num_teams - 1; i++) {
		printf("Matchday %i\n", i + 1);
		print_curr(table, num_teams);
		cycle(table, num_teams);
		printf("\n");
	}
}

void bprint_all(const int teams[], int num_teams, const char* league_name, char* buffer) {
	sprintf(buffer + strlen(buffer), "%s\nTeam  Pts  GD\n", league_name);
	int table[num_teams];
	for (int i = 0; i < num_teams; i++) {
		table[i] = teams[i];
		sprintf(buffer + strlen(buffer), "%-6i0   +0\n", table[i]);
	}
	sprintf(buffer + strlen(buffer), "\nSchedule\n~~~~~~~~\n\n");
	for (int i = 0; i < num_teams - 1; i++) {
		sprintf(buffer + strlen(buffer), "Matchday %i\n", i + 1);
		bprint_curr(table, num_teams, buffer + strlen(buffer));
		cycle(table, num_teams);
		sprintf(buffer + strlen(buffer), "\n");
	}
}