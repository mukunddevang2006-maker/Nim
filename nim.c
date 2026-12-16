#include <stdio.h>
#include <stdlib.h>

void printPiles(int piles[], int n) {
    printf("\nCurrent Piles:\n");
    for (int i = 0; i < n; i++) {
        printf("Pile %d: %d\n", i + 1, piles[i]);
    }
    printf("\n");
}

int isGameOver(int piles[], int n) {
    for (int i = 0; i < n; i++) {
        if (piles[i] > 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int n = 3;
    int piles[] = {3, 4, 5};
    int currentPlayer = 1;
    int pileChoice, removeCount;

    printf("=== NIM GAME ===\n");
    printf("Rule: The player who takes the last object wins.\n");

    while (!isGameOver(piles, n)) {
        printPiles(piles, n);
        printf("Player %d's turn.\n", currentPlayer);

        while (1) {
            printf("Choose a pile (1-%d): ", n);
            if (scanf("%d", &pileChoice) != 1) {
                while (getchar() != '\n');
                continue;
            }

            if (pileChoice < 1 || pileChoice > n || piles[pileChoice - 1] == 0) {
                printf("Invalid pile. Choose a non-empty pile between 1 and %d.\n", n);
                continue;
            }

            printf("How many objects to remove from Pile %d (1-%d)? ", pileChoice, piles[pileChoice - 1]);
            if (scanf("%d", &removeCount) != 1) {
                while (getchar() != '\n');
                continue;
            }

            if (removeCount < 1 || removeCount > piles[pileChoice - 1]) {
                printf("Invalid count. You can remove between 1 and %d objects.\n", piles[pileChoice - 1]);
                continue;
            }

            break;
        }

        piles[pileChoice - 1] -= removeCount;

        if (isGameOver(piles, n)) {
            printPiles(piles, n);
            printf("Player %d wins!\n", currentPlayer);
            break;
        }

        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }

    return 0;
}
