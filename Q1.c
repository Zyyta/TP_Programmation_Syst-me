#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


#define HELLO "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define NAME "enseash % "

void PrintConsole(char *  Message){
    
    int count=write(1, Message, strlen(Message));

    //gestion des erreurs de write
    if (count<0){
        perror("write");
        exit(1);
    }
    
    
}
int main(){
    PrintConsole(HELLO);
    PrintConsole(NAME);
    return EXIT_SUCCESS;
    
}