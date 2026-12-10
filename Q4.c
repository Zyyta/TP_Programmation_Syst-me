#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>


#define HELLO "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define NAME "enseash % "
#define BYE "Bye bye\n"
#define EXIT "exit"

void PrintConsole(char *  Message){ //afficher un message dans le shell

    int count=write(1, Message, strlen(Message));
    if (count<0){
        perror("write");
        exit(1);
    }


}



void print_return_value(int status){   //fonction pour afficher le code de retour de la commande exécutée
    if (WIFEXITED(status)) {           //cas1: la commande s'est terminée normalement
        int exit_status = WEXITSTATUS(status);
        char buffer[100];
        snprintf(buffer, sizeof(buffer), "enseash [exit:%d]%% ", exit_status);
        PrintConsole(buffer);

    } else if (WIFSIGNALED(status)) {  //cas2: la commande s'est terminée par un signal
        int signal_number = WTERMSIG(status);
        char buffer[100];
        snprintf(buffer, sizeof(buffer), "enseash [sign:%d]%% ", signal_number);
        PrintConsole(buffer);
    }
}




int execute_command(char * command){ //executer la commande tapée dans le shell dans un nouveau fils
    pid_t pid = fork();
    int status;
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
        
        if (wait(&status) == -1) {
    perror("wait");
    exit(1);
}

    }
    
    return status;  //retourner le code de retour de la commande exécutée
    }

int console_ui(){    //interface du shell (gestion de exit et l'affichage")
    PrintConsole(HELLO);
    PrintConsole(NAME);
    while(1){
        
        char buffer[100];
        int count=read(0, &buffer, sizeof(buffer));
        if (count<0){
            perror("read");
            exit(1);
        }
        
        if (count==0){
            PrintConsole("\n");
            PrintConsole(BYE);
            return EXIT_SUCCESS;
        }

        buffer[count-1]='\0';
        if (strncmp(buffer, EXIT, sizeof(EXIT))==0){
            PrintConsole(BYE);

            return EXIT_SUCCESS;
        }
        int status = execute_command(buffer);  
        print_return_value(status);    //sovgarder la valeur de retour de la commande exécutée

    }
}



int main(){
    console_ui();





}
