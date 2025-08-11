#include <stdio.h>
#include <stdlib.h>

#define BOLD_ON   "\x1b[1m"
#define BOLD_OFF  "\x1b[0m"

void limpa_tela();
void imprime(int m[9][9], int fixo[9][9]);
int verifica_resultado (int m[9][9], int fixo[9][9]);
int verifica_problema (int m[9][9], int fixo[9][9]);
int verifica_valores (int m[9][9], int fixo[9][9]);
int atribui_entrada(char linha, int coluna, int valor, int mat[9][9], int fixo[9][9]);

int main()
{
  // uma solução válida
  /*
  int mat[9][9] = {
    {2, 1, 9, 5, 4, 3, 6, 7, 8},
    {5, 4, 3, 8, 7, 6, 9, 1, 2},
    {8, 7, 6, 2, 1, 9, 3, 4, 5},
    {4, 3, 2, 7, 6, 5, 8, 9, 1},
    {7, 6, 5, 1, 9, 8, 2, 3, 4},
    {1, 9, 8, 4, 3, 2, 5, 6, 7},
    {3, 2, 1, 6, 5, 4, 7, 8, 9},
    {6, 5, 4, 9, 8, 7, 1, 2, 3},
    {9, 8, 7, 3, 2, 1, 4, 5, 6}
  };
  int fixo[9][9] = {
    {0, 1, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 0, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 0}
  };
  */
  //Um problema extraído da internet
  int mat[9][9] = {
    {0, 0, 9, 0, 4, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 5, 3, 1, 0},
    {0, 6, 1, 0, 0, 8, 0, 5, 4},
    {0, 0, 5, 4, 0, 0, 2, 0, 3},
    {0, 1, 0, 0, 0, 7, 0, 0, 8},
    {0, 8, 0, 0, 0, 0, 7, 6, 0},
    {3, 0, 6, 0, 1, 9, 4, 0, 0},
    {7, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 4, 0, 5, 0, 6, 2, 7}
  };
  int fixo[9][9] = {
    {0, 0, 1, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 1, 1, 0},
    {0, 1, 1, 0, 0, 1, 0, 1, 1},
    {0, 0, 1, 1, 0, 0, 1, 0, 1},
    {0, 1, 0, 0, 0, 1, 0, 0, 1},
    {0, 1, 0, 0, 0, 0, 1, 1, 0},
    {1, 0, 1, 0, 1, 1, 1, 0, 0},
    {1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 0, 1, 0, 1, 1, 1}
  };
  char linha;
  int coluna;
  int valor;
  while (1) {
    limpa_tela();
    imprime(mat,fixo);
    if (verifica_resultado(mat, fixo) == 1) {
      printf ("Parabéns! Você resolveu o quebra-cabeça.\n");
      exit(0);
    }
    do {
      printf ("Digite a coordenada e o valor (1-9) separados por espaço\n");
      scanf (" %c %d %d", &linha, &coluna, &valor);
    } while (atribui_entrada(linha, coluna, valor, mat, fixo) == 0);
  }
  
}

int atribui_entrada(char linha, int coluna, int valor, int mat[9][9], int fixo[9][9]) {
  int l;
  if ('a' <= linha && linha <= 'i')
    linha -= 32;
  if (!('A' <= linha && linha <= 'I')) {
    printf ("Coordenada da linha é inválida. Tente valores entre A e I\n");
    return 0;
  }
  if (!(0 <= coluna && coluna <= 8)) {
    printf ("Coordenada da coluna é inválida. Tente valores entre 0 e 8\n");
    return 0;
  }
  if (!(1 <= valor && valor <= 9)) {
    printf ("Valor atribuído é inválido. Tenta valores entre 1 e 9\n");
    return 0;
  }
  l = linha - 65;
  if (fixo[l][coluna] == 1) {
    printf ("Você tentou atribuir um valor numa posição fixa (em negrito).\n");
    printf ("Escolha uma posição vazia ou que não esteja em negrito.\n");
    return 0;
  }
  mat[l][coluna] = valor;
  return 1;
}

int verifica_valores (int m[9][9], int fixo[9][9]) {
  int i, j;
  for (i = 0; i < 9; i++)
    for (j = 0; j < 9; j++) {
      if (m[i][j] < 0 || m[i][j] > 9)
        return 0;
      if (fixo[i][j] != 0 && fixo[i][j] != 1)
        return 0;
    }
  return 1;
} 

int verifica_problema (int m[9][9], int fixo[9][9]) {
  if (verifica_valores(m, fixo) == 0)
    return 0;
  int i, j, k, l, g;
  for (i = 0; i < 9; i++) {
    int cont[11] = {0,0,0,0,0,0,0,0,0,0,0};
    for (j = 0; j < 9; j++)
      cont[m[i][j]]++;
    for (k = 1; k < 10; k++)
      if (cont[k] > 1)
        return 0;
  }
  for (j = 0; j < 9; j++) {
    int cont[11] = {0,0,0,0,0,0,0,0,0,0,0};
    for (i = 0; i < 9; i++)
      cont[m[i][j]]++;
    for (k = 1; k < 10; k++)
      if (cont[k] > 1)
        return 0;
  }
  for (int k=0; k<3; k++)
    for (int l=0; l<3; l++)
    {
      int cont[11] = {0,0,0,0,0,0,0,0,0,0,0};
      for (int i=(k*3); i<(k*3)+3; i++)
        for (int j=(l*3); j<(l*3)+3; j++)
          cont[m[i][j]]++;
      for (g = 1; g < 10; g++)
        if (cont[g] > 1)
          return 0;
    }
  return 1;
}

int verifica_resultado (int m[9][9], int fixo[9][9])
{
  if (verifica_problema(m,fixo) == 0)
    return 0;
  int soma = 1 + 2 + 3 + 4 + 5 + 6 + 7 + 8 + 9;
  for (int i=0; i<9; i++)
  {
    int total = 0;
    for (int j=0; j<9; j++)
      total += m[i][j];
    if (soma != total)
      return 0;
  }
  for (int j=0; j<9; j++)
  {
    int total = 0;
    for (int i=0; i<9; i++)
      total += m[i][j];
    if (soma != total)
      return 0;
  }
  for (int k=0; k<3; k++)
    for (int l=0; l<3; l++)
    {
      int total = 0;
      for (int i=(k*3); i<(k*3)+3; i++)
        for (int j=(l*3); j<(l*3)+3; j++)
          total += m[i][j];
      if (soma != total)
        return 0;
    }
  return 1;
}

void imprime(int m[9][9], int fixo[9][9])
{
  char linha = 'A';
  printf ("      0  1  2    3  4  5    6  7  8  \n");
  for (int i=0; i<9; i++)
  {
    if (i == 0 || i == 3 || i == 6)
      printf ("   ----------------------------------\n");
    printf ("%c ", linha);
    linha++;
    for (int j=0; j<9; j++)
    {
      if (j == 0 || j == 3 || j == 6)
        printf (" | ");
      if (j == 1 || j == 2 || j == 4 || j == 5 || j == 7 || j == 8) 
        printf (" ");
      if (fixo[i][j] == 1) {
        printf("%s", BOLD_ON);
      }
      if (m[i][j] != 0)
        printf("%2d", m[i][j]);
      else
        printf("  ");
      if (fixo[i][j] == 1) {
        printf("%s", BOLD_OFF);
      }  
      if (j == 8)
        printf (" |");
    }
    printf ("\n");
  }
  printf (" ----------------------------------\n");  
}

void limpa_tela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
