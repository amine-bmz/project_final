#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX 2000
#define MAXMOTS 200

void search_ex(char mots[][50], int rept[], int longe[], int pos[][100], int npos[], int n)
{
    char search[100];
    printf("put the word you want to search for :\n");
    fgets(search , sizeof(search) , stdin);
    search[strcspn(search , "\n")] = '\0';
 
    for(int i = 0; search[i]; i++) search[i] = tolower(search[i]); // minuscule
    
    int found = 0;
    for(int i = 0; i < n; i++)
    {
        if(strcmp(mots[i], search) == 0)
        {
            printf("%s : %d occurrence(s) , %d length \t", mots[i], rept[i], longe[i]);
            printf("positions [");
            for(int j = 0; j < npos[i]; j++)
                printf("%d ", pos[i][j]);
            printf("]\n");
            found = 1;
            
        }
    }
    if(found==0)
        printf("'%s' n'a pas ete trouve\n", search);
}

int main()
{
    char texte[MAX], mot[50];
    char mots[MAXMOTS][50];
    int rept[MAXMOTS];
    int longe[MAXMOTS];
    int pos[MAXMOTS][100];
    int npos[MAXMOTS];
    int n = 0;

    char resultat[2001];
    int choix;
    int j = 0;
    do
    {
        printf("Saisir un texte :\n");
        fgets(texte, MAX, stdin);
        printf("\n============*( MENU )*============\n");
        printf("1. Saisir un texte et analyser\n");
        printf("2. Afficher dictionnaire\n");
        printf("3. Rechercher un mot exact\n");
        printf("4. Rechercher un mot partiel\n");
        printf("5. Quitter\n");
        printf("Choix: ");
        scanf("%d", &choix);
        getchar();

        //.1
        if (choix == 1)
        {
            int i = 0;
            int j = 0;
            while (texte[i] != '\0')
            {
                if ((texte[i] >= 'A' && texte[i] <= 'Z') ||
                    (texte[i] >= 'a' && texte[i] <= 'z') ||
                    (texte[i] >= '0' && texte[i] <= '9') ||
                    texte[i] == ' ')
                {
                    if (texte[i] >= 'A' && texte[i] <= 'Z')
                    {
                        texte[i] += 32;
                    }
                    resultat[j] = texte[i];
                    j++;
                }
                i++;
            }
            resultat[j] = '\0';
            printf("le texte nettoyee : %s\n", resultat);
        }

        //.2
        else if (choix == 2)
        {
            for (int i = 0; texte[i] != '\0'; i++)
                texte[i] = tolower(texte[i]);
            int k = 0, posMot = 1;
            for (int i = 0; texte[i]; i++)
            {
                if (texte[i] != ' ' && texte[i] != '\0' && texte[i] != '\n')
                {
                    mot[k++] = texte[i];
                }
                else if (k > 0)
                {
                    mot[k] = '\0';
                    int ex = 0;

                    for (int j = 0; j < n; j++)
                    {
                        if (strcmp(mot, mots[j]) == 0)
                        {
                            rept[j]++;
                            pos[j][npos[j]++] = posMot;
                            ex = 1;
                            break;
                        }
                    }
                    if (!ex)
                    {
                        strcpy(mots[n], mot);
                        rept[n] = 1;
                        longe[n] = strlen(mot);
                        pos[n][0] = posMot;
                        npos[n] = 1;
                        n++;
                    }
                    k = 0;
                    posMot++;
                }
            }

            printf("\n=====*( Dictionnaire )*======\n");
            for (int i = 0; i < n; i++)
            {
                printf("%s | rept:%d | longe:%d | pos:", mots[i], rept[i], longe[i]);
                for (int j = 0; j < npos[i]; j++)
                    printf(" %d", pos[i][j]);
                printf("\n");
            }
        }

        //.3
        else if (choix == 3)
        {
            search_ex(mots, rept, longe, pos, npos, n);
        }
        
    } while (choix != 5);

    return 0;
}
