#include "header.h"

char *new_prompt;          // stores current shell prompt
char *new_string;          // stores latest input command
plist s;                   // structure for stopped process
plist *head=NULL;          // head of job linked list

void scan_input(char *prompt, char *input_string)
{
    new_prompt=prompt;     // save prompt globally for signal handler
    new_string=input_string; // save input globally

    signal(SIGINT,signal_handler);   // handle Ctrl+C
    signal(SIGTSTP,signal_handler);  // handle Ctrl+Z

    while(1)
    {
        printf("%s ",prompt);                  // print prompt
        scanf(" %[^\n]",input_string);        // read full line input
        getchar();                            // clear newline

        if(strncmp(input_string,"PS1=",4)==0) // check prompt change
        {
            if (input_string[4] == ' ')       // space after PS1=
            {
                printf("Error: space not allowed after PS1=\n");
            }
            else
            {
                strcpy(prompt, input_string + 4); // update prompt
            }
        }
        else
        {
            char *cmd = get_command(input_string); // extract command
            int type = check_command_type(cmd);    // identify command
            printf("type->> %d\n",type);

            if(type == BUILTIN)
            {
                execute_internal_commands(input_string); // run builtin
            }
            else if(type == EXTERNAL)
            {
                int pid=fork(); // create child

                if(pid>0)       // parent process
                {
                    int status;
                    waitpid(pid,&status,WUNTRACED); // wait or stop

                    if(WIFSTOPPED(status)) // if Ctrl+Z pressed
                    {
                        plist *node = malloc(sizeof(plist)); // create job
                        node->pid = pid;                    // store pid
                        strcpy(node->process, input_string); // store cmd
                        node->next = head;                  // link list
                        head = node;                       // update head
                    }
                }
                else if(pid==0) // child process
                {
                    signal(SIGINT,SIG_DFL);   // default Ctrl+C
                    signal(SIGTSTP,SIG_DFL);  // default Ctrl+Z
                    execute_external_commands(input_string); // execute
                    exit(0);
                }
            }
            else if(type == NO_COMMAND)
            {
                printf("Command not found\n"); // invalid command
            }
        }
    }
}

void signal_handler(int signum)
{
    if(signum==SIGINT) // Ctrl+C
    {
        if(pid==0)
            printf("\n%s\n",new_prompt); // redisplay prompt
    }
    else if(signum==SIGTSTP) // Ctrl+Z
    {
        if(pid==0)
            printf("\n%s\n",new_prompt);
        else
        {
            s.pid=pid;                         // save stopped pid
            strcpy(s.process,new_string);     // save command
            s.next=NULL;
        }
    }
    else if(signum==SIGCHLD) // child terminated
    {
        int st;
        waitpid(-1,&st,WNOHANG); // reap zombie
    }    
}

int delete_first(plist **head)
{
    if(*head==NULL) return 1; // empty list

    plist *temp=*head;  // first node
    *head=temp->next;  // move head
    free(temp);        // free node
}

char* get_command(char *input_string)
{
    static char cmd[50];  // store first word
    int i=0,j=0;

    while(input_string[i]!=' ' && input_string[i]!='\0') // till space
    {
        cmd[j++]=input_string[i++]; // copy char
    }

    cmd[j]='\0'; // terminate string
    return cmd;  // return command
}