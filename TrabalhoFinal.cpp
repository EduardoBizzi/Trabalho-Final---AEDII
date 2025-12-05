#include <bits/stdc++.h>

using namespace std;

struct Contato {
    string nome;
    string telefone;
    string email;
};

static int total_rotacoes = 0;

string paraMinusculo(const string &s) {
    string t = s;
    transform(t.begin(), t.end(), t.begin(),
              [](unsigned char c){ return tolower(c); });
    return t;
}

int maior(int a, int b){
    return (a > b) ? a : b; 
}

struct NoAVL {
    string chaveMinuscula; //criterio p ordenar
    string chaveOriginal;//guarda o jeito q o usuario escreveu
    vector<Contato> contatos;

    NoAVL* esquerda;
    NoAVL* direita;
    int altura;

    NoAVL(const Contato &c) //logica p deixar contato maiusculo
        : chaveMinuscula(paraMinusculo(c.nome)), chaveOriginal(c.nome),
          contatos{c}, esquerda(nullptr), direita(nullptr), altura(1) {}
};

int alturaNo(NoAVL* no) {
    return no ? no->altura : 0;
}

void atualizarAltura(NoAVL* no) {
    if (no)
        no->altura = 1 + maior(alturaNo(no->esquerda), alturaNo(no->direita));
}

int fatBal(NoAVL* no) {
    if (!no) return 0;
    return alturaNo(no->esquerda) - alturaNo(no->direita);
}


// distancia é só p ficar mais bonito no terminal
void imprimirArvore(NoAVL* no, int espaco) {
    if (!no){
        return;
    }
    int distancia = 10; 
    espaco += distancia;

    imprimirArvore(no->direita, espaco);

    cout << endl;
    for (int i = distancia; i < espaco; i++){
        cout << " ";
    }
    cout << "[" << no->chaveOriginal << "] (h=" << no->altura << ")";
    if (no->contatos.size() > 1) 
        cout << " *" << no->contatos.size() << "*";
    cout << "\n";

    imprimirArvore(no->esquerda, espaco);
}


NoAVL* rotacaoDireita(NoAVL* y) {
    total_rotacoes++;

    cout << "\nOCORREU DESBALANCEAMENTO NO NO: [" << y->chaveOriginal << "]\n";
    cout << "ANTES DA ROTACAO A DIREITA\n";
    imprimirArvore(y, 0);

    //logica de rotação
    NoAVL* x = y->esquerda;
    NoAVL* T2 = x->direita;
    x->direita = y;
    y->esquerda = T2;

    atualizarAltura(y);
    atualizarAltura(x);

    cout << "DEPOIS DA ROTACAO A DIREITA\n";
    imprimirArvore(x, 0);
    cout << "FIM DA ROTACAO\n\n";

    return x;
}

NoAVL* rotacaoEsquerda(NoAVL* x) {
    total_rotacoes++;

    cout << "\nOCORREU DESBALANCEAMENTO NO NO: [" << x->chaveOriginal << "]\n";
    cout << "ANTES DA ROTACAO A ESQUERDA\n";
    imprimirArvore(x, 0);


    //logica de rotação
    NoAVL* y = x->direita;
    NoAVL* T2 = y->esquerda;
    y->esquerda = x;
    x->direita = T2;

    atualizarAltura(x);
    atualizarAltura(y);

    cout << "DEPOIS DA ROTACAO A ESQUERDA\n";
    imprimirArvore(y, 0);
    cout << "FIM DA ROTACAO\n\n";

    return y;
}

NoAVL* balancear(NoAVL* no) {
    atualizarAltura(no);
    int fb = fatBal(no);

    if (fb > 1) {
        if (fatBal(no->esquerda) < 0) {
            cout << "Detectada Rotacao Dupla (Esquerda-Direita)\n";
            no->esquerda = rotacaoEsquerda(no->esquerda);
        }
        return rotacaoDireita(no);
    }

    if (fb < -1) {
        if (fatBal(no->direita) > 0) {
            cout << "Detectada Rotacao Dupla (Direita-Esquerda)\n";
            no->direita = rotacaoDireita(no->direita);
        }
        return rotacaoEsquerda(no);
    }

    return no;
}

