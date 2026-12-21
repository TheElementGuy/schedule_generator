#include "matchpredictor.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
            [1] [6]
8 [0] [5] 9         10 [3] [4] 11
            [2] [7]
*/

int pass_to[8] = {9, 3, 3, 11, 10, 8, 5, 5};
int lose_to[8] = {5, 6, 7, 4, 3, 0, 1, 2};

int thresh_of(int coeff) {
	int thresh;
	if (coeff < -34) {
		thresh = 11;
	} else if (coeff < -20) {
		thresh = 10;
	} else if (coeff < -11) {
		thresh = 9;
	} else if (coeff < -3) {
		thresh = 8;
	} else if (coeff < 4) {
		thresh = 7;
	} else if (coeff < 12) {
		thresh = 6;
	} else if (coeff < 21) {
		thresh = 5;
	} else if (coeff < 34) {
		thresh = 4;
	} else {
		thresh = 3;
	}
	return thresh;
}

int id_ko(player choice1, player choice2, player op1, player op2, int id1, int id2) {
	int thresh1 = thresh_of(choice1.att - op1.def);
	int thresh2 = thresh_of(choice2.att - op2.def);
	int thresh3 = thresh_of(op1.att - choice1.def);
	int thresh4 = thresh_of(op2.att - choice2.def);
	int tot1 = thresh1 - thresh3;
	int tot2 = thresh2 - thresh4;
	if (tot1 > tot2) {
		return id2;
	} else {
		return id1;
	}
}

void run_step(team team1, team team2, int* ball_pos, int* goals1, int* goals2) {
	int curr_ball_pos = *ball_pos;
	player att;
	player def;
	switch (curr_ball_pos) {
		case 0: {
			att = team1.def;
			def = team2.att;
			break;
		}
		case 1: {
			att = team1.mid1;
			def = team2.mid1;
			break;
		}
		case 2: {
			att = team1.mid2;
			def = team2.mid2;
			break;
		}
		case 3: {
			att = team1.att;
			def = team2.def;
			break;
		}
		case 4: {
			att = team2.def;
			def = team1.att;
			break;
		}
		case 5: {
			att = team2.att;
			def = team1.def;
			break;
		}
		case 6: {
			att = team2.mid1;
			def = team1.mid1;
			break;
		}
		case 7: {
			att = team2.mid2;
			def = team1.mid2;
			break;
		}
	}
	int coeff = att.att - def.def;
	int thresh = thresh_of(coeff);
	int roll1 = rand() % 6 + 1;
	int roll2 = rand() & 6 + 1;
	int total = roll1 + roll2;
	if (total == 2) {
		if (curr_ball_pos == 0 || curr_ball_pos == 1 || curr_ball_pos == 2 || curr_ball_pos == 3) {
			(*goals1)++;
			curr_ball_pos = id_ko(team2.mid1, team2.mid2, team1.mid1, team1.mid2, 6, 7);
		} else {
			(*goals2)++;
			curr_ball_pos = id_ko(team1.mid1, team1.mid2, team2.mid1, team2.mid2, 1, 2);
		}
	}
	if (total > thresh) {
		int passed_to = pass_to[curr_ball_pos];
		if (passed_to == 8) {
			(*goals2)++;
			curr_ball_pos = id_ko(team1.mid1, team1.mid2, team2.mid1, team2.mid2, 1, 2);
		} else if (passed_to == 9) {
			if (rand() % 2) {
				curr_ball_pos = 1;
			} else {
				curr_ball_pos = 2;
			}
		} else if (passed_to == 10) {
			if (rand() % 2) {
				curr_ball_pos = 6;
			} else {
				curr_ball_pos = 7;
			}
		} else if (passed_to == 11) {
			(*goals1)++;
			curr_ball_pos = id_ko(team2.mid1, team2.mid2, team1.mid1, team1.mid2, 6, 7);
		} else {
			curr_ball_pos = passed_to;
		}
	}
	(*ball_pos) = curr_ball_pos;
}

int sim_game(team team1, team team2) {
	int goals1 = 0;
	int goals2 = 0;
	int ball_pos = 0;
	if (rand() % 2) {
		ball_pos = id_ko(team1.mid1, team1.mid2, team2.mid1, team2.mid2, 1, 2);
	} else {
		ball_pos = id_ko(team2.mid1, team2.mid2, team1.mid1, team1.mid2, 6, 7);
	}
	for (int i = 0; i < NUM_TURNS; i++) {
		run_step(team1, team2, &ball_pos, &goals1, &goals2);
	}
	printf("%i-%i\n", goals1, goals2);
	if (goals1 > goals2) {
		return 1;
	} else if (goals1 < goals2) {
		return -1;
	} else {
		return 0;
	}
}

void full_predictions(team team1, team team2) {
	int win1counter = 0;
	int win2counter = 0;
	int tiecounter = 0;
	for (int i = 0; i < GAMES_TO_SIM; i++) {
		int res = sim_game(team1, team2);
		if (res == 1) {
			win1counter++;
		} else if (res == -1) {
			win2counter++;
		} else {
			tiecounter++;
		}
	}
	float tot_games = GAMES_TO_SIM * 1.0;
	printf("Final results:\nTeam 1 win: %f%%\nTeam 2 win: %f%%\nDraw: %f%%\n", win1counter * 100 / tot_games, win2counter * 100 / tot_games, tiecounter * 100 / tot_games);
}