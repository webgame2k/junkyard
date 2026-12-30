// LAST UPDATED: 12/29/2026

////////////////////////////////////////////////////////////////////
// (Budget Diet) Text-based Turn-based Super Smash Bros rpg thing
/////////////////////////////////////////////////////////////////////

///////////////////////////////////////
// current issues:
// - You only proc the on stage check when you use neutral attack
//////////////////////////////////////

///////////////////////////////////////
// shit to add:
// - special knockback variable
// - Actual character select
// - Stocks
// - More characters
// - (more) Use of colors
// - Some Down and Side Specials
// - Cmd argument shit
//      - argument for selecting character
// - colored damage
// - local multiplayer
// - add sheilding
// - make fighting actually difficult?
//      - add cpu sheilding
//////////////////////////////////////

// stage mockup:
// ___________________________
// -5 -4 -3 -2 -1 0 1 2 3 4 5
///////////////////////////////
// P1   =   -3
// CPU  =    2

// build command: gcc -o ssb.exe ssbrpgthing.c

/////////////////////////
// Defintions
/////////////////////////

// Defines text colors
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m"

#define DBUF 32                 // Default BUFfer size

// Character defintions/stats (Name, Attack dmg, special dmg, special type, special name)
#define s_MARIO "MARIO", 10, 18, "projectile", "Fireball"
#define s_FOX "FOX", 15, 3, "projectile", "Blaster"
/*
#define s_LINK "LINK", 15, 3, "projectile", "Arrow"
#define s_X "X", 15, 3, "projectile", "X-Buster Shot"
#define s_SONIC "SONIC", 15, 3, "melee", "Homing Attack"
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

struct Entity {
    char name[DBUF];            // Self-explantory.
    int currentPercent;         // 0%
    int maxPercent;             // 999%
    int attack;                 // Neutral attack damage (%)
    int special;                // Neutral special damage (%)
    char special_type[DBUF];    // Special type (Melee, Projectile, Charge, etc.)
    bool shield_up;             // Is shield up?
    int pos;                    // Positioning system; -5 to 5 is on stage, anything below or above is death i think
    char special_name[DBUF];    // Neutral special name
    char facing[DBUF];           // Facing left or right, for the positioning system
};

//////////////
// Attacks
//////////////

static void pAttack(struct Entity *attacker, struct Entity *target) {
    int elDmg = attacker->attack;
    int targetPercent = target->currentPercent;
    int attackerPos = attacker->pos;

    // If opp is shielding
    if (target->shield_up) {
        // 0 dmg
    }
    
    // if you are uhhh idk, in view of opp?
    if (attackerPos < 5 && attackerPos > -6) {
        target->currentPercent += elDmg;
        printf("> %s attacked %s dealing %d%%.\n", attacker->name, target->name, elDmg);
        attackerPos += 1;
        
        // insta kill?
        if (targetPercent > 200) {
            target->pos += 5;
            printf("> %s caused immense knockback.\n", attacker->name);
        }
        // regular knockback
        else {
            target->pos += 2;
            printf("> %s caused knockback.\n", attacker->name);
        }
    }
    else  {
        printf("> %s attacked the air.\n", attacker->name);
    }
}

static void pSpecial(struct Entity *attacker, struct Entity *target) {
    int elDmg = attacker->attack;
    int elSpecialDmg = attacker->special;

    if (target->shield_up) {
        //
    }
    printf("> %s used %s on %s dealing %d%%.\n", attacker->name, attacker->special_name, target->name, elDmg);
}

///////////////////
// Other functions
///////////////////

void isOnStage(const struct Entity *victim, const struct Entity *winner) {
    // if is off stage
    if (victim->pos > -6 || victim->pos < 6) {
        //goto resultScreen;
    }
    // if is on stage
    else {
        // do nothing?
    }
}

// CHOOSE YOUR CHARACTER!
void setFighter(struct Entity *target, const char *name, int atk, int spc, const char *type, const char *spcName, int startPos) {
    strcpy(target->name, name);
    target->attack = atk;
    target->special = spc;
    strcpy(target->special_type, type);
    strcpy(target->special_name, spcName);
    target->pos = startPos;
}

// function that allows cpu to alternate between moves
void cpuMoves(const struct Entity *cpu, const struct Entity *player) {
    srand(time(NULL));              // "Seed the generator ONCE at the start of the program" ???

    // need to make neutral attack more often than specials

    int rndthing = rand() % 2;      // Pick 0-1

    switch (rndthing) {
        case 0:
            pAttack(cpu, player);
            break;
        case 1:
            pSpecial(cpu, player);
            break;
        default:
            break;
    }
}

//////////////////
// main(), i kept fucking losing it scrolling through code
//////////////////
int main() {
    char choice[DBUF];

    struct Entity player = {
        .currentPercent = 0,
        .maxPercent = 0,
        .shield_up = false,
        .facing = "right"
    };
    
    struct Entity cpu = {
        .currentPercent = 0,
        .maxPercent = 0,
        .shield_up = false,
        .facing = "left"
    };

    select_screen:
    system("cls");
    printf("##########################################\n");
    printf("#      ");
    printf(YELLOW "CHOOSE YOUR CHARACTER!!!" RESET);
    printf("           #\n");
    printf("##########################################\n");
    printf("# 1 - MARIO                              #\n");
    printf("# 2 - FOX                                #\n");
    printf("##########################################\n");
    printf("> ");
    scanf("%s", choice);
    
    // P1 as Mario
    if (strcmp(choice, "1") == 0) {
        setFighter(&player, s_MARIO, -3);
        setFighter(&cpu, s_FOX, 2);
        printf("[%s] VS [%s]\n", player.name, cpu.name);
        system("pause");
        goto game;
    }

    // P1 as Fox
    else if (strcmp(choice, "2") == 0) {
        setFighter(&player, s_FOX, -3);
        setFighter(&cpu, s_MARIO, 2);
        printf("[%s] VS [%s]\n", player.name, cpu.name);
        system("pause");
        goto game;
    }
    else {
        goto select_screen;
    }

    // Game loop (while condition dont even matter lmao)
    game:
    while (player.pos > -6 || player.pos < 6 || cpu.pos > -6 || cpu.pos < 6) {
        system("cls");
        printf("##########################################\n");
        printf("# %s (%d%%) [%d] | %s (%d%%) [%d] \n",player.name, player.currentPercent, player.pos, cpu.name, cpu.currentPercent, cpu.pos);
        printf("##########################################\n");
        printf("# Choose your move:\n");
        printf("##########################################\n");
        printf("# 1 - Attack \n");
        printf("# 2 - Special (%s)\n", player.special_name);
        printf("# 3 - Shield\n");
        printf("##########################################\n");
        printf("> ");
        scanf("%s", choice);

        // Attack
        if (strcmp(choice, "1") == 0) {
            printf("##########################################\n");
            pAttack(&player, &cpu);
            system("pause");
            cpuMoves(&cpu, &player);
            system("pause");

            //////////////////////////////////////////////////////////////
            // this whole if statement needs to go in a function lol.
            // need to apply said function to special when i add characters
            // with and implenment special knockback
            ///////////////////////////////////////////////////////////////

            // P1 win
            if ((cpu.pos > 5 || cpu.pos < -5) && (player.pos > -6 || player.pos < 6)) {
                goto resultScreen;
                break;
            }
            // CPU win
            else if ((player.pos > 5 || player.pos) < -5 && (cpu.pos > -6 || cpu.pos < 6)) {
                goto resultScreen;
                break;
            }
            else {
                goto game;
            }
        }
        // Special
        else if (strcmp(choice, "2") == 0) {
            printf("##########################################\n");
            pSpecial(&player, &cpu);
            system("pause");
            cpuMoves(&cpu, &player);
            system("pause");
            goto game;
        }
        // Shield
        else if (strcmp(choice, "3") == 0) {
            // w.i.p.
            goto game;
        }
        else {
            cpuMoves(&cpu, &player);
            system("pause");
            goto game;
        }
    }
    
    // Result screen
    resultScreen:
    
    // P1 win
    if (cpu.pos > 5 || cpu.pos < -5 && player.pos > -6 || player.pos < 6) {
        system("cls");
        printf("You're Winner!");
    }

    // CPU win
    else if (player.pos > 5 || player.pos < -5 && cpu.pos > -6 || cpu.pos < 6) {
        system("cls");
        printf("Failure.");
    }

    return 0;
}
