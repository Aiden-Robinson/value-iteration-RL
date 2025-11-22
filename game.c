/* Some Fun   */
/* Martin v. M. very old code ...  */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int score;    /* Globals */
char in[20];  // buffer for user input

/* Value Iteration Variables */
#define MAX_STATES 21
#define GAMMA 0.9
#define NUM_ITERATIONS 100
double V[MAX_STATES];    // Value function for each state
int policy[MAX_STATES];  // Optimal action for each state (1 or 2)

int user(void) {
  int i = 0;
  while (i != 1 && i != 2) {
    printf("We are at %-2d, add 1 or 2 ? ", score);
    fgets(in, 10, stdin);
    i = atoi(in);
  };
  return (i);
}

void value_iteration(void) {
  int n, s, a;
  double V_n[MAX_STATES];
  double R_a_ss_prime;
  int s_prime;
  double max_value, value;
  int best_action;

  // Initialize V to 0
  for (s = 0; s < MAX_STATES; s++) {
    V[s] = 0.0;
  }

  // Iterate to compute optimal value function
  for (n = 0; n < NUM_ITERATIONS;
       n++) {  // each iteration refines value estimates
    // Copy current V to V_n for iteration
    for (s = 0; s < MAX_STATES; s++) {
      V_n[s] = V[s];
    }

    // Update each state
    for (s = 0; s < 20; s++) {
      max_value = -1e9;
      best_action = 1;

      // Try each action (1 or 2)
      for (a = 1; a <= 2; a++) {
        s_prime = s + a;  // Next state after taking action a

        // Compute reward R^a_ss', reward we got for action a in state s
        if (s_prime >= 20) {
          R_a_ss_prime = 1.0;  // Win: positive reward
        } else {
          R_a_ss_prime = 0.0;  // Continue: no immediate reward
        }

        // Bellman update: V_n(s) = max_a (R^a_ss' + γV_{n-1}(s'))
        if (s_prime < MAX_STATES) {
          value = R_a_ss_prime + GAMMA * V_n[s_prime];
        } else {
          value = R_a_ss_prime;
        }

        if (value > max_value) {
          max_value = value;
          best_action = a;
        }
      }

      V[s] = max_value;
      policy[s] = best_action;
    }
  }
}

int computer(void) {
  int i;

  // Use value iteration policy
  if (score < 20) {
    i = policy[score];
  } else {
    i = 1;  // Fallback (shouldn't happen)
  }

  printf("We are at %-2d Computer adds %d \n", score, i);
  return (i);
}

int computer2(void) {
  if (score % 3 == 1) return (1);
  if (score % 3 == 0)
    return (2);
  else
    return (rand() % 2 + 1);
}

int main(void) {
  srand(time(NULL));
  int i;

  // Run value iteration to compute optimal policy
  value_iteration();

  printf(" Who says first 20 \n \n");
  score = 0;
  i = 0;
  while (i != 1 && i != 2) {
    printf("Who goes first: you=1 computer=2 ? ");
    fgets(in, 10, stdin);
    i = atoi(in);
  };
  if (i == 2) score = computer();
  while (score <= 20) {
    score = score + user();
    if (score >= 20) {
      printf(" YOU WIN !!\n ");
      break;
    };
    score = score + computer();
    if (score >= 20) {
      printf(" I WIN !! \n ");
      break;
    };
  };
  return (0);
};
