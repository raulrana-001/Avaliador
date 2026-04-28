#define MAX 100

/* 
 --------------------------------------------------------------------------------------
 "enum é uma estrutura que cria uma lista constante em c"
 tokenType - nome do tipo de enumeração;
 NUMERO, PARENTESES, OPERADOR - costantes que pertencem a esse tipo de enumeração.
 -------------------------------------------------------------------------------------
 "Tokens é a divisão por parte de uma string que podem ser processados individualmente"
 --------------------------------------------------------------------------------------
 Obs: o código abaixo mostra a utilização de tokens e enum em simultaneo.
 --------------------------------------------------------------------------------------
*/

enum tokenType{ 
  NUMERO,
  PARENTESES,
  OPERADOR,
  NONE
};

typedef struct {
  char value;
  enum tokenType type;
  int peso;
}Token;
