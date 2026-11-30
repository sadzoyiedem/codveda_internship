#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void welcome(int num_attempts);
void clear_buffer(void);
void divider(void);
void validator(int* variable);
void exit_message(void);

#define MAX_ATTEPMTS 3

int main(void)
{
  //seed the random number generator 
  srand(time(NULL));

  char user_choice = 'n';
  do
  {
    welcome(MAX_ATTEPMTS);
    int user_max_range = 0;
    printf("\nEnter the max value for the range of values you want to guess from: ");
    validator(&user_max_range);


    int actual_num = (rand() % user_max_range) + 1;

    int attempts;
    int users_guess = 0;
    
    for (attempts = 0; attempts < MAX_ATTEPMTS; attempts++)
    {
      printf("Try to guess the number from 1 - %d: ", user_max_range);
      validator(&users_guess);

      if (actual_num == users_guess)
      {
        printf("You guessed right. The number was %d\n", actual_num);
        break;
      }
      else if (users_guess < actual_num)
      {
        printf("Too low! Try again.\n");
      }
      else 
      {
        printf("Too high! Try again.\n");
      }
    }

    if (attempts == MAX_ATTEPMTS)
    {
      printf("Sorry you are out of attempts. The number was %d\n", actual_num);
    }

    clear_buffer();
    printf("\nDo you want to play again (y/n): ");
    while(!scanf("%c", &user_choice))
    {
      printf("Invalid input! Re-enter choice: ");
      clear_buffer();
    }

    if(user_choice == 'n' || user_choice == 'N')
      exit_message();
  
  } while (user_choice == 'y' || user_choice == 'Y');
  

  return 0;
}

void welcome(int num_attempts)
{
  divider();
  printf("\nNUMBER GUESSING GAME V1\n");
  divider();
  printf("Welcome to the number guessing game.\nYou have %d attempts to try and guess the number.\n", num_attempts );
  // divider();
}

void clear_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void divider(void)
{
  printf("\n---------------------------------------------------------------\n");
}

void validator(int* variable)
{
  while(!scanf("%d", variable))
  {
    printf("Invalid input! Re-enter value: ");
    clear_buffer();
  }
}

void exit_message(void){
  printf("\nThank you for playing the game.\nSee you again. ");
}