
struct no{
    int info;
    no *esquerda;
    no *direita;
    int altura;
};
 
int maximo(int a, int b)
{
    return (a > b)? a : b;
}
 
int altura_AVL(no *p)
{
    if (p == NULL)
        return 0;
    return 1+maximo(altura_AVL(p->esquerda), altura_AVL(p->direita));
}
 
no* newNode(int valor)
{
    no* node = new no;
    node->info   = valor;
    node->esquerda   = NULL;
    node->direita  = NULL;
    node->altura = 0; 
    return(node);
}
 
no *rotacaoDireita(no *p)
{
    no *q = p->esquerda;
    no *temp = q->direita;
 
    q->direita = p;
    p->esquerda = temp;
 
    p->altura = altura_AVL(p);
    q->altura = altura_AVL(q);
 
    return q;
}
 
no *rotacaoEsquerda(no *p)
{
    no *q = p->direita;
    no *temp = q->esquerda;
 
    q->esquerda = p;
    p->direita = temp;
 
    p->altura = altura_AVL(p);
    q->altura = altura_AVL(q);
 
    return q;
}
 
int getBalance(no *N)
{
    if (N == NULL)
        return 0;
    return altura_AVL(N->direita) - altura_AVL(N->esquerda);
}
 
no* insereAVL(no* T, int valor)
{
	int fb;
    if (T == NULL)
        return(newNode(valor));
 
    if (valor < T->info)
        T->esquerda  = insereAVL(T->esquerda, valor);
    else if (valor > T->info)
        T->direita = insereAVL(T->direita, valor);
    else 
        return T;
 
    T->altura = altura_AVL(T);
 
    fb = getBalance(T);
 
    if (fb > 1 && valor > T->direita->info)
	{
		return rotacaoEsquerda(T);
	}
      
    if (fb < -1 && valor < T->esquerda->info)
	{
        return rotacaoDireita(T);
    }
 
    if (fb > 1 && valor < T->direita->info)
    {
	    T->direita =  rotacaoDireita(T->direita);
        return rotacaoEsquerda(T);
    }
 
    if (fb < -1 && valor > T->esquerda->info)
    {
        T->esquerda = rotacaoEsquerda(T->esquerda);
        return rotacaoDireita(T);
    }
 
    return T;
}
 
void preOrdem_AVL(no *T)
{
    if(T != NULL)
    {
        printf("%d ", T->info);
        preOrdem_AVL(T->esquerda);
        preOrdem_AVL(T->direita);
    }
}

void emOrdem_AVL(no *T)
{
    if(T != NULL)
    {
        emOrdem_AVL(T->esquerda);
        printf("%d ", T->info);
		emOrdem_AVL(T->direita);
    }
} 

void posOrdem_AVL(no *T)
{
    if(T != NULL)
    {
        printf("%d ", T->info);
        posOrdem_AVL(T->esquerda);
        posOrdem_AVL(T->direita);
    }
}

void mostraPorNivel(no *T, int nivel, int prox_nivel) {
	if (T == NULL) return;
		if (nivel == prox_nivel) {
				cout << T->info << " - ";
	} else if (nivel < prox_nivel) {
				mostraPorNivel(T->esquerda,nivel + 1, prox_nivel);
				mostraPorNivel(T->direita,nivel + 1, prox_nivel);
	}
}

void largura_AVL(no *T) {
	int altura = altura_AVL(T);
	for (int i = 1; i <= altura+1; ++i) {
		mostraPorNivel(T, 1, i);
		cout << endl;
	}
}

/*
int main()
{
  no *T = NULL;
 
  T = insereAVL(T, 10);
  T = insereAVL(T, 5);
  T = insereAVL(T, 20);
  T = insereAVL(T, 30);
  T = insereAVL(T, 25);
  T = insereAVL(T, 27);
//  T = insereAVL(T, 28);

 
  printf("PRE-ordem: \n");
  preOrdem_AVL(T);
  printf("\n\n");
 
  return 0;
}
*/
