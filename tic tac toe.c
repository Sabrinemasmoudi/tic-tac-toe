#include <stdio.h>  // Inclut la bibliothèque standard d'entrée/sortie, nécessaire pour utiliser des fonctions comme printf(), scanf(), etc.
#include <stdlib.h> // Inclut la bibliothèque standard qui fournit des fonctions utilitaires comme malloc(), free(), rand(), etc.
#include <windows.h> // Inclut la bibliothèque spécifique aux systèmes Windows pour utiliser des fonctionnalités telles que les fonctions liées à la console et les commandes système (comme system("cls") pour nettoyer l'écran).
#include <conio.h> // Inclut la bibliothèque pour les fonctions d'entrée/sortie de la console comme _kbhit() et _getch(), qui permettent de d�tecter les touches appuyées sans attendre un retour à la ligne.
#include <time.h> // Inclut la bibliothèque pour manipuler le temps et les dates, notamment avec des fonctions comme time() et srand(), utiles pour la génèration de nombres aléatoires.


// --- Déclarations ---
void menu();                // Fonction qui affiche le menu principal
void start_game();          // Fonction qui lance une partie
void draw_board();          // Fonction qui dessine le plateau de jeu
int check_win();            // Fonction qui vérifie s'il y a un gagnant
void put_X_O(char ch, int pos);   // Fonction qui place un X ou un O sur le plateau
void reset_board();         // Fonction qui réinitialise le plateau
void gotoxy(int x, int y);  // Fonction qui déplace le curseur à une position donnée
void set_color(int color);  // Fonction qui change la couleur du texte dans la console
void display_scores();      // Fonction qui affiche les scores
void welcome_animation();   // Fonction qui affiche une animation d'accueil
void rules();               // Fonction qui affiche les règles du jeu
void game_over_message(int result);  // Fonction qui affiche un message de fin de jeu
void delay(int milliseconds);    // Fonction qui ajoute un délai entre les actions
int bot_move();             // Fonction qui génère un mouvement aléatoire pour l'IA
void choose_mode();         // Fonction pour choisir le mode de jeu (Joueur vs Joueur ou Joueur vs Ordinateur)


// --- Variables globales ---
COORD coord = {0, 0};              // Structure pour controler la position du curseur dans la console
char board[9];                     // Tableau représentant le plateau de jeu
int player;                         // Indicateur du joueur actuel (1 ou 2)
int choice;                         // Choix du joueur pour la case (1-9)
char mark;                          // 'X' ou 'O', selon le joueur actuel
int score_X = 0, score_O = 0;       // Scores des joueurs X et O
int mode = 1;                       // Mode de jeu (1 = JvJ, 2 = JvIA)


