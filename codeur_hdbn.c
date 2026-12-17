#include <stdlib.h>
#include <stdio.h>

// struct encodeur{
//     int zero_count;
//     int last_polarity;
//     int pulse_count;
// }
// struct decodeur{
//     int last_polarity;
//     int zero_count;
// }

int* alternerSignes(int* messageCode, int length);
void afficherCode(int* messageCode, int length);
int* encoder(int* codeAlterne, int length, int n);
int* decoder(int* messageEncode, int length, int n);

int main(){
    /*CODEUR HDBn, n=3*/
    int n = 3;
    int messageCode[] = {1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0};
    int length = sizeof(messageCode)/sizeof(messageCode[0]);
    afficherCode(messageCode, length);

    int* codeAlterne = alternerSignes(messageCode, length);
    // afficherCode(codeAlterne, length);

    int* encode = encoder(codeAlterne, length, n);
    // afficherCode(encode, length);

    int* decode = decoder(encode, length, n);
    afficherCode(decode, length);

    free(codeAlterne);
    free(encode);
    free(decode);
}

/*Alternateur de signe AMI*/
int* alternerSignes(int* messageCode, int length){
    int* codeAlterne = malloc(length*sizeof(int));
    
    int signe = 1;
    
    for(int i = 0; i<length; i++){
        if(messageCode[i]==1){
            codeAlterne[i]=messageCode[i]*signe;
            signe*=-1;
        }
        else{
            codeAlterne[i]=0;
        }
    }

    return codeAlterne;
}

/*Codeur HDBn*/
int* encoder(int* codeAlterne, int length, int n){
    int* messageEncode = malloc(length*sizeof(int));

    int zero_count = 0;
    int pulse_count = 0;
    int polarite = 0;

    for(int i=0; i<length; i++){
        messageEncode[i]=codeAlterne[i];
    }

    /*parcours niveau opérations*/
    for(int i=0; i<length; i++){

        if(codeAlterne[i]==0){
            zero_count++;

            if(zero_count==(n+1)){
                
                if(pulse_count%2==0){
                    polarite*=-1;
                    messageEncode[i]=polarite;
                    messageEncode[i-n]=polarite;
                }
                else{
                    messageEncode[i]=polarite;
                }

                zero_count=0;
                pulse_count=0;
            }
        }
        else{
            zero_count=0;
            polarite=codeAlterne[i];
            pulse_count++;
        }
    }

    return messageEncode;
}

/*Décodeur HDBn*/
int* decoder(int* messageEncode, int length, int n){
    int* messageCode = malloc(sizeof(int)*length);
    int last_polarity = 0;

    for(int i=0; i<length; i++){
        if(messageEncode[i]==1 || messageEncode[i]==-1){
            messageCode[i]=1;
        }
        else{
            messageCode[i]=0;
        } 
    }

    for(int i=0; i<length; i++){
        if(messageEncode[i]!=0){
            if(messageEncode[i]==last_polarity){
                messageCode[i]=0;

                if(i>n-1){
                    if(messageEncode[i-n]==last_polarity){
                        messageCode[i]=0;
                    }
                }
            }
            else{
                last_polarity=messageEncode[i];
            }
        }
    }   

    return messageCode;
}

void afficherCode(int* messageCode, int length){
    printf("\n");
    for(int i=0; i<length; i++){
        printf(" %d", messageCode[i]);
    }
    printf("\n");
}
