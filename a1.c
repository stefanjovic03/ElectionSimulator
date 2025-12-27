//---------------------------------------------------------------------------------------------------------------------
// This is a program that counts the number of votes for each of these canidates individually
//
// Tutor: <tutor name (skip if you are not assigned yet)>
//
// Author: <12233317>
//---------------------------------------------------------------------------------------------------------------------

#include <stdio.h>
#include <ctype.h>

#define NUM_CANDIDATES 5 // Total numbers of candidates in the elections //
#define ERROR 1 // Error indicator //
#define CORRECT 0 // Succesful execution indicator //

// Definition of a `Candidate` structure to store ID and number of votes of each candidate //
typedef struct 
{
  char candidateID_; // Candidate ID (one character) //
  int votes_; // The number of votes a candidate receives // 
} Candidate;

// The `isUniqueID` function checks if the candidate ID is unique // 
int isUniqueID(char id, Candidate candidates[], int count) 
{
  for(int i = 0; i < count; i++) 
  {
    if(candidates[i].candidateID_ == id) 
    {
      return ERROR;
    }
  }
  return CORRECT; // Returns ERROR if the ID already exists, otherwise returns CORRECT // 
}

// The `enterCandidateIDs` function enters unique IDs for all candidates // 
void enterCandidateIDs(Candidate candidates[]) 
{
  for(int i = 0; i < NUM_CANDIDATES; i++) 
  {
    char id;
    printf("\nPlease enter an ID for candidate %d! (single letter only)\n > ", i+1);
    scanf(" %c", &id);
    while(getchar() != '\n'); // clears any remaining characters or digits (including \n) in the buffer //
    
    // Checking if the ID is unique // 
    if(isUniqueID(id, candidates, i) == ERROR) 
    {
      printf("[Error] This ID is already in use!\n");
      i--; // Requests an entry again for the same candidate, if the ID is already in use //
      continue;
    }

    // Checking if the character input is letter //
    if(!isalpha(id)) 
    {
      printf("[Error] This input is out of bounds!\n");
      i--; // Requests an entry again for the same candidate, if the user input is invalid // 
      continue;
    }

    candidates[i].candidateID_ = id; // Assignment of a valid ID to the candidate // 
  }
}

// The `enterCandidateVotes` function enters the number of votes for each candidate //
void enterCandidateVotes(Candidate candidates[]) 
{
  for (int i = 0; i < NUM_CANDIDATES; i++) 
  {
    int votes_;
    printf("\nPlease enter the amount of votes for candidate \"%c\"! (1 to 1000)\n > ", candidates[i].candidateID_);
    scanf("%d", &votes_);
    while(getchar() != '\n'); // clears any remaining characters or digits (including \n) in the buffer //

    // Checking if the number of votes is in a valid range (1 - 1000) //
    if(votes_ >= 1 && votes_ <=1000) 
    {
      candidates[i].votes_ = votes_;
    } 
    else 
    {
      printf("[Error] This input is out of bounds!\n");
      i--; // Requests an entry again for the same candidate, if the user input is invalid // 
    }
  }
}

// The `confirmInput` function asks the user to confirm the input of votes //
// Returns 1 (Yes) or 2 (No), allows re-entry if necessary // 
int confirmInput(void) 
{
  int choice;
  do 
  {
    printf("\nAre you sure the input is correct?\n 1. Yes\n 2. No\n > ");
    scanf("%d", &choice);
    while(getchar() != '\n'); // clears any remaining characters or digits (including \n) in the buffer //
    if(choice != 1 && choice !=2) 
    {
      printf("[Error] This input is out of bounds!\n");
    }
  } while (choice != 1 && choice != 2);
  return choice;
}

// The `displayResults` funciton displays the election results with percentages for each candidate // 
void displayResults(Candidate candidates[]) 
{
  int totalVotes = 0;

  // Calculating the total number of votes // 
  for(int i = 0; i < NUM_CANDIDATES; i++) 
  {
    totalVotes += candidates[i].votes_;
  }

  printf("\nThe results of the election are:\n");

  // Displaying the results for each candidate with the percentage of votes // 
  for(int i = 0; i < NUM_CANDIDATES; i++) 
  {
    double percentage = (double)candidates[i].votes_ / totalVotes * 100;
    printf(" - Candidate \"%c\": %.2f %% (%d votes).\n", candidates[i].candidateID_, percentage, candidates[i].votes_);
  }
}

// The `announceWinner` function announces the winner(s) // 
// If several candidates have the same highest number of votes, it prints a tie message // 
void announceWinner(Candidate candidates[]) 
{
  int maxVotes = 0;
  int winnerCount = 0;

  // Display of winner(s) and counting of ties // 
  for(int i = 0; i < NUM_CANDIDATES; i++) 
  {
    if(candidates[i].votes_ > maxVotes) 
    {
      maxVotes = candidates[i].votes_;
    }
  }

  printf("\nPlease congratulate the winner(s) of the election:\n");
  for(int i = 0; i < NUM_CANDIDATES; i++) 
  {
    if(candidates[i].votes_ == maxVotes) 
    {
      printf(" - Candidate \"%c\"!\n", candidates[i].candidateID_);
      winnerCount++;
    }
  }

  // Show a tie message if there are multiple winners // 
  if(winnerCount > 1) 
  {
    printf("\nThat's a %d-way tie!\n", winnerCount);
  }
}

int main(void) 
{
  Candidate candiadates[NUM_CANDIDATES];

  printf("Welcome to the Election Simulator Program!\n");

  // Enter candidate IDs // 
  enterCandidateIDs(candiadates);

  // Re-enter votes, if user is unsure // 
  do 
  {
    enterCandidateVotes(candiadates);
  } while (confirmInput() == 2);
  
  // Show results // 
  displayResults(candiadates);

  // Announcement of winner(s) // 
  announceWinner(candiadates);

  printf("\nThank you for using the Election Simulator Program!\n");

  return CORRECT;
}
