#ifndef SCHEDULE_GENERATOR_MATCHPREDICTOR_H
#define SCHEDULE_GENERATOR_MATCHPREDICTOR_H

#define NUM_TURNS (120 / 10)
#define GAMES_TO_SIM 10000

typedef struct player {
	int att;
	int def;
} player;

typedef struct team {
	player def;
	player mid1;
	player mid2;
	player att;
} team;

int thresh_of(int coeff);

int id_ko(player choice1, player choice2, player op1, player op2, int id1, int id2);

void run_step(team team1, team team2, int* ball_pos, int* goals1, int* goals2);

int sim_game(team team1, team team2);

void full_predictions(team team1, team team2);

#endif //SCHEDULE_GENERATOR_MATCHPREDICTOR_H
