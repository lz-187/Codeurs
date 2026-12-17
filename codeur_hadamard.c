#include <stdio.h>
#include <stdlib.h>
#include <stdlib.h>

int** genererMatrice(int); 
void printMatrice(int**, int); 
void freeMatrice(int**, int); 
int adapterDimensions(int); 
void inverserLigne(int*, int); 
int* genererCodage(int*, int*, int, int); 
void printCodage(int*, int, int);
int trouverPuissance(int);
int* etalement(int**, int, int, int);
int** genererTableDeCode(int, int, int);
int* decodage(int*, int*, int, int);

int main(){
    int nbUtilisateurs = 7;
    int dimensions = adapterDimensions(nbUtilisateurs);
    int n = trouverPuissance(dimensions);
    int taille = 1 << n;
    printf("dimensions : %d \n puissance : %d", dimensions, n);
    int** mat = genererMatrice(dimensions);
    int tailleCode = 3;
    int** codages = genererTableDeCode(nbUtilisateurs, dimensions, tailleCode);

    int u1[] = {1, 0, 1};
    int u2[] = {0, 1, 1};
    int* cu1 = mat[1];
    int* cu2 = mat[2];

    int* codage1 = genererCodage(cu1, u1, taille, tailleCode);
    int* codage2 = genererCodage(cu2, u2, taille, tailleCode);

    codages[0]=codage1;
    codages[1]=codage2;

    int* signal = etalement(codages, dimensions, tailleCode, nbUtilisateurs);

    int* decode = decodage(signal, cu1, taille, tailleCode);

    /*Affichage et tests*/
    printCodage(signal, taille, tailleCode);
    printCodage(decode, 1, tailleCode);
    /*printCodage(codage1, taille, tailleCode);*/
    /*printMatrice(mat, taille);*/

    /*libération*/
    freeMatrice(mat, taille);
    freeMatrice(codages, nbUtilisateurs);
    free(decode);
    return 0;
}

int trouverPuissance(int nbUtilisateurs){
    int puissance = 0;
    while((1 << puissance) < nbUtilisateurs){
        puissance+=1;
    }
    return puissance;
}

int** genererTableDeCode(int nbUtilisateurs, int dimensions, int tailleCode){
    int** codages = malloc(nbUtilisateurs * sizeof(int*));
    for (int i = 0; i < nbUtilisateurs; i++) {
        codages[i] = calloc(tailleCode * dimensions, sizeof(int));
    }
    return codages;
}

int** genererMatrice(int taille){
    int** mat = malloc(taille * sizeof(int*));

    for(int i=0; i<taille; i++){
        mat[i] = malloc(taille*sizeof(int));
    }
    
    mat[0][0] = 1;

    for(int len = 1; len<taille; len*=2){
        for(int y=0; y<len; y++){
            for(int x=0; x<len; x++){
                mat[y][x+len]=mat[y][x];
                mat[y+len][x]=mat[y][x];
                mat[y+len][x+len]=mat[y][x]*-1;
            }
        }
    }

    return mat;
}


void printMatrice(int** matrice, int taille){
    for(int x=0; x<taille; x++){
        printf("[");
        for(int y=0; y<taille; y++){
            printf("%3d", matrice[x][y]);
        }
        printf("] \n");
    }
}

void freeMatrice(int** matrice, int n){
    for(int x=0; x<n; x++){
        free(matrice[x]);
    }
    free(matrice);
}

int adapterDimensions(int nbUtilisateurs){
    int dimension = nbUtilisateurs;
    int compteur = 0;
    while(dimension>0){
        dimension/=2;
        compteur+=1;
    }
    return (1 << compteur);
}

int* etalement(int** codages, int dimensions, int tailleCode, int nbUtilisateurs){
    int n = dimensions*tailleCode;
    int* signal = calloc(n, sizeof(int));
    for(int i=0; i<nbUtilisateurs; i++){
        for(int j=0; j<n; j++){
            signal[j]+=codages[i][j];
        }
    }

    return signal;
}

int* genererCodage(int* ligne, int* code, int taille, int tailleCode) {
    int* codage = malloc(tailleCode* taille * sizeof(int));

    for (int codei = 0; codei < tailleCode; codei++) {
        for (int i = 0; i < taille; i++) {
            if (code[codei] == 1) {
                codage[codei * taille + i] = ligne[i];
            } else {
                codage[codei * taille + i] = ligne[i]*-1;
            }
        }
    }

    return codage;
}

void printCodage(int* codage, int taille, int tailleCode){
    printf("codage : \n{");
    for(int i=0; i<taille*tailleCode; i++){
        printf("%3d", codage[i]);
    }
    printf("}");
}

int* decodage(int* signal, int* codage, int taille, int tailleCode) {
    int* code = malloc(tailleCode * sizeof(int));

    for (int i = 0; i < tailleCode; i++) {
        int somme = 0;

        for (int j = 0; j < taille; j++) {
            somme += signal[i * taille + j] * codage[j];
        }

        printf("Bloc %d : somme = %d\n", i, somme);

        if (somme > 0) {
            code[i] = 1;
        } else {
            code[i] = 0;
        }
    }

    return code;
}

/*void inverserLigne(int* ligne, int taille){
    for(int i=0; i<taille; i++){
        ligne[i]*=-1;
    }
}
*/