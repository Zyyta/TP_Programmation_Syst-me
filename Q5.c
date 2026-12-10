#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

#define HELLO "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define NAME "enseash % "
#define BYE "Bye bye\n"
#define EXIT "exit"

#define MS_PER_SEC  1000
#define NS_PER_MS   1000000

void PrintConsole(char *  Message){ //afficher un message dans le shell

    int count=write(1, Message, strlen(Message));
    if (count<0){
        perror("write");
        exit(1);
    }


}



void print_return_value(int status, double elapsed_time){   //fonction pour afficher le code de retour de la commande exécutée + la durée
    if (WIFEXITED(status)) {           //cas1: la commande s'est terminée normalement
        int exit_status = WEXITSTATUS(status);
        char buffer[100];
        snprintf(buffer, sizeof(buffer), "enseash [exit:%d | %.0f ms]%% ", exit_status, elapsed_time);
        PrintConsole(buffer);

    } else if (WIFSIGNALED(status)) {  //cas2: la commande s'est terminée par un signal
        int signal_number = WTERMSIG(status);
        char buffer[100];
        snprintf(buffer, sizeof(buffer), "enseash [sign:%d | %.0f ms]%% ", signal_number, elapsed_time);
        PrintConsole(buffer);
    }
}

struct data_to_print{
    double elapsed_time;
    int status;
} ;



struct data_to_print execute_command(char * command){ //executer la commande tapée dans le shell dans un nouveau fils
    struct data_to_print result;
    int status;
    struct timespec start_time, end_time;
    clock_gettime(CLOCK_MONOTONIC, &start_time); //debut du chronometrage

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
        
        if (wait(&status) == -1) {
            
        perror("wait");
        exit(1);
    }
    result.status = status;
    clock_gettime(CLOCK_MONOTONIC, &end_time); //fin du chronometrage
    result.elapsed_time = (end_time.tv_sec - start_time.tv_sec)*MS_PER_SEC + (end_time.tv_nsec - start_time.tv_nsec) / NS_PER_MS;

    }
    
    return result;  //retourner le code de retour de la commande exécutée et la durée d'exécution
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
        struct data_to_print result = execute_command(buffer);  //execution de la commande et recuperation des data a afiicher
        print_return_value(result.status, result.elapsed_time);    
    }
}



int main(){
    console_ui();





}
