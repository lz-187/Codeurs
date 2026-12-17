#include <stdlib.h>
#include <stdio.h>


typedef struct CodeLM{
    int n; //nombre de registre
    int l_max;
    int** sequences;
    
    int* polynome;
    int nbPolynome;
} CodeLM;

typedef struct CodeGold{
    int n;
    int l_max;

    CodeLM code1;
    CodeLM code2;
    int** sequences;
    
} CodeGold;

typedef struct CodeJPL{
    int l_max;
    int n_max;

    CodeLM code1;
    CodeLM code2;
    CodeLM code3;
    int** sequences;
    
} CodeJPL;


int max(int a, int b);
int xor(int a, int b);
int* xorTwoSeq(int* seq1, int* seq2, int n);
bool inList(int n, int* liste, int len_liste);
void trierPolynome(CodeLM* code_lm);
int* xorTwoSeqDl(int* seq1, int* seq2, int length1, int length2);
void freeMatrice(CodeLM* code_lm);
void printMatrice(int** sequences, int n, int l_max);

void genJPLCode(CodeJPL* code_jpl);
int** xorTwoClmDl(CodeLM* code1, CodeLM* code2);
void genCodesLm(CodeLM* code_lm);
void initGold(CodeGold* code_g, int n, int* polynome1, int* polynome2, int nbp1, int nbp2);
void genGoldCode(CodeGold* code_g);
void freeJPLCode(CodeJPL* code_jpl);
void freeGoldCode(CodeGold* code_g);



int main(){

    printf("-----------Codeur à longueur maximale--------\n");
    CodeLM code_lm;
    code_lm.n = 5; //nombre de registre
    code_lm.l_max = (1<<code_lm.n)-1;

    int polynome[] = {5, 2};
    code_lm.polynome = polynome;
    code_lm.nbPolynome = sizeof(polynome)/sizeof(polynome[0]);
    trierPolynome(&code_lm);

    genCodesLm(&code_lm); 
    // printMatrice(code_lm.sequences, code_lm.n, code_lm.l_max);

    freeMatrice(&code_lm);

    //Code de Gold
    // printf("\n-------Codeur de Gold--------\n");
    // CodeGold code_g;
    // int n = 5;
    // int polynome1[]={5,3,2,4};
    // int polynome2[]={5,2};
    // int nbp1 = sizeof(polynome1)/sizeof(polynome1[0]);
    // int nbp2 = sizeof(polynome2)/sizeof(polynome2[0]);
    // initGold(&code_g, n, polynome1, polynome2, nbp1, nbp2);
    
    // genGoldCode(&code_g);
    // printMatrice(code_g.sequences, code_g.n, code_g.l_max);

    // freeGoldCode(&code_g);

    //Code JPL
    printf("\n------Codeur de JPL---------\n");
    
    CodeJPL code_jpl;

    CodeLM code_lm1;
    code_lm1.n = 3;
    code_lm1.l_max = (1<<code_lm1.n)-1;
    int polynome1[]={1,3};
    code_lm1.polynome=polynome1;
    code_lm1.nbPolynome=sizeof(polynome1)/sizeof(polynome1[0]);
    trierPolynome(&code_lm1);
    genCodesLm(&code_lm1);
    
    CodeLM code_lm2;
    code_lm2.n = 5;
    code_lm2.l_max = (1<<code_lm2.n)-1;
    int polynome2[]={5, 3, 4, 2};
    code_lm2.polynome=polynome2;
    code_lm2.nbPolynome=sizeof(polynome2)/sizeof(polynome2[0]);
    trierPolynome(&code_lm2);
    genCodesLm(&code_lm2);

    CodeLM code_lm3;
    code_lm3.n = 7;
    code_lm3.l_max = (1<<code_lm3.n)-1;
    int polynome3[]={7,3};
    code_lm3.polynome=polynome3;
    code_lm3.nbPolynome=sizeof(polynome3)/sizeof(polynome3[0]);
    trierPolynome(&code_lm3);
    genCodesLm(&code_lm3);

    int l_max_jpl = (code_lm1.l_max)*(code_lm2.l_max)*(code_lm3.l_max);
    code_jpl.l_max=l_max_jpl;
    code_jpl.code1=code_lm1;
    code_jpl.code2=code_lm2;
    code_jpl.code3=code_lm3;

    int n_jpl = (code_lm1.n+code_lm2.n)+code_lm3.n;
    code_jpl.n_max=n_jpl;

    genJPLCode(&code_jpl);
    // printMatrice(code_jpl.sequences, n_jpl, code_jpl.l_max);

    int nb_ligne=0;
    for(int i=0; i<code_jpl.l_max; i++){
        nb_ligne++;
    }
    printf("nombre de ligne : %d",nb_ligne);

    freeJPLCode(&code_jpl);

    return 0;
}


//--------------Codeur JPL

void genJPLCode(CodeJPL* code_jpl){
    int** sequence_xor1=xorTwoClmDl(&code_jpl->code1, &code_jpl->code2);
    CodeLM code_lm12;
    code_lm12.l_max = code_jpl->code1.l_max*code_jpl->code2.l_max;
    code_lm12.n = code_jpl->code1.n*code_jpl->code2.n;
    code_lm12.sequences=sequence_xor1;

    int** sequence_xor2=xorTwoClmDl(&code_jpl->code3, &code_lm12);
    code_jpl->sequences=sequence_xor2;
}

