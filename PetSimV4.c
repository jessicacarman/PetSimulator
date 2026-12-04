#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/* The pet: one box that holds all its numbers (each stat is 0 to 5) */
typedef struct {
    char name[20];
    char type[20];
    int health;
    int mood;
    int energy;
    int fullness;
    int aloneCount;   /* how many times in a row you picked "leave alone" */
}petMeter;
int limit(int number);
void playwithPet(petMeter *myPet);
void feedPet(petMeter *myPet);
void petPet(petMeter *myPet);
void waterPet(petMeter *myPet);
void leaveAlone(petMeter *myPet);
void checkStarving(petMeter *myPet);
void displayStats(petMeter *myPet);
bool isAlive(petMeter *myPet);

int main(){
    int numofPets = 0, choice = 0; char nameofPet[20], cycles = 0;

    /*Star: Select Dog or Cat, Amount of Pets, and Names*/
    printf("Welcome To the Pet Shop!\n***********\nHow many pets would you like?: ");
    scanf("%d", &numofPets);
    petMeter myPets[numofPets];
        for(int i = 0; i < numofPets; i++){
            printf("Pet #%d:\nPlease enter what kind of pet you want: ", i + 1);
            scanf("%s", myPets[i].type);
            printf("What is your %s's name?: ", myPets[i].type);
            scanf("%s", myPets[i].name);
            myPets[i].mood = 3; myPets[i].health = 5; myPets[i].energy = 3; myPets[i].fullness = 5; myPets[i].aloneCount = 0;
        }
    printf("\nPlease keep your pets happy and healthy! Keep an eye on their stats after each turn!\n");

    /* Main loop: keeps going until all of your pets die */
    int turn = 1;
    int j = 0;
    for(int i = 0; i < numofPets; i++){
        displayStats(&myPets[j]);
        while(myPets[j].health > 0){
            printf("====================\n\n");
            printf("Turn %d. Taking care of: %s.\nWhat do you want to do? (enter number 1-6)\n\n", turn,myPets[j].name);
            printf("1 = Play\n2 = Feed\n3 = Pet\n4 = Water\n5 = Leave alone\n6 = Take Care of Another Pet");
            printf("\n~ ~ ~ ~ ~ ~ ~ ~ ~ ~\n\nChoice: ");
                if (scanf("%d", &choice) != 1) {
                    /* They typed something that isn't a number: throw it away */
                        while (getchar() != '\n') {
                        }
                    choice = 0;
                }
            if(choice == 6){
                printf("Enter the name of the pet you'd like to take care of: ");
                scanf("%s", nameofPet);
                for(int e = 0; e < numofPets; e++){
                    if(strcmp(nameofPet, myPets[e].name) == 0){
                        j = e;
                    }
                }
                printf("Taking care of: %s.\n1 = Play\n2 = Feed\n3 = Pet\n4 = Water\n5 = Leave alone", myPets[j].name);
                printf("\n~ ~ ~ ~ ~ ~ ~ ~ ~ ~\n\nChoice: ");
                    if(scanf("%d", &choice) != 1) {
                        /* They typed something that isn't a number: throw it away */
                            while (getchar() != '\n') {
                            }
                        choice = 0;
                    }
                switch(choice){
                    case 1: playwithPet(&myPets[j]);break;
                    case 2: feedPet(&myPets[j]);break;
                    case 3: petPet(&myPets[j]);break;
                    case 4: waterPet(&myPets[j]);break;
                    case 5: leaveAlone(&myPets[j]);break;
                    default: printf("Not a choice, %s was left alone.\n", myPets[j].name);leaveAlone(&myPets[j]);break;
                }
            }
            else{
                switch(choice){
                    case 1: playwithPet(&myPets[j]);break;
                    case 2: feedPet(&myPets[j]);break;
                    case 3: petPet(&myPets[j]);break;
                    case 4: waterPet(&myPets[j]);break;
                    case 5: leaveAlone(&myPets[j]);break;
                    default: printf("Not a choice, %s was left alone.\n", myPets[j].name);leaveAlone(&myPets[j]);break;
                }
            }
            printf("\n");
            /*After each turn, all of your pets become hungrier*/
            for (int n = 0; n < numofPets; n++){
                myPets[n].fullness = limit(myPets[n].fullness - 1);
                checkStarving(&myPets[n]);
                displayStats(&myPets[n]);
            /*Array is shifted left to remove dead pet from the array*/
                if(isAlive(&myPets[n]) == false){
                    printf("%s died! You took care for %s for %d turns!\n", myPets[n].name, myPets[n].name, turn);
                    for(int e = n; e < numofPets - 1; e++){
                        myPets[e] = myPets[e + 1];
                        cycles++;
                    }
                    numofPets--;
                    if (n < j) {
                        j--;
                    } else if (n == j) {
                        j = 0;
                    }
                    n--;
                }
            }
            turn += 1;
        }
        
    }
    /*End of Game.*/
    printf("All of your pets have died!\n");

    return 0;
}
/* Keep a number between 0 and 5 */
int limit(int number) {
    if (number > 5) {
        return 5;
    }
    if (number < 0) {
        return 0;
    }
    return number;
}