NoAVL* inserirAVL(NoAVL* no, const Contato &c) {
    if (!no)
        return new NoAVL(c);

    string chave = paraMinusculo(c.nome);

    if (chave == no->chaveMinuscula) {
        no->contatos.push_back(c);
        return no;
    }
    else if (chave < no->chaveMinuscula)
        no->esquerda = inserirAVL(no->esquerda, c);
    else
        no->direita = inserirAVL(no->direita, c);

    return balancear(no);
}

NoAVL* menorNo(NoAVL* no) {
    while (no && no->esquerda)
        no = no->esquerda;
    return no;
}

NoAVL* removerAVL(NoAVL* no, const string &nome, const string &telefone, bool &removeu) {
    if (!no) return nullptr;

    string chave = paraMinusculo(nome);

    if (chave < no->chaveMinuscula)
        no->esquerda = removerAVL(no->esquerda, nome, telefone, removeu);

    else if (chave > no->chaveMinuscula)
        no->direita = removerAVL(no->direita, nome, telefone, removeu);

    else {
        if (telefone.empty()) {
            removeu = true;
            if (!no->esquerda || !no->direita) {
                NoAVL* tmp = no->esquerda ? no->esquerda : no->direita;
                delete no;
                return tmp;
            }
            NoAVL* tmp = menorNo(no->direita);
            no->chaveMinuscula = tmp->chaveMinuscula;
            no->chaveOriginal = tmp->chaveOriginal;
            no->contatos = tmp->contatos;
            no->direita = removerAVL(no->direita, tmp->chaveOriginal, "", removeu);
        }
        else {
            auto &vetor = no->contatos;
            auto it = remove_if(vetor.begin(), vetor.end(),
                                [&](const Contato &c){ return c.telefone == telefone; });
            if (it != vetor.end()) {
                vetor.erase(it, vetor.end());
                removeu = true;
            }
            if (vetor.empty()) {
                if (!no->esquerda || !no->direita) {
                    NoAVL* tmp = no->esquerda ? no->esquerda : no->direita;
                    delete no;
                    return tmp;
                }
                NoAVL* tmp = menorNo(no->direita);
                no->chaveMinuscula = tmp->chaveMinuscula;
                no->chaveOriginal = tmp->chaveOriginal;
                no->contatos = tmp->contatos;
                no->direita = removerAVL(no->direita, tmp->chaveOriginal, "", removeu);
            }
        }
    }
    return balancear(no);
}

NoAVL* buscarAVL(NoAVL* no, const string &nome) {
    if (!no) return nullptr;
    string chave = paraMinusculo(nome);

    if (chave == no->chaveMinuscula) return no;
    if (chave < no->chaveMinuscula) return buscarAVL(no->esquerda, nome);
    return buscarAVL(no->direita, nome);
}

void imprimirEmOrdem(NoAVL* no) {
    if (!no) return;
    imprimirEmOrdem(no->esquerda);
    for (auto &c : no->contatos) {
        cout << "Nome: " << c.nome << "\n"
             << "  Telefone: " << c.telefone << "\n"
             << "  Email: " << c.email << "\n";
    }
    imprimirEmOrdem(no->direita);
}

void coletarPrefixo(NoAVL* no, const string &prefixo, vector<Contato> &saida) {
    if (!no) return;
    if (no->chaveMinuscula.rfind(prefixo, 0) == 0) {
        for (auto &c : no->contatos)
            saida.push_back(c);
        coletarPrefixo(no->esquerda, prefixo, saida);
        coletarPrefixo(no->direita, prefixo, saida);
    }
    else {
        if (no->chaveMinuscula < prefixo)
            coletarPrefixo(no->direita, prefixo, saida);
        else
            coletarPrefixo(no->esquerda, prefixo, saida);
    }
}

int contarNos(NoAVL* no) {
    if (!no) return 0;
    return 1 + contarNos(no->esquerda) + contarNos(no->direita);
}

void liberarArvore(NoAVL* no) {
    if (!no) return;
    liberarArvore(no->esquerda);
    liberarArvore(no->direita);
    delete no;
}

Contato lerContato(bool pedirNome = true) {
    Contato c;
    if (pedirNome) {
        cout << "Nome: ";
        getline(cin, c.nome);
    }
    cout << "Telefone: ";
    getline(cin, c.telefone);
    cout << "Email: ";
    getline(cin, c.email);
    return c;
}

