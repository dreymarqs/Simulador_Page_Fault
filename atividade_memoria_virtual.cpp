#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

struct EntradaPagina {
    int numero_frame;
    char bit_validade;
};

void mostrarRAM(vector<int>& ram) {
    cout << "RAM: [ ";
    for (int i = 0; i < ram.size(); i++) {
        if (ram[i] == -1)
            cout << "Livre";
        else
            cout << "Pag" << ram[i];

        if (i < ram.size() - 1) cout << ", ";
    }
    cout << " ]" << endl;
}

void mostrarTabela(vector<EntradaPagina>& tabela) {
    cout << "Tabela de Paginas:" << endl;
    for (int i = 0; i < tabela.size(); i++) {
        if (tabela[i].bit_validade == 'v')
            cout << "Pag" << i << ": Frame " << tabela[i].numero_frame << " [v]" << endl;
        else
            cout << "Pag" << i << ": Frame - [i]" << endl;
    }
}

int main() {
    srand(time(0));

    int tam_ram = 6;
    int num_paginas = 8;

    // inicializa RAM toda livre
    vector<int> ram(tam_ram, -1);

    // inicializa tabela de paginas tudo invalido
    vector<EntradaPagina> tabela(num_paginas);
    for (int i = 0; i < num_paginas; i++) {
        tabela[i].numero_frame = -1;
        tabela[i].bit_validade = 'i';
    }

    // coloca umas paginas aleatorias na RAM (~50%)
    vector<int> pags_iniciais;
    int frame_atual = 0;
    for (int i = 0; i < num_paginas && frame_atual < tam_ram / 2; i++) {
        if (rand() % 2 == 0) {
            ram[frame_atual] = i;
            tabela[i].numero_frame = frame_atual;
            tabela[i].bit_validade = 'v';
            frame_atual++;
        }
    }

    cout << "--- ESTADO INICIAL ---" << endl;
    mostrarRAM(ram);
    mostrarTabela(tabela);
    cout << endl;

    vector<int> acessos = {2, 5, 0, 7, 2};

    cout << "--- INICIANDO SIMULACAO ---" << endl;

    for (int pag : acessos) {
        cout << "> CPU solicita acesso a Pagina " << pag << "..." << endl;

        if (tabela[pag].bit_validade == 'v') {
            // CASO 1: HIT - pagina ta na RAM
            cout << "  Acesso bem-sucedido! A Pagina " << pag
                 << " esta no Frame " << tabela[pag].numero_frame << "." << endl;

        } else {
            // CASO 2: PAGE FAULT - pagina nao ta na RAM
            cout << "  PAGE FAULT! A Pagina " << pag << " esta com bit 'i' (invalida)." << endl;
            cout << "  Iniciando rotina de tratamento (Trap)..." << endl;
            cout << "  Buscando a Pagina " << pag << " no Disco (Backing Store)..." << endl;

            // procura um frame livre
            int frame_livre = -1;
            for (int f = 0; f < tam_ram; f++) {
                if (ram[f] == -1) {
                    frame_livre = f;
                    break;
                }
            }

            if (frame_livre == -1) {
                // CASO 3: sem frame livre, OUT OF MEMORY
                cout << "  OUT OF MEMORY: Necessario Algoritmo de Substituicao!" << endl;
                cout << "  Simulacao desta pagina encerrada." << endl;
            } else {
                cout << "  Encontrado espaco no Frame " << frame_livre << " da RAM." << endl;
                cout << "  Movendo pagina para a RAM..." << endl;

                // carrega a pagina no frame livre
                ram[frame_livre] = pag;
                tabela[pag].numero_frame = frame_livre;
                tabela[pag].bit_validade = 'v';

                cout << "  Atualizando Tabela de Paginas (bit alterado para 'v')." << endl;
                cout << "  Instrucao reiniciada! Acesso a Pagina " << pag
                     << " concluido com sucesso." << endl;
            }
        }
        cout << endl;
    }

    cout << "--- ESTADO FINAL ---" << endl;
    mostrarRAM(ram);

    return 0;
}
