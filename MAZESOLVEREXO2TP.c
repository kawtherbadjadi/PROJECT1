#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<time.h>

//TASK1-LA PARTIE RECURSIVE :
int **maze;
int n,m; 
int SLigne=-1, ELigne=-1, SColonne, EColonne;
int trace=0, show=0;
void display();
void montrer(char message[], int L, int C){
    if(trace){
        printf("%s (%d,%d)\n", message,L,C);
        if(show){display(); printf("\n");}
    }
}
int SolveREC(int Ligne, int Colonne){
    if(Ligne<0 || Ligne>=n || Colonne<0 || Colonne>=m){
        return 0;
    }
    if(maze[Ligne][Colonne]!=0){
        return 0;
    }
    maze[Ligne][Colonne]=2;
    montrer("ALLER A", Ligne, Colonne);
    if(Ligne==ELigne && Colonne==EColonne){
        return 1;// stops searching
    }
    if(SolveREC(Ligne-1,Colonne)){return 1;}
    if(SolveREC(Ligne+1,Colonne)){return 1;}
    if(SolveREC(Ligne,Colonne-1)){return 1;} 
    if(SolveREC(Ligne,Colonne+1)){return 1;}
    montrer("RETOUR DEPUIS",Ligne,Colonne);
    maze[Ligne][Colonne]=9;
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

int **Depl;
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
    montrer("ALLER A",SLigne,SColonne);
    while(!isEmpty(&S) && !FOUND){
        cur=top(&S); Ligne=cur/m; Colonne=cur%m;
        if(Ligne==ELigne && Colonne==EColonne){
            FOUND = true;
        }
        else if(Depl[Ligne][Colonne]<4){
            D=Depl[Ligne][Colonne];
            Depl[Ligne][Colonne]++;
            newLigne=Ligne+DeplLigne[D];
            newColonne=Colonne+DeplColonne[D];
            if(newLigne>=0 && newLigne<n && newColonne>=0 && newColonne<m && maze[newLigne][newColonne]==0){
                maze[newLigne][newColonne]=2;
                montrer("ALLER A",newLigne,newColonne);
                push(&S,newLigne*m+newColonne);
            }
        }
        else{
            montrer("RETOUR DEPUIS",Ligne,Colonne);
            maze[Ligne][Colonne]=9;
            pop(&S);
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
            else if(maze[i][j]==2){printf("*");}
            else if(maze[i][j]==1){printf("1");}
            else{printf("0");}
        }printf("\n");
    }
}



int lireDimen(char message[]){
    int val, result, c;
    do{
        printf("%s",message);
        result=scanf("%d",&val);
        if(result!=1){
            printf("INVALIDE INPUT! TRY AGAIN\n");
            if(result==EOF){ exit(0); }
            while((c=getchar())!= '\n' && c!=EOF);
            val=0;
        }
        else if(val<=0){
            printf("ENTREZ UN NOMBRE POSITIVE , TRY AGAIN.\n");
        }
    }while(val<=0);
    return val;
}
void reset(){
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(maze[i][j]!=1){maze[i][j]=0;}
            Depl[i][j]=0;
        }
    }
}
void comparer(){
    int R=100000;
    int sn=n, sm=m, sl=SLigne, sc=SColonne, el=ELigne, ec=EColonne;
    int **smaze=maze, **sDepl=Depl;
    printf("n  RECURSIVE (s)  ITERATIVE (s)\n");
    for(int k=3;k<=11;k++){
        n=k;m=k;SLigne=0;SColonne=0;ELigne=k-1;EColonne=k-1;
        maze=malloc(k*sizeof(int*));
        Depl=malloc(k*sizeof(int*));
        for(int i=0;i<k;i++){
            maze[i]=malloc(k*sizeof(int));
            Depl[i]=malloc(k*sizeof(int));
            for(int j=0;j<k;j++){
                maze[i][j]=0;  Depl[i][j]=0;}
        }
     double T[2];
     for(int methode=0;methode<2;methode++){
        clock_t debut=clock();
        for(int r=0;r<R;r++){
            reset();
            if(methode==0){SolveREC(SLigne,SColonne);}
            else{SolveITR();}
            if(r%1000==0 && (double)(clock()-debut)/CLOCKS_PER_SEC>600){
                printf("TEMPS D'EXECUTION A DEPASSER 10 MINUTES. PROCESSUS TERMINER .\n"); exit(0);
            }
        }
        T[methode]=(double)(clock()-debut)/CLOCKS_PER_SEC/R;
    }
        printf("%2d   %.9f   %.9f\n", k,T[0],T[1]);
        for(int i=0;i<k;i++){
            free(maze[i]); free(Depl[i]);
        }
        free(maze); free(Depl);
    }
    n=sn; m=sm; SLigne=sl; SColonne=sc; ELigne=el; EColonne=ec; maze=smaze; Depl=sDepl;
}    
int main(){    
    int choix, i, j;
    char ch;
    clock_t start, end;
    double time_taken;
    //LES DEMONTIONS DE LA MATRICE 
    n= lireDimen("DONNER LE NOMBRE DES LIGNE :\n");
    m=lireDimen("DONNER LE NOMBRE DES COLONNES :\n");
    //ALLOCATION DYNAMIQUE
    maze = malloc(n*sizeof(int*));
    Depl = malloc(n*sizeof(int*));
    for(i=0; i<n; i++){
        maze[i]=malloc(m*sizeof(int));
        Depl[i]=malloc(m*sizeof(int));
    }
    //REMPLIR LA MATRICE 
    printf("THE MAZE:(S=start, E=exit, 0=empty, 1=wall)");
    for(i=0; i<n; i++){
       for(j=0; j<m;  j++){
       do{ scanf("  %c",&ch);
           if(ch!='S' && ch!='E' && ch!='0' && ch!='1'){printf("INVALIDE INPUT! TRY AGAIN\n");}
        }while(ch!='S' && ch!='E' && ch!='0' && ch!='1');

        if(ch=='S'){SLigne=i;SColonne=j;maze[i][j]=0;}
        else if(ch=='E'){ELigne=i;EColonne=j;maze[i][j]=0;}
        else if(ch=='1'){maze[i][j]=1;}
             else{maze[i][j]=0;}
        }
    } 
    if(SLigne<0 || ELigne<0){
        printf("IL FAUT UN S OU UN E !\n"); return 0;
    }
    printf("**** THE MAZE ****\n");
    display();
    //LA METHODE 
    do{
     printf("CHOISIR T'AS METHODE D'EXECUTION :\n");
     printf("1-LA PARTIE RECURSIVE \n");
     printf("2-LA PARTIE ITERATIVE \n");
     printf("3-COMPARAISON DE TEMPS \n");
     printf("0 - QUITTER\n");
     scanf("%d", &choix);
     //EXECUTER LA METHODE 
     if(choix==1 || choix==2){reset();
        printf("AFFICHER APRES CHAQUE DEPLACEMENT ?(1=oui, 0=non)\n");
        scanf("%d", &show); trace=1;}
    else{trace=0;}    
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
          printf("EXECUTION TIME: %.9f seconds\n", time_taken);
         display();
        }
        else if(choix==3){comparer();}
        else if(choix !=0){
        printf("VOTRE  CHOIX INVALIDE !\n");
        }
    }while(choix!=0);
    return 0;
}