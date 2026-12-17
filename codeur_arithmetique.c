#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>


typedef struct frequence{
    char lettre;
    double begin;
    double end;
    int occurrence;
} Frequence;

typedef struct tableauF{
    int messageLength;
    int length;
    Frequence* frequences;
} TableauF;

int occurencesLettre(char lettre, char* message);
void initTabFreq(char* message, char* sansDoublons, TableauF* tab_freq);
void initFreq(char* message, Frequence* freq, char lettre, float index);
void etablirFrequences(char* message, char* sansDoublons, TableauF* tab_freq);
void afficherTabFreq(TableauF* tab_freq, char* message);
char* sansDoublon(char* message);
double floatEncoder(TableauF* tab_freq, char* message);
Frequence getFrequence(TableauF* tab_freq, char lettre);
char* decoder(TableauF* tab_freq, int length, double code);

int main(){
    char* message = "Vacances";
    int length = strlen(message);
    char* sansDoublons = sansDoublon(message);
    
    TableauF tab_freq;
    initTabFreq(message, sansDoublons, &tab_freq);
    etablirFrequences(message, sansDoublons, &tab_freq);
    afficherTabFreq(&tab_freq, message);
    double number = floatEncoder(&tab_freq, message);
    printf("code obtenu : %.12f\n", number);
    char* decoded = decoder(&tab_freq, strlen(message), number);
    printf("message retrouver : %s", decoded);

    free(sansDoublons);
    free(decoded);
    free(tab_freq.frequences);
}


/*Phases d'initialisations des structs fréquences et tableau de fréquences*/

void initFreq(char* message, Frequence* freq, char lettre, float index){
    freq->occurrence = occurencesLettre(lettre, message);
    freq->begin = index;
    freq->end = index+((1.0f/strlen(message))*freq->occurrence);
    freq->lettre = lettre;
}
void initTabFreq(char* message, char* sansDoublons, TableauF* tab_freq){
    int length = strlen(sansDoublons);
    int messageLength = strlen(message);
    tab_freq->length=length;
    tab_freq->frequences = malloc(tab_freq->length*sizeof(Frequence));
}


/*Exécution des calculs de fréquences*/

void etablirFrequences(char* message, char* sansDoublons, TableauF* tab_freq){
    float index = 0;
    for(int i=0; i<strlen(sansDoublons); i++){
        initFreq(message, &(tab_freq->frequences[i]), sansDoublons[i], index);
        index = tab_freq->frequences[i].end;
    }
}

Frequence getFrequence(TableauF* tab_freq, char lettre){
    for(int i=0; i<tab_freq->length; i++){
        if(tab_freq->frequences[i].lettre==lettre){
            return tab_freq->frequences[i];
        }
    }
    printf("erreur getFrequence\n");
    Frequence freq;
    return freq;
}

double floatEncoder(TableauF* tab_freq, char* message){

    double begin = 0.0;
    double end = 1.0f;

    for(int i=0; i<strlen(message); i++){
        double ecart = end-begin;
        Frequence freqi = getFrequence(tab_freq, message[i]);
        double begincp = begin;
        begin = begin + ecart * freqi.begin;
        end = begincp + ecart * freqi.end;
    }

    return (begin+end)/2; //renvoyer une moyenne marge pcq ça fait des erreurs de calcul pour décoder
}

char* decoder(TableauF* tab_freq, int length, double code){
    char* message = malloc(sizeof(char)*(length+1));
    double codeCp = code;
    for(int i=0; i<length; i++){
        Frequence currentFreq;
        for(int j=0; j<tab_freq->length; j++){
            if((codeCp >= tab_freq->frequences[j].begin) && (codeCp < tab_freq->frequences[j].end)){
                currentFreq = tab_freq->frequences[j];

                break;
            }
        }
        message[i]=currentFreq.lettre;
        codeCp = (codeCp-currentFreq.begin)/(currentFreq.end-currentFreq.begin);
    }

    message[length]='\0';
    return message;
}

/*fonctions utiles*/

int occurencesLettre(char lettre, char* message){
    int compteur=0;
    for(int i=0; i<strlen(message); i++){
        if(message[i]==lettre){
            compteur++;
        }
    }
    return compteur;
}

char* sansDoublon(char* message){
    char* sansDoublons = malloc(strlen(message)*sizeof(char));
    int nbe = 0;
    for(int i=0; i<strlen(message); i++){
        int compteur = 0;
        if(strlen(sansDoublons)>0){
            for(int j=0; j<nbe; j++){
                if(message[i]==sansDoublons[j]){
                    compteur++;
                }
            }
        }
        if(compteur==0){
            sansDoublons[nbe]=message[i];
            nbe++;
        }
    }
    return sansDoublons;
}

void afficherTabFreq(TableauF* tab_freq, char* message){
    printf("Tableau des frequences : \n");
    for(int i=0; i<tab_freq->length; i++){
        printf("%c : , ", tab_freq->frequences[i].lettre);
        printf("frequence : %d/%d, ", tab_freq->frequences[i].occurrence, strlen(message));
        printf("interval : [%f, %f[ ", tab_freq->frequences[i].begin, tab_freq->frequences[i].end);
        printf("\n");
    }
}