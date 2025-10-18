#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define nameLimit 16
#define cardLimit 50
#define totalPlayer 4
#define startingCard 7

int choice = 0;

bool showChar = false;
bool reversed = false;
bool isColorless = false;
bool viewingCard = false;

char shownCard[14][11];

enum colors {
	red,
	green,
	yellow,
	blue,
	none
};

enum cardTypes {
	zero,
	one,
	two,
	three,
	four,
	five,
	six,
	seven,
	eight,
	nine,
	skip,
	reverse,
	plus2,
	wild,
	plus4
};

struct Card {
	enum cardTypes type;
	enum colors color;
};

struct Player {
	char name[nameLimit + 1];
	int cardAmount;
	struct Card cards[cardLimit];
	bool isAI;
};

void printColor(enum colors color, char cardTemplate[], bool stretched){
	int length = strlen(cardTemplate);
	for(int i = 0; i < length; i++){
		switch(cardTemplate[i]){
			case '#':
				printf("\033[107m%s\033[0m", (stretched) ? "  " : " ");
				break;
			case ' ':
				switch(color){
					case red:
						printf("\033[41m%s\033[0m", (stretched) ? "  " : " ");
						break;
					case green:
						printf("\033[42m%s\033[0m", (stretched) ? "  " : " ");
						break;
					case yellow:
						printf("\033[43m%s\033[0m", (stretched) ? "  " : " ");
						break;
					case blue:
						printf("\033[44m%s\033[0m", (stretched) ? "  " : " ");
						break;
					default:
						printf("%s", (stretched) ? "  " : " ");
						break;
				}
				break;
			case 'R':
				printf("\033[41m%s\033[0m", (stretched) ? "  " : " ");
				break;
			case 'G':
				printf("\033[42m%s\033[0m", (stretched) ? "  " : " ");
				break;
			case 'Y':
				printf("\033[43m%s\033[0m", (stretched) ? "  " : " ");
				break;
			case 'B':
				printf("\033[44m%s\033[0m", (stretched) ? "  " : " ");
				break;
			default:
				printf("%s", (stretched) ? "  " : " ");
				break;
		}
	}
}

