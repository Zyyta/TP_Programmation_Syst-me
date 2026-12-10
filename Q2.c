#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>


#define HELLO "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define NAME "enseash % "

void PrintConsole(char *  Message){

    int count=write(1, Message, strlen(Message));
    if (count<0){
        perror("write");
        exit(1);
    }


}
void execute_command(char * command){
    pid_t pid = fork();

    if (pid== -1) {
        perror("fork");
        exit(1);
    }
    else if (pid==0) {
        execlp(command, command, (char *)NULL);
        perror("execlp");
        exit(1);
    }
    else {
        int status;
        if (wait(&status) == -1) {
    perror("wait");
}
    }


}
int console_ui(){
    PrintConsole(HELLO);
    while(1){
        PrintConsole(NAME);
        char buffer[100];
        int count=read(0, &buffer, sizeof(buffer));
        if (count<0){
            perror("read");
            exit(1);
        }
        buffer[count-1]='\0';
        
        execute_command(buffer);
    }
}

int main(){
    console_ui();





}
