/*
Name: Vinod Kumar M
Date: 04/02/2026

Description:
MiniShell is a custom Unix-like command line interpreter developed in C that replicates the core behavior of a Linux shell.
The project focuses on understanding process management, system calls, signals, and job control by implementing
essential shell features from scratch.

The shell allows users to execute both built-in and external commands, manage foreground and background processes, and handle job control similar to Bash.

🔹 Key Features:
-Custom command prompt (PS1 support)
-Execution of external commands using fork(), execvp(), and waitpid()
-Built-in commands:
-cd – change directory
-jobs – list background/stopped jobs
-fg – bring a job to foreground
-bg – resume job in background
-exit – terminate shell
-Background execution using &
-Foreground/background job handling
-Signal handling (SIGINT, SIGTSTP) for Ctrl+C and Ctrl+Z
-Process tracking using linked lists
-Supports stopped jobs and job resuming
-Dynamic prompt updates
*/

#include<stdio.h>
#include "header.h"

int pid;
int main()
{
        system("clear");
        char prompt[50]="minishell$: ";
        char input_string[50];
        extract_external_commands(external_commands);
        scan_input(prompt,input_string);
}