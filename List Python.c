/*atividade L3*/
/*Arquivo: List Python.c
  Autores: Henrique Abreu de Hollanda da Rocha
		   João Gabriel Guedes Vianna
		   Matheus Giampaoli Silva
		   Matheus Gomes Costa Castanho Giacomini
  Data: 06/05/2025
  Descrição: implementar uma versão C de alguns processos do tipo List (Python)
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define ERRO1 "ACESSO INDEVIDO"
#define ERRO2 "LISTA VAZIA"
#define ERRO3 "ERRO SINTAXE"
#define SUCESSO "OK"
#define DP ':'
#define Max 101

typedef char* str;

typedef struct {
 		int tam;
 		unsigned int vetor[Max]; // o 1º item armazenado na posição 0
}Lista;

//interface
Lista* newLista(); 			 //criar uma lista vazia
Lista* construirLista(int); //construir uma lista para teste
void mostrarLista(Lista* ); //mostrar os elementos da lista

Lista* copyLista(Lista*); //devolver uma cópia da lista
int countLista(Lista*, unsigned int); //contar quantos iguais a item dado
void extendLista(Lista*,Lista*); //acrescentar 2ª lista no final da 1ª lista

str indexLista(Lista*,unsigned int, int*); //localizar o item
str maximo(Lista*, unsigned int*); //devolver o maior item da lista
str minimo(Lista*, unsigned int*); //devolver o menor item da lista

str popLista(Lista*,int); //remover o item em local
str removeLista(Lista*,unsigned int); //remover 1ª ocorrência de item

void reverseLista(Lista*); //inverter a ordem dos elementos da lista
void sortLista(Lista*); //ordenar lista em ordem não decrescente

str acessar(Lista*,int,unsigned int*); //devolver item de ordem p
str acessarF(Lista*,Lista*,int, char, int); //devolver lista de p até q-1
str acessarU(Lista*,Lista*,int,char); //devolver lista de p até ultimo
str acessarZ(Lista*,Lista*,char,int); //devolver lista de 0 até n-1

int main()
{
    int p, n, t, itemRemovido, y, in, local, q_f, p_f, p_u, q_z;
    str ac, iL, pL, res_f, res_u, res_z;
    Lista *cL, *copy, *sublista_f, *sublista_u, *sublista_z;
    char ch, c, cha;

    printf("\nDigite o tamanho da lista para construir: ");
    scanf("%d", &t);
    cL = construirLista(t);
    mostrarLista(cL);

    printf("\n\nLISTA A: ");
    mostrarLista(cL);
    copy = copyLista(cL);
    printf("\n");
    printf("LISTA B (Copia de A): ");
    mostrarLista(copy);
    printf("\n\n");

    printf("\nDigite o item que deseja encontrar na Lista: ");
    scanf("%d", &y);
    iL = indexLista(cL, y, &local);
    printf("\n");
    printf("\nItem = %d", y);
    printf("\nPosicao = %d", local);
    printf("\n\n");
    printf(iL);
    printf("\n");

    printf("\nDigite o indice do item que deseja remover da Lista: ");
    scanf("%d", &p);
    pL = popLista(cL, p);
    printf("\n");
    printf(pL);
    printf("\n");
    mostrarLista(cL);

    printf("\n\nDigite o numero do indice que deseja saber o elemento: ");
    scanf("%d", &in);
    ac = acessar(cL, in, &y);

    printf("\n\nIndice = %d", in);
    printf("\nElemento = %d", y);
    printf("\n\n");
    printf(ac);
    printf("\n\n");

    mostrarLista(cL);

	printf("\n\nDigite os indices de inicio e fim (nao incluso) da sublista: ");
	scanf("%d %c%d", &p_f, &cha,  &q_f);
	sublista_f = newLista();
	res_f = acessarF(cL, sublista_f, p_f, cha, q_f);
	printf("\n");
	printf(res_f);
	printf("\n\n");
	mostrarLista(sublista_f);

    printf("\n\nDigite o indice inicial da sublista: ");
    scanf("%d%c", &p_u, &ch);
    sublista_u = newLista(); // Aloca a struct Lista para sublista_u
    res_u = acessarU(cL, sublista_u, p_u, ch);
    printf("\n");
	printf(res_u);
	printf("\n\n");
	mostrarLista(sublista_u);

    printf("\n\nDigite o indice final da sublista (nao incluso): ");
    scanf(" %c%d", &c, &q_z);
    sublista_z = newLista(); // Aloca a struct Lista para sublista_z
    res_z = acessarZ(cL, sublista_z, c, q_z); // Passa o delimitador correto ':'
    printf("\n");
	printf(res_z);
	printf("\n\n");
	mostrarLista(sublista_z);

	return 0;
}

Lista* newLista() // 1 - criar uma lista vazia
{
	Lista *ap;
	ap = malloc(sizeof(Lista));
	ap->tam = 0;
	return ap;
}

Lista* construirLista(int t)	// 2 - construir uma lista para teste
{
	int i = 0;

	Lista* ap = malloc(sizeof(Lista));

	if(t>0 && t<=Max)
	{
		// Inicializa o gerador de nÃºmeros aleatÃ³rios
		srand(time(NULL));

		// Preenchimento aleatÃ³rio
		while(i<t)
		{
			ap->vetor[i] = rand() % 10; // valores de 0 a 10
			i++;
		}

		ap->tam = t;
	}
	else
		ap->tam = 0;

	return ap;
}

void mostrarLista(Lista* ap) // 3 - mostrar os elementos da lista
{
	int k, n;
	n = ap->tam;

	if(n==0)
		printf("\n Lista Vazia \n");
	else
	{
		printf("\n Tamanho da Lista = %d \n",n);

		for(k=0;k<=n-1;k++)
			printf(" %d ", ap->vetor[k]);

		printf("\n");
	}
}

Lista* copyLista(Lista* ap)	// 4 - devolver uma cÃ³pia da lista
{
	int i;
	Lista* nova = NULL;

	if(ap!=NULL)
	{
		nova = malloc(sizeof(Lista));

		if(nova!=NULL)
		{
			nova->tam = ap->tam;

			for(i=0;i<ap->tam;i++)
				nova->vetor[i] = ap->vetor[i];
		}
	}

	return nova;
}

int countLista(Lista* ap, unsigned int y) // 5 - contar quantos iguais ao item dado
{
	int cont;
	int k, n;

	n = ap->tam;
	cont = 0;

	for(k=0;k<=n-1;k++)
	{
		if(ap->vetor[k]==y)
			cont++;
	}

	return cont;
}

void extendLista(Lista*ap, Lista*bp) // 6 - acrescentar 2Âª lista no final da 1Âª lista
{
	int nA, nB;
	int k;

	nA = ap->tam;
	nB = bp->tam;

	for(k=0;k<=nB-1;k++)
		ap->vetor[nA+k]= bp->vetor[k];

	ap->tam = nA + nB;
}

str indexLista(Lista* ap, unsigned int y, int* local)	// 7 - localizar o item
{
	int i;
	char *msg;

	*local = -1;

	if(ap==NULL || ap->tam==0)
		msg = ERRO2; // Lista vazia
	else
	{
		msg = ERRO1;
		for(i=0;i<ap->tam;i++)
		{
			if(ap->vetor[i]==y && *local==-1)
			{
				*local = i;
				msg = SUCESSO; // OK
			}
		}
	}

	return msg;
}

str maximo(Lista*ap, unsigned int* y) // 8 - devolver o maior item da lista
{
	char *msg;
	int k, n;
	unsigned int maior;

	msg = SUCESSO;
	n = ap->tam;

	if(n==0)
	{
		msg = ERRO2;
		*y = 0;
	}
	else
	{
		maior = ap->vetor[0];

		for(k=1;k<=n-1;k++)
		{
			if(ap->vetor[k]>maior)
				maior = ap->vetor[k];
		}

		*y = maior;
	}

	return msg;
}

str minimo(Lista*ap, unsigned int* y) // 9 - devolver o menor item da lista
{
	char *msg;
	int k, n;
	unsigned int menor;

	msg = SUCESSO;
	n = ap->tam;

	if(n==0)
	{
		msg = ERRO2;
		*y = 0;
	}
	else
	{
		menor = ap->vetor[0];

		for(k=1;k<=n-1;k++)
		{
			if(ap->vetor[k]<menor)
				menor = ap->vetor[k];
		}

		*y = menor;
	}

	return msg;
}

str popLista(Lista*ap, int p) // 10 - remover o item em local
{
	char *msg;
	int i, n, j;
	msg = SUCESSO;
	n = ap->tam;

	// Verifica se a lista estÃ¡ vazia
	if(ap->tam==0)
		msg = ERRO2; // Lista vazia
	else if(p>=ap->tam) // Verifica se a posiÃ§Ã£o Ã© invÃ¡lida (fora do intervalo)
		msg = ERRO1; // Acesso indevido
	else if(p<0)
	{
		j = n + p;
		
		if(j<0)
			msg = ERRO1; // Acesso indevido
		else
		{
			p = j;

			// Desloca todos os elementos Ã  frente do item que serÃ¡ removido
			for(i=p+1;i<ap->tam;i++)
				ap->vetor[i-1] = ap->vetor[i];

			ap->tam--; // Diminui o tamanho da lista
		}
	}
	else
	{
		// Desloca todos os elementos Ã  frente do item que serÃ¡ removido
		for(i=p+1;i<ap->tam;i++)
			ap->vetor[i-1] = ap->vetor[i];

		ap->tam--; // Diminui o tamanho da lista
	}

	return msg;
}

str removeLista(Lista*ap, unsigned int y) // 11 - remover 1Âª ocorrÃªncia de item
{
	char *msg;
	int k, n, j;
	msg = SUCESSO;
	n = ap->tam;

	if(n==0)
		msg = ERRO2;
	else
	{
		k = 0;

		while(ap->vetor[k]!=y && k<n-1)
			k++;

		if(ap->vetor[k]==y)
		{
			for(j=k+1;j<=n-1;j++)
				ap->vetor[j-1] = ap->vetor[j];

			ap->tam--;
		}
		else
			msg = ERRO3;
	}

	return msg;
}

void reverseLista(Lista*ap) // 12 - inverter a ordem dos elementos da lista
{
	int k, n, m, n1;
	unsigned int aux;
	n = ap->tam;

	if(n!=0)
	{
		n1 = n-1;
		m = n/2-1;

		for(k=0;k<=m;k++)
		{
			aux = ap->vetor[k];
			ap->vetor[k] = ap->vetor[n1-k];
			ap->vetor[n1-k] = aux;
		}
	}
}

void sortLista(Lista*ap) // 13 - ordenar lista em ordem nÃ£o decrescente
{
	int i, j, fim, n;
	unsigned int aux;
	n = ap->tam; /* n = quantidade de elementos da lista */
	fim = n-2;

	for(i=1;i<n-1;i++) /* n-1 etapas */
	{
		for(j=0;j<=fim;j++) /* comparar/trocar do primeiro ao penultimo */
		{
			if(ap->vetor[j]>ap->vetor[j+1])
			{
				aux = ap->vetor[j];
				ap->vetor[j] = ap->vetor[j+1];
				ap->vetor[j+1] = aux;
			}
		}

		fim = fim -1;
	}
}

