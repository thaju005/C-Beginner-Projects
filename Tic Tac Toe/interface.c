#include <stdio.h>
#include "custom_lib.h"

//Main menu items
char *menu[] = {
    "New Game",
    "Load Game",
    "High Score",
    "Exit"
};

void show_menu(int arr_pos){
    int menu_size = sizeof(menu)/sizeof(menu[0]),i=0;
    while(i < menu_size){
        if(arr_pos == i+1){
            printf("-> %s\n",menu[i]);
        }else{
            printf("   %s\n",menu[i]);
        }
        i++;
    }
}

//Menu building function
void main_menu(int arr_pos){
    printf("####--  Main Menu --####\n\n");
    show_menu(arr_pos);
    printf("\nPress H for help\n");
    printf("# Developed by shajahan #\n");
}

//Board Screen
int ttt_board_screen(char player1[],char player2[],int starting, char ttt_board[3][3],int new_game,int flip_symbol, char symbol[2]){
    int input=11,game_status=0; 
    static int fn_call=0;
    

    clear_screen();
    game_status=check_game_status();  
    if(game_status == 1){
        printf("%s won the match!!!\n",starting == 1 ? player2 : player1);
    }

    show_player_name(player1,player2,starting,new_game,fn_call);
    show_board(ttt_board);
    show_instruction();
    
    printf("%s's turn : ",starting == 1 ? player1 : player2);
    scanf("%d",&input);
    clear_buffer();
    if(input > 0 && input < 10){
        update_board(input,ttt_board,flip_symbol,symbol);
    }
    fn_call=1;
    //Check weather anyone won the match, if any one won the fn return 1;
    return input;
}

void show_instruction(){
    printf("enter 'x' to go back\n");
}

void show_player_name(char player1[],char player2[],int starting,int new_game,int ttt_board_screen_call){
    static int x=0;
    if(new_game == 1){
        x=0;
    }
    printf("Player1 : %s\n",player1);
    printf("Player2 : %s\n",player2);
    if(x > 0){
        return;
    }
    //Show this message only on the starting...
    if(starting == 1 && ttt_board_screen_call == 0){
        printf("%s will start with 'x'\n",player1);
        x++;
    }else{
        printf("%s will start with 'x'\n",player2);
        x++;
    }
}

void show_board(char ttt_board[3][3]){
    int i,j;
    for(i=0;i<3;i++){
        printf("\n|-----------------|\n|");
        for(j=0;j<3;j++){
            if(ttt_board[i][j] == 0){
                printf("  -  |");
                continue;
            }
            printf("  %c  |",ttt_board[i][j]);
        }
    }
    printf("\n|-----------------|\n");
}