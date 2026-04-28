#include "../dstlib_include.h"

// Função para verificar parênteses balanceados
bool parentesesBalanceados(const char *exp) {
    int balance = 0;
    int i ;
    for ( i = 0; exp[i] != '\0' && exp[i] != '\n'; i++) {
        if (exp[i] == '(') {
            balance++;
        } else if (exp[i] == ')') {
            balance--;
            if (balance < 0) {
                return false; // Fecha parêntese sem abrir
            }
        }
    }
    return balance == 0;
}

// Função para verificar operadores consecutivos
bool operadoresConsecutivos(const char *exp) {
	int i;
    for (i = 1; exp[i] != '\0' && exp[i] != '\n'; i++) {
        char prev = exp[i-1];
        char current = exp[i];
        
        // Verifica se ambos são operadores (exceto parênteses)
        if ((prev == '+' || prev == '-' || prev == '*' || prev == '/' || prev == '^') &&
            (current == '+' || current == '-' || current == '*' || current == '/' || current == '^')) {
            return true;
        }
    }
    return false;
}

// Criação de uma função para separar as strings em tokens desconsiderando o espaço.
void tokenizarExpressao(const char *exp, Fila *filaTokens) {
    Token tK;
    int i = 0;

    while (exp[i] != '\0' && exp[i] != '\n') {
        if (isdigit(exp[i])) {
            tK.value = exp[i];
            tK.type = NUMERO;
            tK.peso = 0;
            inserir(filaTokens, tK); 

        } else if (exp[i] == '+' || exp[i] == '-') {
            tK.value = exp[i];
            tK.type = OPERADOR;
            tK.peso = 1;
            inserir(filaTokens, tK);

        } else if (exp[i] == '*' || exp[i] == '/') {
            tK.value = exp[i];
            tK.type = OPERADOR;
            tK.peso = 2;
            inserir(filaTokens, tK);

        } else if (exp[i] == '^') {
            tK.value = exp[i];
            tK.type = OPERADOR;
            tK.peso = 3;
            inserir(filaTokens, tK);

        } else if (exp[i] == '(' || exp[i] == ')') {
            tK.value = exp[i];
            tK.type = PARENTESES;
            tK.peso = 0;
            inserir(filaTokens, tK);
        } 
        
        i++;
    }
}

// Conversão da notação infixa para pós-fixa
void infixaParaPosfixa(Fila *infixa, Fila *posfixa) { 
    Pilha pilhaOp;
    initPilha(&pilhaOp);

    while (!vaziaFila(infixa)) {
        Token tK = frente(infixa);
        remover(infixa);

        if (tK.type == NUMERO) {
            inserir(posfixa, tK);

        } else if (tK.value == '(') {
            push(&pilhaOp, tK);

        } else if (tK.value == ')') {
            while (!vaziaPilha(&pilhaOp) && top(&pilhaOp).value != '(') {
                inserir(posfixa, top(&pilhaOp));
                pop(&pilhaOp);
            }
            pop(&pilhaOp); // 
        } else if (tK.type == OPERADOR) {
            while (!vaziaPilha(&pilhaOp) && top(&pilhaOp).peso >= tK.peso) {
                inserir(posfixa, top(&pilhaOp));
                pop(&pilhaOp);
            }
            push(&pilhaOp, tK);
        }
    }

    while (!vaziaPilha(&pilhaOp)) {
        inserir(posfixa, top(&pilhaOp));
        pop(&pilhaOp);
    }
}

// Avaliação da expressão pós-fixa
int avaliarPosfixa(Fila *posfixa) {
    Pilha_int pilhaNum;
    initPilhaInt(&pilhaNum);

    while (!vaziaFila(posfixa)) {
        Token tK = frente(posfixa);
        remover(posfixa);

        if (tK.type == NUMERO) {
            push_int(&pilhaNum, tK.value - '0');

        } else if (tK.type == OPERADOR) {
            int b = top_int(&pilhaNum);
            pop_int(&pilhaNum);

            int a = top_int(&pilhaNum);
            pop_int(&pilhaNum);

            int r;
            if (tK.value == '+') r = a + b;
            if (tK.value == '-') r = a - b;
            if (tK.value == '*') r = a * b;
            if (tK.value == '/') {
                if (b != 0) {
                  r = a / b;  
                }else{
                printf("Erro: divisão por zero.\n");
                }
            }
            if (tK.value == '^'){
            	int c;
                 r = pow(a, b);
            }
            push_int(&pilhaNum, r);
        }
    }

    return top_int(&pilhaNum);
}

// Método principal onde será executado e chamado todas as funções.
int main() {
    Fila infixa, posfixa;
    initFila(&infixa);
    initFila(&posfixa);
	
	FILE *in, *out;
	
	in = fopen("in.txt", "w");
	out = fopen("out.txt", "w");
	
    char expressao[MAX];
    
    int i = 0;
    printf("Nota: as variaveis não são vistas como erros são simplesmente ignoradas.\n");
    while(i < 4) {
    	
    printf("Digite a sua expressao: ");
    fgets(expressao, MAX, stdin);
    fprintf(in, "%s", expressao);
    tokenizarExpressao(expressao, &infixa);                 
    infixaParaPosfixa(&infixa, &posfixa); 
	
	
    if (!parentesesBalanceados(expressao)) {
        fprintf(out,"Erro: parenteses desbalanceados!, resultado : ");
        // Verificar parênteses balanceados
    }else if (operadoresConsecutivos(expressao)) {
        fprintf(out,"Erro: operadores concecutives! \n");
        continue;
        // Verificar operadores consecutivos
    }
        int resultado = avaliarPosfixa(&posfixa);
        fprintf(out, " %d\n", resultado);
    
    i++;
	}

    return 0;
}