str acessar(Lista*ap, int p, unsigned int*y) // 14 - devolver item de ordem p
{
	char *msg;
	int n, j;
	unsigned int acesso;

	msg = SUCESSO;
	n = ap->tam;

	if(n==0)
	{
		msg = ERRO2;
		*y = 0;
	}
	else if(p<0)
	{
		j = n + p; //Ex: p = -2 -> j = -2 + 6 -> j = 4

		if(j<0)
		{
			msg = ERRO1;
			*y = 0;
		}
		else
		{
			p = j;
			acesso = ap->vetor[p];
			*y = acesso;
		}
	}
	else if(p>=0 && p<n)
	{
		acesso = ap->vetor[p];
		*y = acesso;
	}
	else if(p>=n)
	{
		msg = ERRO1;
		*y = 0;
	}

	return msg;
}

str acessarF(Lista* ap, Lista* af, int p, char c, int q) // 15 - devolver lista de p atÃ© q-1
{
    char *msg;
    int i, j, n, x, y, b, a;
    
    n = ap->tam;
    msg = SUCESSO;
    j = 0;
    
    if (c != DP)
	{
        msg = ERRO3;  // Erro de sintaxe, delimitador errado
        af->tam = 0;  // NÃ£o realiza nenhuma cópia
    }

    if (n==0 || p>=n || p==q)
    {
        msg = ERRO2; // Lista vazia
        af->tam = 0;
    }
    else if(p>0 && q>0 && p>q-1)
    {
        msg = ERRO1; // Acesso indevido
        af->tam = 0;
    }
    else if(p>=0 && p<n && q>n)
    {
    	q = n;
    	j = 0;
    	
    	for (i = p; i < q; i++)
		{
			af->vetor[j] = ap->vetor[i];
			j++;
		}

        af->tam = j;
	}
    else if(p<0 && q>=0)
    {
        y = n + p;
		
		if(y>q-1)
		{
			msg = ERRO2; // Lista vazia
			af->tam = 0;
    	}
    	else
    	{
    		p = y;
    		j = 0;
    		
    		if(y<0 && q>=n)
    		{
    			p = 0;
    			q = n;
    		}
			else if(y>=0 && q>=n)
    			q = n;
    		
			for (i = p; i < q; i++)
			{
				af->vetor[j] = ap->vetor[i];
				j++;
			}

        	af->tam = j;
        }
	}
    else if(p>=0 && q<0)
    {
    	x = n + q;
		
		if(x<=p)
    	{
			msg = ERRO2; // Lista vazia
			af->tam = 0;
    	}
    	else
    	{
    		q = x;
    		j = 0;
    			
			for (i = p; i < q; i++)
			{
				af->vetor[j] = ap->vetor[i];
				j++;
			}
			
            af->tam = j;
		}
	}
	else if(p<0 && q<0)
    {
    	a = n + p;
    	b = n + q;
		
		if((a<0 && b<0) || a>=b)
		{
			msg = ERRO2; // Lista vazia
			af->tam = 0;
    	}
    	else
		{
			q = b;
			j = 0;
			
			if(a<0 && b>0)
    			p = 0;
    		else
    			p = a;
    		
			for (i = p; i < q; i++)
			{
				af->vetor[j] = ap->vetor[i];
				j++;				
			}
			
        	af->tam = j;
		}
	}
	else
	{
        for (i = p; i < q; i++)
		{
            af->vetor[j] = ap->vetor[i];
        	j++;    
        }
        
        af->tam = j;
    }	

	return msg;
}