int** xorTwoClmDl(CodeLM* code1, CodeLM* code2){
    int length = (code1->l_max)*(code2->l_max);
    int** sequences = calloc(length, sizeof(int*));

    int l1 = code1->l_max;
    int l2 = code2->l_max;
    int n1 = code1->n;
    int n2 = code2->n;

    for(int i=0; i<length; i++){

        sequences[i]=xorTwoSeqDl(code1->sequences[i%l1], code2->sequences[i%l2], n1, n2);

    }
    return sequences;
}

int* xorTwoSeqDl(int* seq1, int* seq2, int length1, int length2){
    int n = length1+length2;
    int* seq = calloc(n, sizeof(int*));
    int compteur = 0;

    int indiceA = 0;
    int indiceB = 0;
    while(compteur<n){
        if(indiceA==length1){
            indiceA=0;
        }

        if(indiceB==length2){
            indiceB=0;
        }
        
        seq[compteur]=xor(seq1[indiceA], seq2[indiceB]);

        indiceA++;
        indiceB++;

        compteur++;
    }

    return seq;
}

void freeJPLCode(CodeJPL* code_jpl){
    freeMatrice(&code_jpl->code1);
    freeMatrice(&code_jpl->code2);
    freeMatrice(&code_jpl->code3);

    for(int i=0; i<code_jpl->l_max; i++){
        free(code_jpl->sequences[i]);
    }
    free(code_jpl->sequences);
}

//-----------Codeur Gold

void initGold(CodeGold* code_g, int n, int* polynome1, int* polynome2, int nbp1, int nbp2){
    code_g->n = n;
    code_g->l_max = (1<<n)-1;

    CodeLM code1;
    code1.n = n;
    code1.l_max = (1<<n)-1;

    CodeLM code2;
    code2.n = n;
    code2.l_max = (1<<n)-1;

    code1.polynome = polynome1;
    code2.polynome = polynome2;
    code1.nbPolynome = nbp1;    
    code2.nbPolynome = nbp2;    
    trierPolynome(&code1);
    trierPolynome(&code2);

    code_g->code1 = code1;
    code_g->code2 = code2;

    genCodesLm(&code_g->code1);
    genCodesLm(&code_g->code2);
}

void genGoldCode(CodeGold* code_g){
    code_g->sequences = calloc(code_g->l_max, sizeof(int*));

    for(int i=0; i<code_g->l_max; i++){
        code_g->sequences[i]=xorTwoSeq(code_g->code1.sequences[i],code_g->code2.sequences[i], code_g->n);
    }
}

//-----------Codeur Longueur Maximale

void genCodesLm(CodeLM* code_lm){
    code_lm->sequences = calloc(code_lm->l_max, sizeof(int*));
    for(int i=0; i<code_lm->l_max; i++){
        code_lm->sequences[i]=calloc(code_lm->n, sizeof(int));
        
    }
    for(int i=0; i<code_lm->n; i++){
        code_lm->sequences[0][i]=1;
    }

    int somme_xor=0;
    //tester avec l_max+1 pour la dernière suite
    for(int i=1; i<code_lm->l_max; i++){
        //calcul xor
        somme_xor=code_lm->sequences[i-1][code_lm->polynome[code_lm->nbPolynome-1]-1];
        for(int j=code_lm->n-1; j>0; j--){
            if(inList(j, code_lm->polynome, code_lm->nbPolynome) && j!=code_lm->polynome[code_lm->nbPolynome-1]){
                somme_xor = xor(somme_xor, code_lm->sequences[i-1][j-1]);
            }
        }
        //decalage
        for(int x=0; x<code_lm->n-1; x++){
            code_lm->sequences[i][x+1]=code_lm->sequences[i-1][x];
        }
        //ecrasement du premier
        code_lm->sequences[i][0]=somme_xor;
    }
}


int* xorTwoSeq(int* seq1, int* seq2, int n){
    int* seq = calloc(n, sizeof(int));
    for(int i=0; i<n; i++){
        seq[i]=xor(seq1[i], seq2[i]);
    }
    return seq;
}

void trierPolynome(CodeLM* code_lm){  
    for(int i=0; i<code_lm->nbPolynome; i++){
        for(int j=i+1; j<code_lm->nbPolynome; j++){
            if(code_lm->polynome[i]>code_lm->polynome[j]){
                int tmp = code_lm->polynome[i];
                code_lm->polynome[i]=code_lm->polynome[j];
                code_lm->polynome[j]=tmp;
            }
        }
    }
}

bool inList(int n, int* liste, int len_liste){
    for(int i=0; i<len_liste; i++){
        if(liste[i]==n){
            return true;
        }
    }
    return false;
}

void printMatrice(int** sequences, int n, int l_max){
    for(int i=0; i<l_max; i++){
        printf("\n");
        for(int j=0; j<n; j++){
            printf("%d", sequences[i][j]);
        }
    }
}

void freeMatrice(CodeLM* code_lm){
    for(int i=0; i<code_lm->l_max; i++){
        free(code_lm->sequences[i]);
    }
    free(code_lm->sequences);
}

void freeGoldCode(CodeGold* code_g){
    freeMatrice(&code_g->code1);
    freeMatrice(&code_g->code2);
    
    for(int i=0; i<code_g->l_max; i++){
        free(code_g->sequences[i]);
    }
    free(code_g->sequences);
}

int xor(int a, int b){
    if(a&&b){
        return 0;
    }
    else if(a==0 && b==1){
        return 1;
    }
    else if(a==1 && b==0){
        return 1;
    }
    else if(a==1 && b==1){
        return 0;
    }
}


int max(int a, int b){
    if(a>b){
        return a;
    }
    else{
        return b;
    }
}