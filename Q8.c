#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>
#include <fcntl.h>


#define HELLO "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define NAME "enseash % "
#define BYE "Bye bye\n"
#define EXIT "exit"

//definitions de temps pour le chronometrage
#define MS_PER_SEC  1000
#define NS_PER_MS   1000000
#define MAX_ARGS 100

//definitions for redirection
#define REDIRECT_OUT ">"
#define REDIRECT_IN  "<"
#define FILE_MODE    0644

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

void check_restrictions(char** args) {
    int i = 0;
    for (i; args[i] != NULL; i++) {
        if (strncmp(args[i], ">", 1) == 0) {
            int fd = open(args[i+1], O_WRONLY | O_CREAT | O_TRUNC, FILE_MODE);
            if (fd == -1) {
                perror("open");
                exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
            args[i] = NULL; //on fini la commande avant le >
            
        }
        

        else if (strncmp(args[i], "<", 1) == 0) {
            int fd = open(args[i+1], O_RDONLY);
            if (fd == -1) {
                perror("open");
                exit(1);
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
            args[i] = NULL; //on fini la commande avant le <
        }
        

            
        }
    
}
int find_pipe(char* args[]) {
    int i = 0;
    for (i; args[i] != NULL; i++) {
        if (strncmp(args[i], "|", 1) == 0) {
            return i;
        }
    }
    return -1; // pas de pipe trouvé
}
    
void command_to_args(char* command, char** args) {
    int cursor=0;
    int arg_start=0;
    int arg_count=0;
    

    while(command[cursor] != '\0' && arg_count < MAX_ARGS - 1) {
        if (command[cursor] == ' ') {
            command[cursor] = '\0';                     // fin du mot 
            if (cursor > arg_start) {                   
                args[arg_count] = &command[arg_start];
                arg_count++;
            }
                
            arg_start = cursor + 1;
        }
        cursor++;
    }
    if (cursor > arg_start && arg_count < MAX_ARGS - 1) {   // probleme pour le dernier argument si il n'y a pas d'espace
        args[arg_count] = &command[arg_start];
        arg_count++;
    }
    args[arg_count] = NULL;                             // execvp a besoin de NULL a la fin du tableau d'arguments
}

void execute_pipe(char** args, int pipe_index) {
    
            args[pipe_index] = NULL; // on termine la première commande avant le pipe

            int pipefd[2];
            if (pipe(pipefd) == -1) {
                perror("pipe");
                exit(1);
            }

            pid_t pid2 = fork();
            if (pid2 == -1) {
                perror("fork");
                exit(1);
            }

            if (pid2 == 0) { // fils pour la deuxième commande
                close(pipefd[1]); // on ferme l'écriture du pipe
                dup2(pipefd[0], STDIN_FILENO); //on prends la sortie du pipe comme entrée du clavier
                close(pipefd[0]);              
                check_restrictions(&args[pipe_index + 1]); // gestion de la redirection pour la deuxième commande
                execvp(args[pipe_index + 1], &args[pipe_index + 1]);
                perror("execvp");
                exit(1);
            } else { // père pour la première commande
                close(pipefd[0]); // on ferme la lecture du pipe
                dup2(pipefd[1], STDOUT_FILENO); // on redirige la sortie standard vers le pipe
                close(pipefd[1]);
                check_restrictions(args); // gestion de la redirection pour la première commande
                execvp(args[0], args);
                perror("execvp");
                exit(1);
            }
        
    
       
}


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

        //ajout des arguments:
        char* args[MAX_ARGS];
        command_to_args(command, args);

        //gestion de pipes
        if (find_pipe(args) != -1) {
            execute_pipe(args, find_pipe(args));
        }
        else {
            check_restrictions(args);            //gestion de la redirection
            execvp(args[0], args);
            perror("execvp");
            exit(1);
        }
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
