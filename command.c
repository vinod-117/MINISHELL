#include "header.h"

// List of built-in commands
char *builtins[] = {
 "echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs",
 "let", "eval", "set", "unset", "export", "declare", "typeset",
 "readonly", "getopts", "source", "exit", "exec", "shopt",
 "caller", "true", "type", "hash", "bind", "help","jobs", "fg", "bg", NULL};

// Array to store external commands
char *external_commands[152]={ NULL };

// Check whether command is builtin / external / invalid
int check_command_type(char *command)
{
    for (int i = 0; builtins[i] != NULL; i++)
    {
        if (strcmp(command, builtins[i]) == 0)
            return BUILTIN;   
    }

    for(int i=0; external_commands[i] != NULL; i++)
    {
        if(strcmp(command,external_commands[i])==0)
            return EXTERNAL; 
    }

    return NO_COMMAND;       
}

// Read external commands from file
void extract_external_commands(char **external_commands)
{
    FILE *fp = fopen("ext_cmd.txt", "r"); // open command list file
    if (fp == NULL) return;

    char word[50];
    int i = 0;

    while (fscanf(fp, "%s", word) != EOF && i <= 152)
    {
        external_commands[i] = malloc(strlen(word) + 1); // allocate memory
        strcpy(external_commands[i], word);             // copy command
        i++;
    }

    external_commands[i] = NULL; // terminate array
    fclose(fp);
}

// Execute builtin commands
void execute_internal_commands(char *input_string)
{
    if(strcmp(input_string,"exit")==0)  // exit shell
    {
        exit(0);
    }
    else if(strcmp(input_string,"pwd")==0) // print working directory
    {
        char buff[50];
        getcwd(buff,50);
        printf("%s\n",buff);
    }
    else if(strncmp(input_string,"cd",2)==0) // change directory
    {
        char buff[50];
        chdir(input_string+3);
        getcwd(buff,50);
        printf("%s\n",buff);
    }
    else if(strcmp(input_string,"echo $$")==0) // print shell pid
    {
        printf("%d\n",getpid());
    }
    else if(strcmp(input_string,"echo $?")==0) // exit status
    {
        int status;
        if(WIFEXITED(status))
        {
            printf("exit code of child process is %d\n",WEXITSTATUS(status));
        }
    }
    else if(strcmp(input_string,"echo $SHELL")==0) // print shell path
    {
        printf("%s\n",getenv("SHELL"));
    }
    else if(strcmp(input_string,"jobs")==0) // display stopped jobs
    {
        plist *temp=head;

        if(temp == NULL)
        {
            printf("list is empty\n");
            return ;
        }

        while(temp!=NULL)
        {
            printf("Stopped    %d %s\n",temp->pid,temp->process);
            temp=temp->next;
        }
    }
    else if(strcmp(input_string,"fg")==0) // bring job to foreground
    {
        int status;
        int fg_pid=head->pid;

        kill(fg_pid,SIGCONT);     // resume job
        delete_first(&head);     // remove from list
        waitpid(fg_pid,&status,WUNTRACED); // wait
        exit(0);
    }
    else if(strcmp(input_string,"bg")==0) // resume job in background
    {
        signal(SIGCHLD,signal_handler);
        kill(pid,SIGCONT);       // continue process
        delete_first(&head);
    }
}

// Execute external commands with pipe support
void execute_external_commands(char *input_string)
{
    char **argv = malloc(sizeof(char*) * 10); // argument array
    int i=0;
    int pipe_flag=0;

    char *token=strtok(input_string," \n"); // tokenize input

    while(token != NULL)
    {
        argv[i] = malloc(strlen(token)+1);
        strcpy(argv[i],token);
        i++;
        token=strtok(NULL," \n");
    }

    argv[i]=NULL;

    // check for pipe
    for(int i=0;argv[i]!=NULL;i++)
    {
        if(strcmp(argv[i],"|")==0)
            pipe_flag=1;
    }

    if(pipe_flag) // pipe logic
    {
        int arr[10];
        arr[0]=0;
        int count=1;
        int pipe_count=0;

        for(int i=0;argv[i]!=NULL;i++)
        {
            if(strcmp(argv[i],"|")==0)
            {
                argv[i]=NULL;
                arr[count++]=i+1;
                pipe_count++;
            }
        }

        int fd[2];
        int in_fd = 0;

        for(int i=0;i<=pipe_count;i++)
        {
            if(i != pipe_count)
                pipe(fd);

            int pid=fork();

            if(pid>0) // parent
            {
                if(i != pipe_count)
                {
                    close(fd[1]);
                    in_fd = fd[0];
                }
            }
            else if(pid==0) // child
            {
                dup2(in_fd, 0);

                if(i != pipe_count)
                    dup2(fd[1], 1);

                close(fd[0]);

                execvp(argv[arr[i]], argv + arr[i]);
                perror("execvp");
                exit(1);
            }
        }

        for(int i=0;i<=pipe_count;i++)
            wait(NULL);
    }
    else // normal execution
    {
        if(fork()==0)
        {
            execvp(argv[0],argv);
            perror("execvp");
            exit(1);
        }
        wait(NULL);
    }
}
