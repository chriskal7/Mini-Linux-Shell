#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024
#define TOKEN_DELIM " \t\r\n\a"

int main(int argc, char *argv[]) {
  char buffer[BUFFER_SIZE];
  char *tokens[BUFFER_SIZE];
  int status;
  
  printf("\nInitializing shell...\n");
	
  while (1) {
    // Print the prompt
    printf("my_shell$ ");

    // Read input from the user
    fgets(buffer, BUFFER_SIZE, stdin);

    // Tokenize the input
    char *token = strtok(buffer, TOKEN_DELIM);
    int i = 0;
    while (token != NULL) {
      tokens[i] = token;
      i++;

      token = strtok(NULL, TOKEN_DELIM);
    }
    tokens[i] = NULL;

    // Check if the user entered the "exit" command
    if (strcmp(tokens[0], "exit") == 0) {
      printf("\nExiting...\n");
      exit(EXIT_SUCCESS);
    }
    // Check if the user entered the "cd" command (cd didn't work at the time so the program opts for chdir)
    else if (strcmp(tokens[0], "cd") == 0) {
      if (i < 2) {
        fprintf(stderr, "Error: expected argument to \"cd\"\n");
      }
      else {
        status = chdir(tokens[1]);
        if (status != 0) {
          perror("Error");
        }
      }
    }
    // Execute other commands
    else {
      // Construct the path to the command in the bin folder
      char path[BUFFER_SIZE];
      strcpy(path, "/bin/");
      strcat(path, tokens[0]);

      // Fork
      pid_t pid = fork();

      // Execute the command in the child process
      if (pid == 0) {
        status = execv(path, tokens);

        // Print an error if the command failed to execute
        if (status == -1) {
          perror("Error");
        }
        exit(EXIT_FAILURE);
      }
      // Wait for the child process to finish in the parent process
      else if (pid > 0) {
        waitpid(pid, &status, WUNTRACED);
      }
      // Print an error if fork fails
      else {
        perror("Error");
      }
    }
  }

  return 0;
}