void mostrarContato(const Contato &c) {
    cout << "- " << c.nome << " | " << c.telefone << " | " << c.email << "\n";
}

void estatisticas(NoAVL* raiz) {
    cout << "Altura da arvore: " << alturaNo(raiz) << "\n";
    cout << "Total de nos: " << contarNos(raiz) << "\n";
    cout << "Total de rotacoes: " << total_rotacoes << "\n";
}

int main() {
    NoAVL* raiz = nullptr;
    string op;

    cout << "                    GERENCIADOR DE CONTATOS AVL\n";

    while (true) {
        cout << "\nMenu:\n"
             << "1 - Inserir contato\n"
             << "2 - Buscar por nome\n"
             << "3 - Buscar por prefixo\n"
             << "4 - Remover contato\n"
             << "5 - Remover todos por nome\n"
             << "6 - Atualizar contato\n"
             << "7 - Listar todos\n"
             << "8 - Estatisticas\n"
             << "9 - VER ARVORE DESENHADA\n"
             << "0 - Sair\n"
             << "Escolha: ";

        getline(cin, op);

        if (op == "1") {
            cout << "=== Inserir Contato ===\n";
            Contato c = lerContato(true);
            raiz = inserirAVL(raiz, c);
            cout << "Contato inserido.\n";
        }
        else if (op == "2") {
            cout << "Nome para busca: ";
            string nome; getline(cin, nome);
            NoAVL* no = buscarAVL(raiz, nome);

            if (!no) cout << "Nenhum contato encontrado.\n";
            else {
                cout << "Encontrados:\n";
                for (auto &c : no->contatos) mostrarContato(c);
            }
        }
        else if (op == "3") {
            cout << "Prefixo: ";
            string prefixo; getline(cin, prefixo);
            vector<Contato> achados;
            coletarPrefixo(raiz, paraMinusculo(prefixo), achados);

            if (achados.empty()) cout << "Nenhum contato com esse prefixo.\n";
            else for (auto &c : achados) mostrarContato(c);
        }
        else if (op == "4") {
            cout << "Remover contato\nNome: ";
            string nome; getline(cin, nome);
            cout << "Telefone (exato): ";
            string tel; getline(cin, tel);
            bool removeu = false;
            raiz = removerAVL(raiz, nome, tel, removeu);
            cout << (removeu ? "Removido.\n" : "Contato nao encontrado.\n");
        }
        else if (op == "5") {
            cout << "Remover todos por nome\nNome: ";
            string nome; getline(cin, nome);
            bool removeu = false;
            raiz = removerAVL(raiz, nome, "", removeu);
            cout << (removeu ? "Todos removidos.\n" : "Nome nao encontrado.\n");
        }
        else if (op == "6") {
            cout << "Atualizar contato\nNome atual: ";
            string nome; getline(cin, nome);
            NoAVL* no = buscarAVL(raiz, nome);

            if (!no) {
                cout << "Nome nao encontrado.\n";
                continue;
            }

            cout << "Telefone do contato a atualizar: ";
            string tel; getline(cin, tel);
            bool achou = false;

            for (auto &c : no->contatos) {
                if (c.telefone == tel) {
                    Contato novo = lerContato(false);
                    if (!novo.telefone.empty()) c.telefone = novo.telefone;
                    if (!novo.email.empty()) c.email = novo.email;
                    if (!novo.nome.empty()) c.nome = novo.nome;
                    achou = true;
                    break;
                }
            }
            cout << (achou ? "Atualizado.\n" : "Contato nao encontrado.\n");
        }
        else if (op == "7") {
            cout << "\n=== Listagem completa ===\n";
            imprimirEmOrdem(raiz);
        }
        else if (op == "8") {
            estatisticas(raiz);
        }
        else if (op == "9") {
            cout << "\n=== Estrutura Visual da AVL ===\n";
            cout << endl << endl;
            if (!raiz) cout << "Arvore vazia.\n";
            else imprimirArvore(raiz, 0);
            cout << endl << endl;
        }
        else if (op == "0") {
            break;
        }
        else {
            cout << "Opcao invalida.\n";
        }
    }

    liberarArvore(raiz);
    cout << "Encerrando...\n";
    return 0;
}