// --- Fonctions système ---
void gotoxy(int x, int y) { //Elle est utilisée pour faire des interfaces plus jolies dans la console (ex : placer des choses à l'écran précisément).
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void set_color(int color) { //Cette fonction change la couleur du texte dans la console.
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void delay(int milliseconds) {
    Sleep(milliseconds);// Met en pause l'exécution du programme pour le nombre de millisecondes spécifié
}

// --- Programme principal ---
int main() {
srand(time(NULL));  // time(NULL) retourne le nombre de secondes écoulées depuis 1970.Ce nombre change chaque seconde, donc srand() re�oit une valeur différente chaque fois
    welcome_animation();  // Affiche l'animation de bienvenue
    while (1) {
        menu();  // Affiche le menu principal et attend l'entrée de l'utilisateur
    }
    return 0;
}


// --- Menu principal ---
void menu() {
    int choix;
    system("cls");  // Efface l'écran
    set_color(14);  // Change la couleur du texte
    printf("\n  --------- TIC TAC TOE ---------\n");
    set_color(12);  // Change la couleur du texte
    printf("  1 : Jouer avec X\n");
    printf("  2 : Jouer avec O\n");
    printf("  3 : Voir les regles\n");
    printf("  4 : Voir les scores\n");
    printf("  5 : Quitter\n");
    set_color(14);  // Change la couleur du texte
    printf("  --------------------------------\n");
    printf("  Votre choix : ");
    scanf("%d", &choix);  // Récupére l'entrée de l'utilisateur

    switch (choix) {  // Utilise un switch pour gérer les différentes options
        case 1:
        case 2:
            player = choix;  // Affecte la valeur choisie (1 ou 2) à player
            choose_mode();    // Permet à l'utilisateur de choisir le mode de jeu
            start_game();     // Lance la partie
            break;
        case 3:
            rules();          // Affiche les règles
            break;
        case 4:
            display_scores(); // Affiche les scores actuels
            break;
        case 5:
            exit(0);          // Quitte le programme
        default:
            printf("  Choix invalide. Appuyez sur une touche...\n");
            _getch();         // Attend que l'utilisateur appuie sur une touche
            break;
    }
}

// --- Choix du mode ---
void choose_mode() {
    system("cls");  // Efface l'écran
    printf("\n  Choisissez le mode de jeu :\n");
    printf("  1. Joueur vs Joueur\n");
    printf("  2. Joueur vs Ordinateur (Bot)\n");
    printf("  Votre choix : ");
    scanf("%d", &mode);  // Récupére le choix de l'utilisateur
    if (mode != 1 && mode != 2) {  // Si le choix n'est ni 1 ni 2, le programme d�finit le mode par défaut à 1
        printf("  Mode invalide. Mode par d�faut : Joueur vs Joueur.\n");
        mode = 1;
        delay(1000);  // Ajoute une pause de 1 seconde
    }
}

// --- Animation de bienvenue ---
void welcome_animation() {
    int i;
    system("cls");
    set_color(11);  // Change la couleur du texte
    printf("\n\n\n\n\t\tChargement du jeu");
    for (i = 0; i < 10; i++) {
        printf(".");
        delay(400);  // Pause de 400 millisecondes entre chaque point
    }
    printf("\n\n\t\tBienvenue dans TIC TAC TOE !\n");
    delay(1000);  // Pause de 800 millisecondes
    set_color(15);  // Réinitialise la couleur du texte
}

// --- Règles ---
void rules() {
    system("cls");  // Efface l'écran
    set_color(9);   // Change la couleur du texte
    printf("\n  ----- REGLES DU JEU -----\n");
    printf("  1. Deux joueurs jouent chacun leur tour.\n");
    printf("  2. Le joueur X commence en premier.\n");
    printf("  3. Le premier a aligner 3 symboles gagne.\n");
    printf("  4. Si toutes les cases sont remplies sans vainqueur,\n");
    printf("     la partie est declaree nulle.\n");
    printf("\n  Appuyez sur une touche pour revenir au menu...\n");
    _getch();  // Attend que l'utilisateur appuie sur une touche pour revenir au menu
}

// --- Scores ---
void display_scores() {
    system("cls");  // Efface l'écran
    set_color(10);  // Change la couleur du texte
    printf("\n  ------- SCORES ACTUELS -------\n");
    set_color(12);
    printf("  Joueur X : %d\n", score_X);  // Affiche le score du joueur X
    printf("  Joueur O : %d\n", score_O);  // Affiche le score du joueur O
    set_color(10);
    printf("  -------------------------------\n");
    printf("  Appuyez sur une touche pour revenir au menu...\n");
    _getch();  // Attend que l'utilisateur appuie sur une touche pour revenir au menu
}


// --- Réinitialiser le plateau ---
void reset_board() {
    int i;
    for (i = 0; i < 9; i++) {
        board[i] = '1' + i;  // Réinitialise le plateau de jeu avec les chiffres 1 à 9
    }
}

// --- Plateau ---
void draw_board() {
    system("cls");  // Efface l'écran de la console pour afficher un nouveau plateau propre

    printf("\n\n");  // Ajoute deux lignes vides pour espacer le plateau du haut de la console

    // Première rangée du plateau
    printf("       |       |       \n");  // Ligne vide avec séparateurs verticaux
    printf("   %c   |   %c   |   %c   \n", board[0], board[1], board[2]);  // Affiche les cases 0, 1, 2 avec de l'espace autour
    printf("_______|_______|_______\n");  // Séparateur horizontal entre les rangées

    // Deuxième rangée du plateau
    printf("       |       |       \n");  // Ligne vide
    printf("   %c   |   %c   |   %c   \n", board[3], board[4], board[5]);  // Affiche les cases 3, 4, 5
    printf("_______|_______|_______\n");  // Séparateur horizontal

    // Troisième rangée du plateau
    printf("       |       |       \n");  // Ligne vide
    printf("   %c   |   %c   |   %c   \n", board[6], board[7], board[8]);  // Affiche les cases 6, 7, 8
    printf("       |       |       \n\n");  // Ligne finale pour finir le plateau proprement

}

// --- Marquage ---
void put_X_O(char ch, int pos) {
    board[pos - 1] = ch;  // Remplace la case spécifiée par 'X' ou 'O' en fonction de la position
}

// --- Vérifier le gagnant ---
int check_win() {
    int win_cases[8][3] = {
        {0,1,2}, {3,4,5}, {6,7,8},  // Lignes horizontales
        {0,3,6}, {1,4,7}, {2,5,8},  // Lignes verticales
        {0,4,8}, {2,4,6}            // Diagonales
    };
    int i;
    for (i = 0; i < 8; i++) {  // Vérification de chaque combinaison gagnante
        if (board[win_cases[i][0]] == board[win_cases[i][1]] &&
            board[win_cases[i][1]] == board[win_cases[i][2]]) {
            if (board[win_cases[i][0]] == 'X') score_X++;  // Si le gagnant est 'X', incrémente le score de 'X'
            else score_O++;  // Si le gagnant est 'O', incrémente le score de 'O'
            return 1;  // Retourne 1 pour signaler qu'il y a un gagnant
        }
    }
    for (i = 0; i < 9; i++) {  // Vérifie si toutes les cases sont remplies sans vainqueur
        if (board[i] != 'X' && board[i] != 'O') return -1;  // Retourne -1 si le jeu continue (il y a encore des cases vides)
    }
    return 0;  // Retourne 0 si la partie est nulle (aucun gagnant et plus de cases vides)
}

// --- Tour du bot (IA aléatoire) ---
int bot_move() {
    int pos;
    do {
        pos = rand() % 9;  // Génére un nombre aléatoire entre 0 et 8 (position sur le plateau)
    } while (board[pos] == 'X' || board[pos] == 'O');  // V2rifie si la case est déjà occupée
    return pos + 1;  // Retourne la position sous forme de nombre entre 1 et 9
}

// --- Partie ---
void start_game() {
    int game_status = -1;  // Variable pour suivre l'état du jeu (0 pour nul, 1 pour gagnant, -1 pour continuer)
    reset_board();  // Réinitialise le plateau
    int first_player = player;  // Mémorise le premier joueur

    do {
        while (game_status == -1) {  // Tant qu'il n'y a pas de gagnant
            draw_board();  // Affiche le plateau

            if (mode == 2 && ((player == 2 && first_player == 1) || (player == 1 && first_player == 2))) {
                // Mode Joueur vs Ordinateur (Bot)
                printf("  Bot (%c) joue...\n", (player == 1) ? 'X' : 'O');
                delay(1000);  // Délai pour simuler le temps de réflexion du bot
                choice = bot_move();  // Le bot fait son coup
                mark = (player == 1) ? 'X' : 'O';  // Choisit le symbole en fonction du joueur
                put_X_O(mark, choice);  // Applique le coup du bot
            } else {
                // Mode Joueur vs Joueur
                mark = (player == 1) ? 'X' : 'O';
                printf("  Joueur %d (%c), entrez une case (1-9): ", player, mark);
                scanf("%d", &choice);  // Choisit le symbole du joueur

                if (choice < 1 || choice > 9 || board[choice - 1] == 'X' || board[choice - 1] == 'O') {
                    // Vérifie si le coup est valide
                    printf("  Coup invalide. Appuyez sur une touche...\n");
                    _getch();  // Attend l'entrée de l'utilisateur pour corriger son coup
                    continue;  // Redemande un coup valide
                }
                put_X_O(mark, choice);  // Applique le coup du joueur
            }
            game_status = check_win();  // Vérifie si la partie est terminée
            if (game_status == -1)  // Si le jeu continue, change de joueur
                player = (player == 1) ? 2 : 1;
        }
        draw_board();  // Affiche le plateau final
        game_over_message(game_status);  // Affiche le message de fin de jeu

        printf("\n  Voulez-vous rejouer ? (1 = Oui, 0 = Non): ");
        int replay;
        scanf("%d", &replay);  // Demande si l'utilisateur veut rejouer
        if (replay == 1) {
            game_status = -1;  // Réinitialise l'état du jeu pour recommencer
            reset_board();  // Réinitialise le plateau
            player = first_player;  // Remet le premier joueur
        } else {
            break;  // Quitte la boucle et termine le jeu
        }
    } while (1);
}
// --- Message de fin ---
void game_over_message(int result) {
    if (result == 1) {
        set_color(10);  // Changer la couleur du texte
        printf("  ==> Joueur %d (%c) GAGNE ! \n", (player == 1) ? 1 : 2, (player == 1) ? 'X' : 'O');
        // if (player == 1) {
    //printf("  ==> Joueur 1 (X) GAGNE ! \n");
    //} else {
    //printf("  ==> Joueur 2 (O) GAGNE ! \n");
    //}

    } else if (result == 0) {
        set_color(10);  // Changer la couleur du texte
        printf("  ==> Match NUL ! \n");
    }
    set_color(15);  // Réinitialiser la couleur du texte
}
