#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/* Union: a pet is only a dog OR a cat, so they share one spot.
   Dogs use it to count tricks learned, cats use it to count naps taken. */
typedef union {
    int tricks;
    int naps;
}petExtra;

/* The pet: one box that holds all its numbers (each stat is 0 to 5) */
typedef struct {
    char name[20];
    char type[20];
    int health;
    int mood;
    int energy;
    int fullness;
    int aloneCount;   /* how many times in a row you picked "leave alone" */
    petExtra extra;   /* tricks (dog) or naps (cat) */
}petMeter;
int limit(int number);
void playwithPet(petMeter *myPet);
void feedPet(petMeter *myPet);
void petPet(petMeter *myPet);
void waterPet(petMeter *myPet);
void leaveAlone(petMeter *myPet);
void checkStarving(petMeter *myPet);
void displayStats(petMeter *myPet);
void printFace(petMeter *myPet);
void printMenu(petMeter *myPet, int showSwitch);
void printExtra(petMeter *myPet);
bool isAlive(petMeter *myPet);
bool willDie(petMeter *myPet);

int main(){
    int numofPets = 0, choice = 0, petNum = 0; char kind;

    /*Start: Select Amount of Pets (1-3), Dog or Cat, and Names*/
    printf("Welcome To the Pet Shop!\n***********\nHow many pets would you like? (1-3): ");
    while (scanf("%d", &numofPets) != 1 || numofPets < 1 || numofPets > 3) {
        while (getchar() != '\n') {
        }
        printf("Please enter a number between 1 and 3: ");
    }
    petMeter myPets[numofPets];
        for(int i = 0; i < numofPets; i++){
            printf("Pet #%d:\nWould you like a dog (d) or a cat (c)?: ", i + 1);
            scanf(" %c", &kind);
            while (getchar() != '\n') {
            }
            while (kind != 'd' && kind != 'c') {
                printf("Please enter d for dog or c for cat: ");
                scanf(" %c", &kind);
                while (getchar() != '\n') {
                }
            }
            if (kind == 'd') {
                strcpy(myPets[i].type, "dog");
            } else {
                strcpy(myPets[i].type, "cat");
            }
            printf("What is your %s's name?: ", myPets[i].type);
            scanf("%s", myPets[i].name);
            myPets[i].mood = 3; myPets[i].health = 5; myPets[i].energy = 3; myPets[i].fullness = 5; myPets[i].aloneCount = 0; myPets[i].extra.tricks = 0;
        }
    printf("\nPlease keep your pets happy and healthy! Keep an eye on their stats after each turn!\n");

    /* Main loop: keeps going until all of your pets die */
    int turn = 1;
    int j = 0;
    for(int n = 1; n < numofPets; n++){
        displayStats(&myPets[n]);
    }
    for(int i = 0; i < numofPets; i++){
        while(myPets[j].health > 0){
            printf("====================\n\n");
            printf("Turn %d. Taking care of: %s.\nWhat do you want to do? (enter number 1-6)\n\n", turn,myPets[j].name);
            printMenu(&myPets[j], 1);
            printf("\n~ ~ ~ ~ ~ ~ ~ ~ ~ ~\n\nChoice: ");
                if (scanf("%d", &choice) != 1) {
                    /* They typed something that isn't a number: throw it away */
                        while (getchar() != '\n') {
                        }
                    choice = 0;
                }
            if(choice == 6){
                printf("Which pet would you like to take care of?\n");
                for(int e = 0; e < numofPets; e++){
                    printf("%d = %s\n", e + 1, myPets[e].name);
                }
                printf("Pet number: ");
                while (scanf("%d", &petNum) != 1 || petNum < 1 || petNum > numofPets) {
                    while (getchar() != '\n') {
                    }
                    printf("Please enter a number between 1 and %d: ", numofPets);
                }
                j = petNum - 1;
                printf("\nTaking care of: %s.\n\n", myPets[j].name);
                printMenu(&myPets[j], 0);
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
                /* If the pet died: big red banner first, then its stats */
                if (isAlive(&myPets[n]) == false) {
                    printf("\033[1;31m\n************************************\n");
                    printf("   OH NO! %s DIED!\n", myPets[n].name);
                    printf("   You took care of %s for %d turns.\n", myPets[n].name, turn);
                    printf("************************************\033[0m\n");
                    displayStats(&myPets[n]);
                }
                /* The pet you're caring for shows next to the menu instead */
                else if (n != j) {
                    displayStats(&myPets[n]);
                }
            /*Array is shifted left to remove dead pet from the array*/
                if(isAlive(&myPets[n]) == false){
                    for(int e = n; e < numofPets - 1; e++){
                        myPets[e] = myPets[e + 1];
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
    if (strcmp((*myPet).type, "dog") == 0) {
        (*myPet).extra.tricks = (*myPet).extra.tricks + 1;
    }
    if (willDie(myPet) == false) {
        printf("You played with %s!\n", (*myPet).name);
    }
}

/* Feed: fullness up 2, energy up. If already full, health down. */
void feedPet(petMeter *myPet) {
    if ((*myPet).fullness == 5) {
        (*myPet).health = limit((*myPet).health - 1);
        if (willDie(myPet) == false) {
            printf("%s ate too much!\n", (*myPet).name);
        }
    } else {
        (*myPet).fullness = limit((*myPet).fullness + 2);
        (*myPet).energy = limit((*myPet).energy + 1);
        if (willDie(myPet) == false) {
            printf("You fed %s!\n", (*myPet).name);
        }
    }
    (*myPet).aloneCount = 0;
}

/* Pet: mood up */
void petPet(petMeter *myPet) {
    (*myPet).mood = limit((*myPet).mood + 1);
    (*myPet).aloneCount = 0;
    if (willDie(myPet) == false) {
        printf("You pet %s!\n", (*myPet).name);
    }
}

/* Water: health up, but not if the pet is starving */
void waterPet(petMeter *myPet) {
    if ((*myPet).fullness == 0) {
        if (willDie(myPet) == false) {
            printf("%s is too hungry for water to help. Feed it!\n", (*myPet).name);
        }
    } else {
        (*myPet).health = limit((*myPet).health + 1);
        if (willDie(myPet) == false) {
            printf("You gave %s water!\n", (*myPet).name);
        }
    }
    (*myPet).aloneCount = 0;
}

/* Leave alone: good the first time, bad after that (no rest if starving) */
void leaveAlone(petMeter *myPet) {
    (*myPet).aloneCount = (*myPet).aloneCount + 1;

    if ((*myPet).aloneCount == 1) {
        if ((*myPet).fullness == 0) {
            if (willDie(myPet) == false) {
                printf("%s is too hungry to rest. Feed it!\n", (*myPet).name);
            }
        } else {
            (*myPet).energy = limit((*myPet).energy + 1);
            (*myPet).health = limit((*myPet).health + 1);
            if (strcmp((*myPet).type, "cat") == 0) {
                (*myPet).extra.naps = (*myPet).extra.naps + 1;
            }
            if (willDie(myPet) == false) {
                printf("%s had a nice rest.\n", (*myPet).name);
            }
        }
    } else {
        if ((*myPet).fullness > 0) {
            (*myPet).energy = limit((*myPet).energy + 1);
        }
        (*myPet).mood = limit((*myPet).mood - 1);
        (*myPet).health = limit((*myPet).health - 1);
        (*myPet).fullness = limit((*myPet).fullness - 1);
        if (willDie(myPet) == false) {
            printf("%s feels lonely...\n", (*myPet).name);
        }
    }
}

/* Every turn: if fullness is 0, the pet is starving and loses health and mood */
void checkStarving(petMeter *myPet) {
    if ((*myPet).fullness == 0) {
        (*myPet).health = limit((*myPet).health - 1);
        (*myPet).mood = limit((*myPet).mood - 1);
        if ((*myPet).health > 0) {
            printf("\n%s is starving!\n", (*myPet).name);
        }
    }
}

/* Print the pet's stats, with its face next to the Mood line */
void displayStats(petMeter *myPet){
    printf("\nYour %s, %s's, stats:\n", (*myPet).type, (*myPet).name);

    printf("Health:     ");
    for(int i = 0; i < (*myPet).health; i++){
        printf("\u2665");
    }

    printf("\nMood:       ");
    for(int i = 0; i < 5; i++){
        if (i < (*myPet).mood) {
            printf("\u2665");
        } else {
            printf(" ");
        }
    }
    printf("     ");
    printFace(myPet);

    printf("\nEnergy:     ");
    for(int i = 0; i < (*myPet).energy; i++){
        printf("\u2665");
    }

    printf("\nFullness:   ");
    for(int i = 0; i < (*myPet).fullness; i++){
        printf("\u2665");
    }
    printf("\n");
    printExtra(myPet);
    printf("\n");
}

/* Print a face based on the pet's type and mood (x eyes if it died) */
void printFace(petMeter *myPet){
    if (strcmp((*myPet).type, "cat") == 0) {
        if ((*myPet).health == 0) {
            printf("≽^x˕x^≼");
        } else if ((*myPet).mood >= 4) {
            printf("≽^•˕•^≼");
        } else if ((*myPet).mood >= 2) {
            printf("≽^-˕-^≼");
        } else {
            printf("≽^;˕;^≼");
        }
    } else {
        if ((*myPet).health == 0) {
            printf("UxᴥxU");
        } else if ((*myPet).mood >= 4) {
            printf("U・ᴥ・U");
        } else if ((*myPet).mood >= 2) {
            printf("U-ᴥ-U");
        } else {
            printf("U;ᴥ;U");
        }
    }
}
/*Returns True if pet is alive and False if dead*/
bool isAlive(petMeter *myPet){
    if ((*myPet).health == 0){
        return false;
    }
    return true;
}

/* Print the menu with the current pet's face and stats to the right */
void printMenu(petMeter *myPet, int showSwitch){
    printf("%s%s the %s   ", "1 = Play                          ", (*myPet).name, (*myPet).type);
    printFace(myPet);

    printf("\n2 = Feed                          Health:    ");
    for(int i = 0; i < (*myPet).health; i++){
        printf("\u2665");
    }
    printf("\n3 = Pet                           Mood:      ");
    for(int i = 0; i < (*myPet).mood; i++){
        printf("\u2665");
    }
    printf("\n4 = Water                         Energy:    ");
    for(int i = 0; i < (*myPet).energy; i++){
        printf("\u2665");
    }
    printf("\n5 = Leave alone                   Fullness:  ");
    for(int i = 0; i < (*myPet).fullness; i++){
        printf("\u2665");
    }
    if (showSwitch == 1) {
        printf("\n6 = Take Care of Another Pet      ");
    } else {
        printf("\n                                  ");
    }
    printExtra(myPet);
}

/* Print the union value: tricks for a dog, naps for a cat */
void printExtra(petMeter *myPet){
    if (strcmp((*myPet).type, "dog") == 0) {
        printf("Tricks:    %d", (*myPet).extra.tricks);
    } else {
        printf("Naps:      %d", (*myPet).extra.naps);
    }
}

/* Returns true if the pet will die at the end of this turn
   (no health left, or 1 health and about to start starving),
   so its action message can be skipped and only the death banner shows */
bool willDie(petMeter *myPet){
    if ((*myPet).health == 0) {
        return true;
    }
    if ((*myPet).health == 1 && (*myPet).fullness <= 1) {
        return true;
    }
    return false;
}