/* Play: mood up, energy down, fullness down */
void playwithPet(petMeter *myPet) {
    (*myPet).mood = limit((*myPet).mood + 1);
    (*myPet).energy = limit((*myPet).energy - 1);
    (*myPet).fullness = limit((*myPet).fullness - 1);
    (*myPet).aloneCount = 0;
    printf("You played with %s!\n", (*myPet).name);
}

/* Feed: fullness up 2, energy up. If already full, health down. */
void feedPet(petMeter *myPet) {
    if ((*myPet).fullness == 5) {
        (*myPet).health = limit((*myPet).health - 1);
        printf("%s ate too much!\n", (*myPet).name);
    } else {
        (*myPet).fullness = limit((*myPet).fullness + 2);
        (*myPet).energy = limit((*myPet).energy + 1);
        printf("You fed %s!\n", (*myPet).name);
    }
    (*myPet).aloneCount = 0;
}

/* Pet: mood up */
void petPet(petMeter *myPet) {
    (*myPet).mood = limit((*myPet).mood + 1);
    (*myPet).aloneCount = 0;
    printf("You pet %s!\n", (*myPet).name);
}

/* Water: health up */
void waterPet(petMeter *myPet) {
    (*myPet).health = limit((*myPet).health + 1);
    (*myPet).aloneCount = 0;
    printf("You gave %s water!\n", (*myPet).name);
}

/* Leave alone: good the first time, bad after that */
void leaveAlone(petMeter *myPet) {
    (*myPet).aloneCount = (*myPet).aloneCount + 1;
    (*myPet).energy = limit((*myPet).energy + 1);

    if ((*myPet).aloneCount == 1) {
        (*myPet).health = limit((*myPet).health + 1);
        printf("%s had a nice rest.\n", (*myPet).name);
    } else {
        (*myPet).mood = limit((*myPet).mood - 1);
        (*myPet).health = limit((*myPet).health - 1);
        (*myPet).fullness = limit((*myPet).fullness - 1);
        printf("%s feels lonely...\n", (*myPet).name);
    }
}

/* Every turn: if fullness is 0, the pet is starving and loses health */
void checkStarving(petMeter *myPet) {
    if ((*myPet).fullness == 0) {
        (*myPet).health = limit((*myPet).health - 1);
        printf("\n%s is starving!\n", (*myPet).name);
    }
}

/* Print the pet's stats */
void displayStats(petMeter *myPet){
    printf("\nYour %s, %s's, stats:\nHealth:   ", (*myPet).type, (*myPet).name);
        for(int i = 0; i < (*myPet).health; i++){
        printf("\u2665");
        }
    printf("\nMood:   ");
        for(int i = 0; i < (*myPet).mood; i++){
            printf("\u2665");
        }
    printf("\nEnergy:   ");
        for(int i = 0; i < (*myPet).energy; i++){
            printf("\u2665");
        }
    printf("\nFullness:   ");
        for(int i = 0; i < (*myPet).fullness; i++){
            printf("\u2665");
        }
    printf("\n");
}
/*Returns True if pet is alive and False if dead*/
bool isAlive(petMeter *myPet){
    if ((*myPet).health == 0){
        return false;
    }
    return true;
}
