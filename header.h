#ifndef HEADER_H
#define HEADER_H   

#include <stdio.h>        
#include <string.h>      
#include <stdlib.h>      
#include <stdio_ext.h>   
#include <sys/types.h>   
#include <sys/stat.h>    
#include <fcntl.h>      
#include <unistd.h>      
#include <signal.h>      
#include <sys/wait.h>    

// Command type macros
#define BUILTIN		1      // Built-in commands
#define EXTERNAL	2      // External Linux commands
#define NO_COMMAND  3      // Invalid command

// ANSI color codes for terminal output
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

// Global variables (defined in other source files)
extern char *builtins[];                  // Built-in command list
extern char *external_commands[152];     // External command list
extern int pid;                          // Current child PID
extern char *new_prompt;                // Current shell prompt
extern char *new_string;                // Latest input command

// Linked list node for job control
typedef struct node
{
    int pid;                 // Process ID
    char process[50];       // Command name
    struct node *next;      // Pointer to next node
} plist;

extern plist *head;        // Head of job linked list

// Function prototypes
void scan_input(char *prompt, char *input_string);   // Main shell loop
char *get_command(char *input_string);               // Extract first word

void copy_change(char *prompt, char *input_string); // Change prompt

int check_command_type(char *command);               // Identify command
void echo(char *input_string, int status);           // Echo builtin
void execute_internal_commands(char *input_string); // Built-in execution
void execute_external_commands(char *input_string); // External execution
void signal_handler(int sig_num);                    // Signal handler
void extract_external_commands(char **external_commands); // PATH scan

int delete_first(plist **head);                      // Delete job from list

#endif   
