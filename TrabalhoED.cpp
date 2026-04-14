#include <iostream>
#include <string>
#include <array>
#include <list>
#include <queue>
#include <cstdint>

using namespace std;

// 1. Array estático (Reconhecimento facial)
using FaceData = array<uint8_t, 70>; 

// 2. Estrutura principal e árvore (Usuários)
struct NoUsuario {
    string cpf;
    string nome;
    int numeroIngresso;
    FaceData pontosFace;      
    list<string> parentes;    
    bool possuiOcorrencia;

    NoUsuario* filhoEsquerdo;
    NoUsuario* filhoDireito;

    NoUsuario(string _cpf, string _nome, int _ingresso, FaceData _face) {
        cpf = _cpf;
        nome = _nome;
        numeroIngresso = _ingresso;
        pontosFace = _face;
        possuiOcorrencia = false;
        filhoEsquerdo = nullptr;
        filhoDireito = nullptr;
    }
};

class ArvoreUsuarios {
private:
    // Função recursiva oculta para inserir na árvore
    NoUsuario* inserirRec(NoUsuario* atual, NoUsuario* novoUsuario) {
        if (atual == nullptr) return novoUsuario;

        if (novoUsuario->cpf < atual->cpf) {
            atual->filhoEsquerdo = inserirRec(atual->filhoEsquerdo, novoUsuario);
        } else if (novoUsuario->cpf > atual->cpf) {
            atual->filhoDireito = inserirRec(atual->filhoDireito, novoUsuario);
        }
        return atual; // Se for igual, não insere duplicado
    }

    // Função recursiva oculta para buscar na árvore
    NoUsuario* buscarRec(NoUsuario* atual, string cpfBusca) {
        if (atual == nullptr || atual->cpf == cpfBusca) return atual;

        if (cpfBusca < atual->cpf) {
            return buscarRec(atual->filhoEsquerdo, cpfBusca);
        } else {
            return buscarRec(atual->filhoDireito, cpfBusca);
        }
    }

public:
    NoUsuario* raiz;
    
    // Construtor
    ArvoreUsuarios() { raiz = nullptr; }

    // Métodos publicos que a main vai chamar
    void inserir(NoUsuario* novoUsuario) {
        raiz = inserirRec(raiz, novoUsuario);
    }

    NoUsuario* buscarPorCPF(string cpfBusca) {
        return buscarRec(raiz, cpfBusca);
    }
};

// 3. Estruturas das filas
struct ItemRevista {
    int numeroIngresso;
    string cpf;
};
queue<ItemRevista> filaRevista; 

struct DadosPF {
    string cpf;
    FaceData pontosFace;
};
queue<DadosPF> filaPolicial;

struct Ocorrencia {
    int numeroIngresso;
    string cpfEnvolvido;
    string motivo;
};
queue<Ocorrencia> filaOcorrencias;

// 4. (Simulação do Sistema)
int main() {
    cout << "SISTEMA DE INGRESSOS INICIADO\n\n";

    ArvoreUsuarios arvore;

    // 1. Simulação da compra e biometria (Criando dados falsos da face)
    FaceData faceJoao; faceJoao.fill(1); // Preenche os 70 pontos com o valor 1
    FaceData faceMaria; faceMaria.fill(2); 
    FaceData facePedro; facePedro.fill(3); 

    // Criando os nós dos usuarios
    NoUsuario* joao = new NoUsuario("111.111.111-11", "Joao da Silva", 101, faceJoao);
    NoUsuario* maria = new NoUsuario("222.222.222-22", "Maria Oliveira", 102, faceMaria);
    NoUsuario* pedro = new NoUsuario("333.333.333-33", "Pedro Souza", 103, facePedro);

    // Inserindo parentes na lista encadeada do João e da Maria
    joao->parentes.push_back("222.222.222-22"); // João é parente da Maria
    maria->parentes.push_back("111.111.111-11"); 

    // Salvando na árvore de busca (Memória Principal)
    arvore.inserir(joao);
    arvore.inserir(maria);
    arvore.inserir(pedro);

    cout << "3 usuarios cadastrados na base de dados.\n\n";

    // 2. Simulação: Pessoas entrando na fila do evento
    filaRevista.push({101, "111.111.111-11"}); // João chega
    filaRevista.push({102, "222.222.222-22"}); // Maria chega
    filaRevista.push({103, "333.333.333-33"}); // Pedro chega

    cout << "Iniciando o processo de Revista\n";

    // 3. Processando a fila de evista
    while (!filaRevista.empty()) {
        ItemRevista pessoaDaVez = filaRevista.front();
        filaRevista.pop();

        cout << "Chamando Ingresso N: " << pessoaDaVez.numeroIngresso << "\n";

        // Busca Rápida na Árvore
        NoUsuario* dadosUsuario = arvore.buscarPorCPF(pessoaDaVez.cpf);

        if (dadosUsuario != nullptr) {
            cout << "Usuario Encontrado: " << dadosUsuario->nome << "\n";
            
            // Simulando a revista física
            if (dadosUsuario->nome == "Pedro Souza") {
                // Simulando que o Pedro causou problema na revista
                cout << "ALERTA! Objeto nao permitido encontrado com o usuario!\n";
                dadosUsuario->possuiOcorrencia = true;
                
                // Grava no buffer de ocorrências
                filaOcorrencias.push({pessoaDaVez.numeroIngresso, pessoaDaVez.cpf, "Porte de objeto nao permitido"});
            } else {
                // Revista com sucesso (João e Maria)
                cout << " Revista OK. Liberado para entrada.\n";
                
                // Grava no buffer da Polícia Federal
                filaPolicial.push({pessoaDaVez.cpf, dadosUsuario->pontosFace});
            }
        } else {
            cout << "CPF nao encontrado na base de dados!\n";
        }
    }

    // 4. Fechamento do Sistema (Processando os Buffers)
    cout << "\nRELATORIO FINAL DO SISTEMA\n";
    cout << "Arquivos gerados para a Policia Federal (Rostos Validados): " << filaPolicial.size() << " registros.\n";
    cout << "Arquivos gerados de Ocorrencias (Problemas): " << filaOcorrencias.size() << " registros.\n\n";

    if (!filaOcorrencias.empty()) {
        cout << "DETALHE DAS OCORRENCIAS\n";
        while (!filaOcorrencias.empty()) {
            Ocorrencia oc = filaOcorrencias.front();
            filaOcorrencias.pop();
            cout << "CPF: " << oc.cpfEnvolvido << " Ingresso: " << oc.numeroIngresso << " Motivo: " << oc.motivo << "\n";
        }
    }

    return 0;
}