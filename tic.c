/*
 * Tic-Tac-Toe in C
 * Features: 2-player mode, vs Computer (Easy / Medium / Hard),
 *           minimax AI, input validation, session scoreboard.
 *
 * Compile: gcc tictactoe.c -o tictactoe -Wall
 * Run:     ./tictactoe
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE  3
#define EMPTY ' '
#define HUMAN 'X'
#define CPU   'O'
#define DRAW  'D'

typedef struct {
    int xWins;
    int oWins;
    int draws;
} Score;

/* ---------- Board helpers ---------- */

void initBoard(char b[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            b[i][j] = EMPTY;
}

void printBoard(char b[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        printf(" ");
        for (int j = 0; j < SIZE; j++) {
            if (b[i][j] == EMPTY)
                printf("%d", i * SIZE + j + 1);   /* show cell number */
            else
                printf("%c", b[i][j]);
            if (j < SIZE - 1) printf(" | ");
        }
        printf("\n");
        if (i < SIZE - 1) printf("---+---+---\n");
    }
    printf("\n");
}

/* Returns 'X' or 'O' if someone won, DRAW if board is full, 0 if game continues */
char getResult(char b[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (b[i][0] != EMPTY && b[i][0] == b[i][1] && b[i][1] == b[i][2])
            return b[i][0];                       /* row */
        if (b[0][i] != EMPTY && b[0][i] == b[1][i] && b[1][i] == b[2][i])
            return b[0][i];                       /* column */
    }
    if (b[1][1] != EMPTY) {
        if (b[0][0] == b[1][1] && b[1][1] == b[2][2]) return b[1][1];
        if (b[0][2] == b[1][1] && b[1][1] == b[2][0]) return b[1][1];
    }
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (b[i][j] == EMPTY) return 0;
    return DRAW;
}

/* ---------- AI ---------- */

/* Minimax: CPU ('O') maximizes, HUMAN ('X') minimizes.
   Depth is used so faster wins / slower losses are preferred. */
int minimax(char b[SIZE][SIZE], int depth, int isMax) {
    char r = getResult(b);
    if (r == CPU)   return 10 - depth;
    if (r == HUMAN) return depth - 10;
    if (r == DRAW)  return 0;

    int best = isMax ? -1000 : 1000;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (b[i][j] != EMPTY) continue;
            b[i][j] = isMax ? CPU : HUMAN;
            int val = minimax(b, depth + 1, !isMax);
            b[i][j] = EMPTY;                      /* undo move */
            if (isMax  && val > best) best = val;
            if (!isMax && val < best) best = val;
        }
    }
    return best;
}

int bestMove(char b[SIZE][SIZE]) {
    int best = -1000, move = -1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (b[i][j] != EMPTY) continue;
            b[i][j] = CPU;
            int val = minimax(b, 1, 0);
            b[i][j] = EMPTY;
            if (val > best) { best = val; move = i * SIZE + j; }
        }
    }
    return move;
}

int randomMove(char b[SIZE][SIZE]) {
    int cells[SIZE * SIZE], n = 0;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (b[i][j] == EMPTY) cells[n++] = i * SIZE + j;
    return cells[rand() % n];
}

/* difficulty: 1 = Easy (random), 2 = Medium (50% smart), 3 = Hard (unbeatable) */
int cpuMove(char b[SIZE][SIZE], int difficulty) {
    if (difficulty == 1) return randomMove(b);
    if (difficulty == 2) return (rand() % 2) ? bestMove(b) : randomMove(b);
    return bestMove(b);
}

/* ---------- Input ---------- */

int readInt(const char *prompt, int min, int max) {
    char line[64];
    int value;
    while (1) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) exit(0);     /* EOF */
        if (sscanf(line, "%d", &value) == 1 && value >= min && value <= max)
            return value;
        printf("Invalid input. Enter a number from %d to %d.\n", min, max);
    }
}

int readHumanMove(char b[SIZE][SIZE], char player) {
    while (1) {
        char prompt[40];
        snprintf(prompt, sizeof(prompt), "Player %c, choose a cell (1-9): ", player);
        int cell = readInt(prompt, 1, 9) - 1;
        if (b[cell / SIZE][cell % SIZE] == EMPTY) return cell;
        printf("That cell is already taken. Try again.\n");
    }
}

/* ---------- Game loop ---------- */

void updateScore(Score *s, char result) {
    if (result == 'X') s->xWins++;
    else if (result == 'O') s->oWins++;
    else s->draws++;
}

/* mode: 1 = two players, 2 = vs computer */
void playGame(Score *s, int mode, int difficulty) {
    char board[SIZE][SIZE];
    char turn = 'X', result = 0;
    initBoard(board);

    while (!(result = getResult(board))) {
        printBoard(board);
        int cell;
        if (mode == 2 && turn == CPU) {
            cell = cpuMove(board, difficulty);
            printf("Computer plays %d\n", cell + 1);
        } else {
            cell = readHumanMove(board, turn);
        }
        board[cell / SIZE][cell % SIZE] = turn;
        turn = (turn == 'X') ? 'O' : 'X';
    }

    printBoard(board);
    if (result == DRAW)
        printf("It's a draw!\n");
    else if (mode == 2 && result == CPU)
        printf("Computer (O) wins!\n");
    else
        printf("Player %c wins!\n", result);

    updateScore(s, result);
}

void showScore(const Score *s) {
    printf("\n===== Scoreboard =====\n");
    printf("X wins: %d\nO wins: %d\nDraws : %d\n", s->xWins, s->oWins, s->draws);
    printf("======================\n");
}

int main(void) {
    Score score = {0, 0, 0};
    srand((unsigned)time(NULL));

    while (1) {
        printf("\n===== TIC-TAC-TOE =====\n");
        printf("1. Two players\n");
        printf("2. Play vs Computer\n");
        printf("3. Show scoreboard\n");
        printf("4. Exit\n");
        int choice = readInt("Choose: ", 1, 4);

        if (choice == 1) {
            playGame(&score, 1, 0);
        } else if (choice == 2) {
            printf("\nDifficulty: 1. Easy  2. Medium  3. Hard\n");
            int d = readInt("Choose: ", 1, 3);
            playGame(&score, 2, d);
        } else if (choice == 3) {
            showScore(&score);
        } else {
            showScore(&score);
            printf("Goodbye!\n");
            break;
        }
    }
    return 0;
}