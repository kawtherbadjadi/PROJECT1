#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<time.h>

//TASK1-LA PARTIE RECURSIVE :
int **maze;
int n,m; 
int SLigne, ELigne, SColonne, EColonne;

int SolveREC(int Ligne, int Colonne){
    if(Ligne<0 || Ligne>=n || Colonne<0 || Colonne>=m){
        return 0;
    }
    if(maze[Ligne][Colonne]!=0){
        return 0;
    }
    maze[Ligne][Colonne]=2;
    if(Ligne==ELigne && Colonne==EColonne){
        return 1;// stops searching
    }
    if(SolveREC(Ligne-1,Colonne)){return 1;}
    if(SolveREC(Ligne+1,Colonne)){return 1;}
    if(SolveREC(Ligne,Colonne-1)){return 1;} 
    if(SolveREC(Ligne,Colonne+1)){return 1;}
    maze[Ligne][Colonne]=9; 
    printf("get back!");
    return 0;
}


//TASK2-LA PARTIE ITERATIVE :
typedef struct Cell{
    int DATA;
    struct Cell*next;
}Cell;
typedef struct{Cell*top;}Stack;

void initStack(Stack*S){S->top=NULL;}

bool isEmpty(Stack*S){
    if(S->top==NULL){
        return true;
    }
    else{return false;}
}
void push(Stack*S, int VAL){
    Cell*newcell = malloc(sizeof(Cell));
    if(newcell==NULL){
        printf("ERREUR D'ALLOCATION !"); exit(0);
    }
    newcell->DATA = VAL;
    newcell->next = S->top;
    S->top = newcell;
}
int pop(Stack*S){
    if(isEmpty(S)){
        printf(" la pile est vide !");
        return -1;
    }
    Cell*temp = S->top;
    int VAL = S->top->DATA;
    S->top = S->top->next;
    free(temp);
    return(VAL);
}
int top(Stack*S){
    if(isEmpty(S)){
        printf(" la pile est vide !");
        return -1;
    }
    return S->top->DATA;
}

int **maze;
int **Depl;
int n, m;
int SLigne, ELigne, SColonne, EColonne;
int DeplLigne[4]={-1, 1, 0, 0};
int DeplColonne[4]={0, 0, -1, 1};

bool SolveITR(){
    Stack S;
    initStack(&S);
    int cur, Ligne, Colonne, newLigne, newColonne,D;
    bool FOUND = false;
    if(maze[SLigne][SColonne]!=0){return false;}
    maze[SLigne][SColonne]=2;
    push(&S,SLigne*m+SColonne);
    while(!isEmpty(&S) && !FOUND){
        cur=top(&S); Ligne=cur/m; Colonne=cur%m;
        if(Ligne==ELigne && Colonne==EColonne){
            printf("EXIT FOUND!\n"); FOUND=true;
        }
        else if(Depl[Ligne][Colonne]<4){
            D=Depl[Ligne][Colonne];
            Depl[Ligne][Colonne]++;
            newLigne=Ligne+DeplLigne[D];
            newColonne=Colonne+DeplColonne[D];
            if(newLigne>=0 && newLigne<n && newColonne>=0 && newColonne<m && maze[newLigne][newColonne]==0){
                maze[newLigne][newColonne]=2;
                push(&S,newLigne*m+newColonne);
            }
        }
        else{
            maze[Ligne][Colonne]=9;
            pop(&S);
            printf("get back!\n");
        }
    }
    while(!isEmpty(&S)){pop(&S);}
    return FOUND;
}


//TASK3-Display path
void display(){
    int i, j;
    for(i=0; i<n; i++){
        for(j=0; j<m; j++){
            if(i==SLigne && j==SColonne){printf("S");}
            else if(i==ELigne && j==EColonne){printf("E");}
            else if(maze[i][j]==2){printf("|");}
            else if(maze[i][j]==1){printf(">");}
            else{printf("O");}
        }printf("\n");
    }
}

int **maze;
int n,m;
int SLigne,SColonne,ELigne,EColonne;
int **Depl;

int main(){    
    int choix, i, j;
    char ch;
    clock_t start, end;
    double time_taken;
    //LES DEMONTIONS DE LA MATRICE 
    do{
        printf("DONNEZ LE NBR DE LIGNE :\n");
        scanf("%d", &n);
        printf("DONNEZ LE NBR DE COLONNE :\n");
        scanf("%d", &m);
    }while(n<=0 || m<=0);
    //ALLOCATION DYNAMIQUE
    maze = malloc(n*sizeof(int*));
    Depl = malloc(n*sizeof(int*));
    for(i=0; i<n; i++){
        maze[i]=malloc(m*sizeof(int));
        Depl[i]=malloc(m*sizeof(int));
    }
    //REMPLIR LA MATRICE 
    printf("THE MAZE:(S=start, E=exit, 0=empty, 1=wall)\n");
    for(i=0; i<n; i++){
       for(j=0; j<m;  j++){
        scanf("  %c",&ch);
        if(ch=='S'){SLigne=i;SColonne=j;maze[i][j]=0;}
        else if(ch=='E'){ELigne=i;EColonne=j;maze[i][j]=0;}
        else if(ch=='1'){maze[i][j]=1;}
             else{maze[i][j]=0;}
        }
    } 
    printf("**** THE MAZE ****\n");
    display();
    //LA METHODE 
    printf("CHOISIR T'AS METHODE D'EXECUTION :\n");
    printf("1-LA PARTIE RECURSIVE \n");
    printf("2-LA PARTIE ITERATIVE \n");
    scanf("%d", &choix);
    //EXECUTER LA METHODE 
    if(choix==1){ start = clock();
        int TIME = SolveREC(SLigne,SColonne); end = clock();
        if(TIME){
            printf("PATH FOUND \n");}
         else{printf("PATH NOT FOUND !\n");}
        time_taken = (double)(end-start)/CLOCKS_PER_SEC;
        printf("EXECUTION TIME: %f seconds\n", time_taken);
        display();
    }
    else if(choix==2){ start = clock();
        int TIME = SolveITR(); end = clock();
        if(TIME){
            printf("PATH FOUND \n");}
        else{printf("PATH NOT FOUND !\n");}
        time_taken = (double)(end-start)/CLOCKS_PER_SEC;
        printf("EXECUTION TIME: %f seconds\n", time_taken);
        display();
    }
    else{
        printf("VOTRE  CHOIX INVALIDE !\n");
    }
    return 0;
}