str acessarU(Lista* ap, Lista* af, int p, char ch)  // 16 - devolver lista de p atÃ© o Ãºltimo
{
    char* msg;
    int n, i, k;

    k = 0;

    msg = SUCESSO;
    n = ap->tam;

    if (ch != DP)
	{
        msg = ERRO3;  // Erro de sintaxe, delimitador errado
        af->tam = 0;  // NÃ£o realiza nenhuma cÃ³pia
    }
    else if (n == 0)
	{
        msg = ERRO2;  // Lista vazia
        af->tam = 0;  // NÃ£o realiza nenhuma cÃ³pia
    }
    else if (p<0)
	{
        p = n + p;  // Ex: n=6, p=-2 => p=4 (sexto Ãºltimo elemento)
        
        if(p<0)
        	p = 0;
        	
		for (i = p; i < n; i++) 
		{
           	af->vetor[k] = ap->vetor[i];
           	k++;
        }
            
		af->tam = k;  // Ajusta o tamanho da sublista
	}
    else if (p>=n)
	{
        msg = ERRO2;  // Lista vazia
        af->tam = 0;  // NÃ£o realiza nenhuma cÃ³pia
    }
    else
	{
        // Copia os elementos a partir do Ã­ndice p atÃ© o final
        for (i = p; i < n; i++)
		{
            af->vetor[k] = ap->vetor[i];
            k++;
        }
        
        af->tam = k;  // Ajusta o tamanho da sublista
    }

    return msg;  // Retorna a mensagem
}

str acessarZ(Lista* ap, Lista* af, char ch, int q)	// 17 - devolver lista de 0 atÃ© n-1
{
    char* msg = SUCESSO;
    int n, i;

    msg = SUCESSO;
    n = ap->tam;

	if (ch!=DP)
	{
        msg = ERRO3;  // Erro de sintaxe
        af->tam = 0;
    }
    else if (n==0 || q==0)
	{
    	msg = ERRO2;  // Lista vazia
    	af->tam = 0;
    }
	else if (q<0)
	{
        int j = n + q;  // Ex: n=6, q=-2 => j=4 (atÃ© o sexto Ãºltimo elemento)
        
		if (j<=0)
		{
            msg = ERRO2;  // Lista vazia
            af->tam = 0;
        }
		else
		{
            for (i=0;i<j;i++)
                af->vetor[i] = ap->vetor[i];

            af->tam = j;
        }
    }
	else
	{
		if(q>n)
			q = n;
			
		for (i=0;i<q;i++)
        	af->vetor[i] = ap->vetor[i];

        af->tam = q;
	}

    return msg;
}