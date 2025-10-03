#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>


typedef struct grafo{
    int numno;
    bool **arestas;
} grafo;

grafo *criar_grafo(int numnos){
    grafo *g = malloc(sizeof(*g));
    if(g == NULL){
        return NULL;
    }

    g->numno = numnos;

    g->arestas = calloc(sizeof(bool*), g->numno);
    if(g->arestas == NULL){
        free(g);
        return NULL;
    }

    for(int i=0; i < g->numno; i++){
        g->arestas[i] = calloc(sizeof(bool),g->numno);
        if(g->arestas[i] == NULL){
            destruir_grafo(g);
            return NULL;
        }
    }

    return g;
}

void destruir_grafo(grafo* g){
    if(g->arestas == NULL){
        return;
    }

    for (int i=0; i < g->numno; i++){
        if(g->arestas[i] != NULL){
            free(g->arestas[i]);
        }
    }

    free(g->arestas);
    free(g);
}

void printar_grafo(grafo *g){
    printf("grafo \n");

    for (int de=0; de < g->numno; de++){
        for(int para=0; para < g->numno; para++){
            if(g->arestas[de][para]){
                printf("%c -> %c\n", de, para);
            }
        }
    }
    printf("\n");
}

bool tem_aresta(grafo *g, unsigned int de_no, unsigned int para_no){
    assert(g!=NULL);
    assert(de_no < g->numno);
    assert(para_no < g->numno);

    return g->arestas[de_no][para_no];
}

bool adicionar_aresta(grafo *g, unsigned int de_no, unsigned int para_no){
    assert(g!=NULL);
    assert(de_no < g->numno);
    assert(para_no < g->numno);

    if(tem_aresta(g, de_no, para_no)){
        return false;
    }

    g->arestas[de_no][para_no] = true;
    g->arestas[para_no][de_no] = true;
    return true;
}

int buscaProfundidade(grafo *graph, int ini, int fim, int *visit, int *caminho, int cont){
    int veri[90] = {0};;

    for(int i=ini; i < graph->numno; i++){
        //verifica se no atual ja foi visitado
        if(visit[i] != 1){
            //marca no atual como visitado
            visit[i]=1;
            for(int j=65; j < graph->numno; j++){
                //verifica no vizinhos
                if(graph->arestas[i][j]){
                    //verifica se foi visitado
                    if(visit[j]!=1){
                        // se n foi, adiciona a uma fila para ser visitado
                        veri[j]=1;
                    }
                    //verifica se é resultado
                    if(j==fim){
                        //se sim, marca o caminho
                        caminho[cont+1]=j;
                        caminho[cont]=i;
                        return 1;
                    }
                }
            }
        }

        //verifica proximos nos a serem visitados
        for(int k=65; k < graph->numno; k++){
            if(veri[k]==1){
                veri[k]=0;
                if(buscaProfundidade(graph, k,fim, visit, caminho, cont+1)){
                    caminho[cont]=ini;
                    return 1;
                }
            }else if(k == graph->numno-1){
                return 0;
            }
        }
    }

    return 0;
}

int buscaProfundidade_prep(grafo *graph, int ini, int fim){
    int visitado[90] = {0}, caminho[18] = {0}, cont=0;

     buscaProfundidade(graph,ini,fim,visitado,caminho,cont);

     printf("o caminho ate a saida do labilinto e: \n");

     for(int i=0; i < graph->numno; i++){
        if(caminho[i] >=65 && caminho[i] <=89){
            printf("%c  ", caminho[i]);
        }
     }
}

int main()
{
    grafo *g1 = criar_grafo(90);


    /*codigo ansi usado para representar as letras
    A=65 , B=66, C=67, etc.*/

    adicionar_aresta(g1, 65, 66);
    adicionar_aresta(g1, 66, 67);
    adicionar_aresta(g1, 66, 70);
    adicionar_aresta(g1, 70, 71);
    adicionar_aresta(g1, 71, 72);
    adicionar_aresta(g1, 72, 68);
    adicionar_aresta(g1, 71, 76);
    adicionar_aresta(g1, 77, 81);
    adicionar_aresta(g1, 80, 83);
    adicionar_aresta(g1, 80, 79);
    adicionar_aresta(g1, 79, 82);
    adicionar_aresta(g1, 79, 74);
    adicionar_aresta(g1, 74, 73);
    adicionar_aresta(g1, 73, 78);
    adicionar_aresta(g1, 73, 69);
    adicionar_aresta(g1, 69, 65);
    adicionar_aresta(g1, 76, 77);
    adicionar_aresta(g1, 80, 81);

    buscaProfundidade_prep(g1, 65, 83);

    destruir_grafo(g1);

}