void showCard(enum cardTypes type){
	int i = 0;
	switch(type){
		case zero:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #     #");
			strcpy(shownCard[i++],"# #      #");
			strcpy(shownCard[i++],"##  ##   #");
			strcpy(shownCard[i++],"## #  #  #");
			strcpy(shownCard[i++],"#  #  #  #");
			strcpy(shownCard[i++],"#  #  #  #");
			strcpy(shownCard[i++],"#  #  # ##");
			strcpy(shownCard[i++],"#   ##  ##");
			strcpy(shownCard[i++],"#      # #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
		case one:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #     #");
			strcpy(shownCard[i++],"# #      #");
			strcpy(shownCard[i++],"##   #   #");
			strcpy(shownCard[i++],"##  ##   #");
			strcpy(shownCard[i++],"#    #   #");
			strcpy(shownCard[i++],"#    #   #");
			strcpy(shownCard[i++],"#    #  ##");
			strcpy(shownCard[i++],"#    #  ##");
			strcpy(shownCard[i++],"#      # #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
		case two:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #     #");
			strcpy(shownCard[i++],"# #      #");
			strcpy(shownCard[i++],"##  ##   #");
			strcpy(shownCard[i++],"## #  #  #");
			strcpy(shownCard[i++],"#    #   #");
			strcpy(shownCard[i++],"#   #    #");
			strcpy(shownCard[i++],"#  #    ##");
			strcpy(shownCard[i++],"#  #### ##");
			strcpy(shownCard[i++],"#      # #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
		case three:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #     #");
			strcpy(shownCard[i++],"# #      #");
			strcpy(shownCard[i++],"##  ##   #");
			strcpy(shownCard[i++],"## #  #  #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#     # ##");
			strcpy(shownCard[i++],"#  ###  ##");
			strcpy(shownCard[i++],"#      # #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
		case four:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #     #");
			strcpy(shownCard[i++],"# #      #");
			strcpy(shownCard[i++],"##    #  #");
			strcpy(shownCard[i++],"##   ##  #");
			strcpy(shownCard[i++],"#   # #  #");
			strcpy(shownCard[i++],"#  #  #  #");
			strcpy(shownCard[i++],"#  #### ##");
			strcpy(shownCard[i++],"#     # ##");
			strcpy(shownCard[i++],"#      # #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
		case five:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #     #");
			strcpy(shownCard[i++],"# #      #");
			strcpy(shownCard[i++],"## ####  #");
			strcpy(shownCard[i++],"## #     #");
			strcpy(shownCard[i++],"#  ###   #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#     # ##");
			strcpy(shownCard[i++],"#  ###  ##");
			strcpy(shownCard[i++],"#      # #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
		case six:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #     #");
			strcpy(shownCard[i++],"# #      #");
			strcpy(shownCard[i++],"##  ##   #");
			strcpy(shownCard[i++],"## #     #");
			strcpy(shownCard[i++],"#  ###   #");
			strcpy(shownCard[i++],"#  #  #  #");
			strcpy(shownCard[i++],"#  #  # ##");
			strcpy(shownCard[i++],"#   ##  ##");
			strcpy(shownCard[i++],"#      # #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
		case seven:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #     #");
			strcpy(shownCard[i++],"# #      #");
			strcpy(shownCard[i++],"## ####  #");
			strcpy(shownCard[i++],"##    #  #");
			strcpy(shownCard[i++],"#    #   #");
			strcpy(shownCard[i++],"#    #   #");
			strcpy(shownCard[i++],"#   #   ##");
			strcpy(shownCard[i++],"#   #   ##");
			strcpy(shownCard[i++],"#      # #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
		case eight:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #     #");
			strcpy(shownCard[i++],"# #      #");
			strcpy(shownCard[i++],"##  ##   #");
			strcpy(shownCard[i++],"## #  #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #  #  #");
			strcpy(shownCard[i++],"#  #  # ##");
			strcpy(shownCard[i++],"#   ##  ##");
			strcpy(shownCard[i++],"#      # #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
		case nine:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #     #");
			strcpy(shownCard[i++],"# #      #");
			strcpy(shownCard[i++],"##  ##   #");
			strcpy(shownCard[i++],"## #  #  #");
			strcpy(shownCard[i++],"#  #  #  #");
			strcpy(shownCard[i++],"#   ###  #");
			strcpy(shownCard[i++],"#     # ##");
			strcpy(shownCard[i++],"#  ###  ##");
			strcpy(shownCard[i++],"#      # #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
		case skip:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #     #");
			strcpy(shownCard[i++],"# #      #");
			strcpy(shownCard[i++],"##  ##   #");
			strcpy(shownCard[i++],"## #  #  #");
			strcpy(shownCard[i++],"# #  # # #");
			strcpy(shownCard[i++],"# # #  # #");
			strcpy(shownCard[i++],"#  #  # ##");
			strcpy(shownCard[i++],"#   ##  ##");
			strcpy(shownCard[i++],"#      # #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
		case reverse:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #     #");
			strcpy(shownCard[i++],"# #  ### #");
			strcpy(shownCard[i++],"##    ## #");
			strcpy(shownCard[i++],"##   # # #");
			strcpy(shownCard[i++],"#   #    #");
			strcpy(shownCard[i++],"#    #   #");
			strcpy(shownCard[i++],"# # #   ##");
			strcpy(shownCard[i++],"# ##    ##");
			strcpy(shownCard[i++],"# ###  # #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;	
		case plus2:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #     #");
			strcpy(shownCard[i++],"# #      #");
			strcpy(shownCard[i++],"##   ##  #");
			strcpy(shownCard[i++],"##   ##  #");
			strcpy(shownCard[i++],"#    ##  #");
			strcpy(shownCard[i++],"#  ##    #");
			strcpy(shownCard[i++],"#  ##   ##");
			strcpy(shownCard[i++],"#  ##   ##");
			strcpy(shownCard[i++],"#      # #");
			strcpy(shownCard[i++],"#     #  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
		case wild:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #RB#  #");
			strcpy(shownCard[i++],"# #RRBB# #");
			strcpy(shownCard[i++],"##RRRBBB##");
			strcpy(shownCard[i++],"##RRRBBB##");
			strcpy(shownCard[i++],"##RRRBBB##");
			strcpy(shownCard[i++],"##YYYGGG##");
			strcpy(shownCard[i++],"##YYYGGG##");
			strcpy(shownCard[i++],"##YYYGGG##");
			strcpy(shownCard[i++],"# #YYGG# #");
			strcpy(shownCard[i++],"#  #YG#  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
		case plus4:
			strcpy(shownCard[i++],"##########");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"#  #BB#  #");
			strcpy(shownCard[i++],"# ##BB## #");
			strcpy(shownCard[i++],"####BB####");
			strcpy(shownCard[i++],"##RRBBGG##");
			strcpy(shownCard[i++],"##RR##GG##");
			strcpy(shownCard[i++],"##RR##GG##");
			strcpy(shownCard[i++],"##RRYYGG##");
			strcpy(shownCard[i++],"####YY####");
			strcpy(shownCard[i++],"# ##YY## #");
			strcpy(shownCard[i++],"#  #YY#  #");
			strcpy(shownCard[i++],"#   ##   #");
			strcpy(shownCard[i++],"##########");
			break;
	}
}

void addCard(struct Player *player){
	player->cards[player->cardAmount].type = rand() % (plus4 + 1);
	if(player->cards[player->cardAmount].type == wild || player->cards[player->cardAmount].type == plus4){
		player->cards[player->cardAmount].color = none;
	}
	else {
		player->cards[player->cardAmount].color = rand() % none;
	}
	player->cardAmount++;
}

void removeCard(struct Player *player,int index){
	while(index + 1 < player->cardAmount){
		player->cards[index].type = player->cards[index + 1].type;
		player->cards[index].color = player->cards[index + 1].color;
		index++;
	}
	player->cardAmount--;
}

char showName(struct Player player[],int i, int j, int turn){
	char temp[3];
	int amount;
	if(i == 2 || i == 5) {
		printf("\033[30m");
		return '=';
	}
	if(i == 3 || i == 4){
		printf("\033[%dm", (j >= 22 && j < 38 || j >= 42 && j < 58 || j >= 62 && j < 78 || j >= 82 && j < 98) ? 30 : 37);
		if(j >= 22 && j < 38) {
			if(i == 3) return player[turn % 4].name[j - 22];
			else {
				amount = player[turn % 4].cardAmount; 
				if(j % 2 == 0 && j < (amount * 2 + 21) && j != 36){
					printf("\033[40m");
					return '_';
				}
				else if(amount > 7 && j >= 35 && j < 38){
					sprintf(temp, "+%.2d", amount - 7);
					return temp[j - 35];
				}
				else return ' ';
			}
		}
		if(j >= 42 && j < 58){
			if(i == 3) return player[(turn + 1) % 4].name[j - 42];
			else {
				amount = player[(turn + 1) % 4].cardAmount; 
				if(j % 2 == 0 && j < (amount * 2 + 41) && j != 56){
					printf("\033[40m");
					return '_';
				}
				else if(amount > 7 && j >= 55){
					sprintf(temp, "+%.2d", amount - 7);
					return temp[j - 55];
				}
				else return ' ';
			}
		}
		if(j >= 62 && j < 78){
			if(i == 3) return player[(turn + 2) % 4].name[j - 62];
			else {
				amount = player[(turn + 2)% 4].cardAmount; 
				if(j % 2 == 0 && j < (amount * 2 + 61) && j != 76){
					printf("\033[40m");
					return '_';
				}
				else if(amount > 7 && j >= 75){
					sprintf(temp, "+%.2d", amount - 7);
					return temp[j - 75];
				}
				else return ' ';
			}
		}
		if(j >= 82 && j < 98){
			if(i == 3) return player[(turn + 3) % 4].name[j - 82];
			else {
				amount = player[(turn + 3) % 4].cardAmount; 
				if(j % 2 == 0 && j < (amount * 2 + 81) && j != 96){
					printf("\033[40m");
					return '_';
				}
				else if(amount > 7 && j >= 95){
					sprintf(temp, "+%.2d", amount - 7);
					return temp[j - 95];
				}
				else return ' ';
			}
		}
	}
	return '#';
}

void cardSelection(struct Card cards[],int cardAmount,int choice,int i){
	printColor(none,"BBBBB",false);
	if(choice - 3 < 0) printColor(none,"BBBBB",true);
	else{
		showCard(cards[choice - 3].type);
		printColor(cards[choice - 3].color,shownCard[i - 10],false);
	}
	printColor(none,"BBBBB",false);
	if(choice - 2 < 0) printColor(none,"BBBBB",true);
	else{
		showCard(cards[choice - 2].type);
		printColor(cards[choice - 2].color,shownCard[i - 10],false);
	}
	printColor(none,"BBBBB",false);
	if(choice - 1 < 0) printColor(none,"BBBBB",true);
	else{
		showCard(cards[choice - 1].type);
		printColor(cards[choice - 1].color,shownCard[i - 10],false);
	}
	printColor(none,"BBBBB",false);
	showCard(cards[choice].type);
	printColor(cards[choice].color,shownCard[i - 10],true);
	printColor(none,"BBBBB",false);
	if(choice + 1 >= cardAmount) printColor(none,"BBBBB",true);
	else{
		showCard(cards[choice + 1].type);
		printColor(cards[choice + 1].color,shownCard[i - 10],false);
	}
	printColor(none,"BBBBB",false);
	if(choice + 2 >= cardAmount) printColor(none,"BBBBB",true);
	else{
		showCard(cards[choice + 2].type);
		printColor(cards[choice + 2].color,shownCard[i - 10],false);
	}
	printColor(none,"BBBBB",false);
	if(choice + 3 >= cardAmount) printColor(none,"BBBBB",true);
	else{
		showCard(cards[choice + 3].type);
		printColor(cards[choice + 3].color,shownCard[i - 10],false);
	}
	printColor(none,"BBBBB",false);
}

char actionBar(bool isAI,int j){
	if(viewingCard) return '#';
	char wait[] = "Waiting...";
	char play[] = "|PLAY|";
	char draw[] = "|DRAW|";
	char exit[] = "|EXIT|";
	if(isAI){
		if(j >= 55 && j < 65){
			printf("\033[30m");
			return wait[j - 55];
		}
	}
	else{
		if(j >= 33 && j < 39){
			if(choice == 0) printf("\033[40m\033[37m");
			else printf("\033[30m");
			return play[j - 33];	
		}
		else if(j >= 57 && j < 63){
			if(choice == 1) printf("\033[40m\033[37m");
			else printf("\033[30m");
			return draw[j - 57];
		}
		else if(j >= 81 && j < 87){
			if(choice == 2) printf("\033[40m\033[37m");
			else printf("\033[30m");
			return exit[j - 81];
		}
		else return '#';
	}
}

int next(int turn){
	if(reversed) return (turn + totalPlayer - 1) % totalPlayer;
	else return (turn + 1) % totalPlayer; 
}

void apply(struct Player *player, int *index, enum cardTypes type){
	switch(type){
		case skip:
			*index = next(*index);
			break;
		case reverse:
			reversed = !reversed;
			break;
		case plus2:
			addCard(player);
			addCard(player);
			break;
		case plus4:
			addCard(player);
			addCard(player);
			addCard(player);
			addCard(player);
			break;
	}
}

int main(){
	srand(time(0));
	struct Player player[totalPlayer];
	char temp[nameLimit + 1];
	for(int i = 0; i < totalPlayer; i++){
		sprintf(temp,"Player %d", i + 1);
		sprintf(player[i].name, "%-16s", temp);
		player[i].cardAmount = 0;
		player[i].isAI = true;
		for(int j = 0; j < startingCard; j++) addCard(&player[i]);
	}
	player[0].isAI = !false;
	int playerTurn = 0, cardIndex, tempInt, AIchoice[cardLimit];
	char tempc, input;
	struct Card discardpile, colors[none - 1];
	for(int i = 0; i < none; i++) colors[i].color = i;
	discardpile.type = rand() % (plus4 + 1);
	discardpile.color = rand() % none;
	while(true){
		showCard(discardpile.type);
		for(int i = 1; i <= 30; i++){
			printf("\033[%dm",(i >= 2 && i <= 5 || i == 29) ? 47 : 44);
				for(int j = 1; j <= 120; j++){
					if(i >= 10 && i < 24 && j == 50 && !viewingCard){
						printColor(discardpile.color,shownCard[i - 10],true);
						printf("\033[44m");
						j = 69;		
					}
					else if(i == 29){
						printf("\033[37m\033[47m");
						tempc = actionBar(player[playerTurn].isAI,j);
						printf("%c", tempc);
					}
					else if(!(i >= 10 && i < 24 && viewingCard)){
						printf("\033[34m");
						tempc = showName(player,i,j,playerTurn);
						printf("%c", tempc);
						if(tempc == '_') printf("\033[47m");
					}
					else {
						cardSelection((isColorless) ? colors : player[playerTurn].cards, (isColorless) ? none : player[playerTurn].cardAmount,choice,i);
						j = 120;
					}
				}
			printf("\033[40m%s", (i == 30) ? " " : " \n");
		}
		printf("\033[0m");
		printf("\nCurrentChoiceCounter = %d, playerTurn = %d, reversed = %s", choice, playerTurn + 1, (reversed) ? "yes" : "no");
		for(int i = 0; i < totalPlayer; i++){
			if(player[i].cardAmount == 0) {
				printf("\nPlayer %d wins", i + 1);
				return 0;
			}
		}
		if(player[playerTurn].isAI){
			tempInt = 0;
			for(int i = 0; i < player[playerTurn].cardAmount; i++){
				if(player[playerTurn].cards[i].type == discardpile.type || player[playerTurn].cards[i].color == discardpile.color || player[playerTurn].cards[i].color == none){
					AIchoice[tempInt++] = i;
				}
			}
			if(tempInt == 0){
				addCard(&player[playerTurn]);
				playerTurn = next(playerTurn);
			}
			else{
				tempInt = AIchoice[rand() % tempInt];
				if(player[playerTurn].cards[tempInt].color == none) discardpile.color = rand() % none;
				else discardpile.color = player[playerTurn].cards[tempInt].color;
				discardpile.type = player[playerTurn].cards[tempInt].type;
				removeCard(&player[playerTurn], tempInt);
				apply(&player[next(playerTurn)], &playerTurn, discardpile.type);
				playerTurn = next(playerTurn);
			}
			Sleep(1000);
		}
		else {
			input = getche();
			if(input == 'a'){
				choice--;
				if(choice < 0) choice = 0;	
			}
			if(input == 'd'){
				choice++;
				if(choice > 2 && !viewingCard) choice = 2;
				if(choice > player[playerTurn].cardAmount - 1 && !isColorless && viewingCard) choice--;
				else if(choice > none - 1 && viewingCard && isColorless) choice--;
			}
			if(input == 'q'){
				isColorless = false;
				viewingCard = false;
				choice = 0;
			}
			if(input == ' ') {
				if(choice == 0 && !viewingCard){
					viewingCard = true;
					choice = player[playerTurn].cardAmount / 2;
				}
				else if(choice == 1 && !viewingCard){
					addCard(&player[playerTurn]);
					playerTurn = next(playerTurn);
				}
				else if(choice == 2 && !viewingCard){
					break;
				}
				else{
					if(player[playerTurn].cards[choice].color == none  && !isColorless){
						for(int k = 0; k < none; k++) colors[k].type = player[playerTurn].cards[choice].type;
						cardIndex = choice;
						choice = 0;
						isColorless = true;
					}
					else if(player[playerTurn].cards[choice].type == discardpile.type || player[playerTurn].cards[choice].color == discardpile.color || isColorless){
						if(!isColorless) cardIndex = choice;
						discardpile.type = player[playerTurn].cards[cardIndex].type;
						discardpile.color = (isColorless) ? colors[choice].color : player[playerTurn].cards[cardIndex].color;
						removeCard(&player[playerTurn],cardIndex);
						viewingCard = false;
						isColorless = false;
						apply(&player[next(playerTurn)], &playerTurn, discardpile.type);
						playerTurn = next(playerTurn);
						choice = 0;
					}
				}
			}
		}
		system("cls");
	}
	return 0;
}
