#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/* The pet: one box that holds all its numbers (each stat is 0 to 5) */
typedef struct {
    char name[20];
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
    int numofPets = 0;
    int typeofPet = 0;
    int choice = 0;
    int petChoice = 0;

    /* Start of game: name your pets and give it starting stats */
    printf("Welcome to the Pet Shop!\nHow many pets would you like?: ");
    scanf("%d", &numofPets);
    petMeter myPets[numofPets];
        for(int i = 0; i < numofPets; i++){
            printf("Give a name to pet #%d: ", i + 1);
            scanf("%s", myPets[i].name);
            myPets[i].health = 3;
            myPets[i].mood = 3;
            myPets[i].fullness = 3;
            myPets[i].energy = 3;
            myPets[i].aloneCount = 0;
        }
    printf("Keep your pets happy and healthy! Watch your pet's stats after each turn!\n");
    
    /* Main loop: keeps going until all of your pets die */
    int turn = 1;
    int j = 0;
    for(int i = 0; i < numofPets; i++){
        displayStats(&myPets[j]);
        while(myPets[j].health > 0){
            printf("====================\n\n");
            printf("Turn %d. What do you want to do? (enter number 1-5)\n\n", turn);
            printf("1 = Play\n2 = Feed\n3 = Pet\n4 = Water\n5 = Leave alone\n6 = Take Care of Another Pet");
            printf("\n~ ~ ~ ~ ~ ~ ~ ~ ~ ~\n\nChoice: ");
            scanf("%d", &choice);
                while (choice < 1 || choice > 6){
                    printf("Please enter a number between 1 and 5");
                    scanf("%d", &choice);
                }
            if(choice == 6){
                printf("Enter the number of the pet you'd like to take care of: ");
                scanf("%d", &j);
                j -= 1;
            }
            else{
                switch(choice){
                case 1: playwithPet(&myPets[j]);break;
                case 2: feedPet(&myPets[j]);break;
                case 3: petPet(&myPets[j]);break;
                case 4: waterPet(&myPets[j]);break;
                case 5: leaveAlone(&myPets[j]);break;
                }
            }
            printf("\n");
            /*After each turn, all of your pets become hungrier*/
            for (int j = 0; j < numofPets; j++){
                myPets[j].fullness = limit(myPets[j].fullness - 1);
                checkStarving(&myPets[j]);
                displayStats(&myPets[j]);
            /*Array is shifted to remove dead pet from the memory*/
                if(isAlive(&myPets[j]) == false){
                    printf("%s died! You took care for %s for %d turns!\n", myPets[j].name, myPets[j].name, turn);
                    memmove(&myPets[j], &myPets[j + 1], (numofPets - j - 1) * sizeof(int));
                    numofPets--;
                }
            }
            turn += 1;
        }
        j++;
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
    printf("\n%s's stats:\nHealth:   ", (*myPet).name);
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