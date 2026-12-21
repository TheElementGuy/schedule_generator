#ifndef SCHEDULE_GENERATOR_SCHEDULEGENERATOR_H
#define SCHEDULE_GENERATOR_SCHEDULEGENERATOR_H

static void print_curr(int table[], int num_teams);

static void cyclelist(int to_cycle[], int num_teams);

static void cycle(int table[], int num_teams);

void print_all(const int teams[], int num_teams, const char* league_name);

void bprint_all(const int teams[], int num_teams, const char* league_name, char* buffer);

#endif //SCHEDULE_GENERATOR_SCHEDULEGENERATOR_H
