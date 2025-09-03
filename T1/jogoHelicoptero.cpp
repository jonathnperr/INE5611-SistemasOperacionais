#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <cstdlib>
#include <random>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

using namespace std;

// =================== CONFIGURAÇÕES ===================
const int LARGURA_TELA = 80;
const int ALTURA_TELA = 20;
const int SOLDADOS_PARA_RESGATAR = 10;
const int POSICAO_PLATAFORMA = LARGURA_TELA - 10;

// =================== ESTRUTURAS ===================
struct Helicoptero {
    int x, y;
    bool estado; // true = vivo, false = destruído
    int resgatados;
};

struct Bateria {
    int x, y;
    int foguetes;
    int max_foguetes;
    bool recarregando;
    bool atravessando_ponte;
};

struct Foguete {
    int x, y;
    bool ativo;
};

// =================== VARIÁVEIS GLOBAIS ===================
Helicoptero helicoptero;
vector<Bateria> baterias;
vector<Foguete> foguetes;
vector<pair<int, int>> soldados;

mutex mutex_jogo;       // Protege o estado geral do jogo (helicóptero, foguetes, etc.)
mutex mutex_ponte;      // Protege o acesso exclusivo à ponte
mutex mutex_deposito;   // Protege o acesso ao depósito de recarga
condition_variable cv_ponte;    // Variável de condição para sincronização da ponte
condition_variable cv_deposito; // Variável de condição para sincronização do depósito

// Estado do jogo
bool jogo_encerrado = false;   // Indica se o jogo terminou
bool jogador_venceu = false;   // Indica se o jogador venceu
int dificuldade = 1;           // Nível de dificuldade (1-3)

bool carregando_soldado = false;  // Indica se o helicóptero está carregando um soldado

// Configurações por dificuldade
const vector<int> QTDE_FOGUETES = {5, 10, 20};
const vector<pair<int, int>> TEMPO_RECARGA = {{10000, 11000}, {5000, 5500}, {2500, 2750}};


// =================== FUNÇÕES DE TERMINAL ===================
// Configurações originais do terminal para restaurar depois
struct termios configuracao_original;

// Desabilita o buffer de entrada para leitura direta de teclas
void desabilitar_buffer_entrada() {
    tcgetattr(STDIN_FILENO, &configuracao_original);
    struct termios nova = configuracao_original;
    nova.c_lflag &= ~(ICANON | ECHO);   // Desabilita modo canônico e eco
    tcsetattr(STDIN_FILENO, TCSANOW, &nova);
}

// Restaura as configurações originais do terminal
void restaurar_buffer_entrada() {
    tcsetattr(STDIN_FILENO, TCSANOW, &configuracao_original);
}

// =================== FUNÇÕES DO JOGO ===================
void iniciar_jogo() {

    // configura o helicóptero na posição inicial
    helicoptero = {5, ALTURA_TELA / 2, true, 0};

    // cria os soldados na posição inicial
    soldados.clear();
    for (int i = 0; i < SOLDADOS_PARA_RESGATAR; i++) {
        soldados.push_back({2, ALTURA_TELA - 2 - i});
    }

    baterias.clear();
    baterias.push_back({20, ALTURA_TELA - 2, QTDE_FOGUETES[dificuldade - 1], QTDE_FOGUETES[dificuldade - 1], false, false});
    baterias.push_back({40, ALTURA_TELA - 2, QTDE_FOGUETES[dificuldade - 1], QTDE_FOGUETES[dificuldade - 1], false, false});

    foguetes.clear();
}

void limpar_tela() {
    cout << "\033[2J\033[1;1H";
}

void desenhar_jogo() {
    limpar_tela();

    // Desenhar borda superior
    for (int x = 0; x < LARGURA_TELA; x++) cout << '=';
    cout << '\n';

    for (int y = 1; y < ALTURA_TELA - 1; y++) {
        cout << '|'; // Borda esquerda
        
        for (int x = 1; x < LARGURA_TELA - 1; x++) {
            bool desenhado = false;

            // Ponte (vertical na coluna x=3, apenas um caractere por linha)
            if (x == 3 && y >= ALTURA_TELA - 5 && y <= ALTURA_TELA - 2) {
                cout << '|';
                desenhado = true;
            }
            
            // Depósito (DD na base, colunas 1-2)
            if (!desenhado && y == ALTURA_TELA - 2 && x == 1) {
                cout << 'D';
                desenhado = true;
            }
            if (!desenhado && y == ALTURA_TELA - 2 && x == 2) {
                cout << 'D';
                desenhado = true;
            }

            // Baterias
            if (!desenhado) {
                for (size_t i = 0; i < baterias.size(); i++) {
                    if (baterias[i].y == y && baterias[i].x == x) {
                        cout << 'B' << i;
                        desenhado = true;
                        break;
                    }
                }
            }

            // Helicóptero
            if (!desenhado && helicoptero.x == x && helicoptero.y == y) {
                cout << (helicoptero.estado ? 'H' : 'X');
                desenhado = true;
            }

            // Foguetes
            if (!desenhado) {
                for (auto& f : foguetes) {
                    if (f.ativo && f.x == x && f.y == y) {
                        cout << '*';
                        desenhado = true;
                        break;
                    }
                }
            }

            // Plataforma (apenas um caractere P na posição correta)
            if (!desenhado && y == ALTURA_TELA - 2 && x == POSICAO_PLATAFORMA) {
                cout << 'P';
                desenhado = true;
            }

            // Soldados
            if (!desenhado) {
                for (auto& s : soldados) {
                    if (s.first == x && s.second == y) {
                        cout << 'S';
                        desenhado = true;
                        break;
                    }
                }
            }

            // Soldado carregado
            if (!desenhado && carregando_soldado && helicoptero.x == x && helicoptero.y - 1 == y) {
                cout << 'S';
                desenhado = true;
            }

            // Espaço vazio
            if (!desenhado) {
                cout << ' ';
            }
        }
        
        cout << "|\n"; // Borda direita
    }

    // Desenhar borda inferior
    for (int x = 0; x < LARGURA_TELA; x++) cout << '=';
    cout << '\n';

    // Status do jogo
    cout << "Resgatados: " << helicoptero.resgatados << "/" << SOLDADOS_PARA_RESGATAR << " | ";
    cout << "B0: " << baterias[0].foguetes << "/" << baterias[0].max_foguetes << " ";
    cout << "B1: " << baterias[1].foguetes << "/" << baterias[1].max_foguetes << "\n";

    if (jogo_encerrado) {
        cout << (jogador_venceu ? "VITORIA! Missao cumprida!\n" : "DERROTA! Helicoptero destruido!\n");
        cout << "Pressione Q para sair...\n";
    }

    cout.flush();
}
// =================== CONTROLE DE ENTRADA ===================
int tecla_pressionada() {
    struct termios oldt, newt;
    int ch;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void processar_entrada() {
    if (!tecla_pressionada()) return;
    char ch = getchar();
    lock_guard<mutex> lock(mutex_jogo);

    if (!helicoptero.estado || jogo_encerrado) return;

    // Movimentação do helicóptero (sem restrições aqui)
    switch (ch) {
        case 'w': case 'W': helicoptero.y--; break;
        case 's': case 'S': helicoptero.y++; break;
        case 'a': case 'A': helicoptero.x--; break;
        case 'd': case 'D': helicoptero.x++; break;
        case 'q': case 'Q': jogo_encerrado = true; return;
    }

    // Verifica colisão com o topo da tela (y = 0)
    if (helicoptero.y <= 0) {
        helicoptero.estado = false;
        jogo_encerrado = true;
        return;
    }

    // Verifica se está no nível do chão (y = ALTURA_TELA - 2)
    if (helicoptero.y >= ALTURA_TELA - 2) {
        helicoptero.y = ALTURA_TELA - 2; // Corrige a posição para ficar exatamente no chão
        
        // Verifica se está em uma área segura para pouso:
        // 1. Área de resgate (x ≤ 2) - para pegar soldados
        // 2. Plataforma (x ≥ POSICAO_PLATAFORMA - 1) - para soltar soldados
        bool area_segura = (helicoptero.x <= 2) || (helicoptero.x >= POSICAO_PLATAFORMA - 1);
        
        if (!area_segura) {
            // Colidiu com o chão em área não permitida
            helicoptero.estado = false;
            jogo_encerrado = true;
            return;
        }

        // Verifica se pegou um soldado (na área de resgate)
        if (helicoptero.x <= 2 && !carregando_soldado && !soldados.empty()) {
            soldados.pop_back();
            carregando_soldado = true;
        }

        // Verifica se entregou um soldado (na plataforma)
        if (carregando_soldado && helicoptero.x >= POSICAO_PLATAFORMA - 1) {
            helicoptero.resgatados++;
            carregando_soldado = false;
            if (helicoptero.resgatados >= SOLDADOS_PARA_RESGATAR) {
                jogador_venceu = true;
                jogo_encerrado = true;
            }
        }
    }

    // Limita movimento nas bordas laterais
    helicoptero.x = max(1, min(helicoptero.x, LARGURA_TELA - 2));
}

// =================== MOVIMENTO DOS FOGUETES ===================
void mover_foguetes() {
    lock_guard<mutex> lock(mutex_jogo);
    for (auto& f : foguetes) {
        if (f.ativo) {
            if (f.x < baterias[0].x) { f.x--; f.y--; }
            else if (f.x == baterias[0].x || f.x == baterias[1].x) { f.y--; }
            else { f.x++; f.y--; }

            if (f.y <= 0 || f.x <= 0 || f.x >= LARGURA_TELA - 1) f.ativo = false;
            if (helicoptero.estado && f.x == helicoptero.x && f.y == helicoptero.y) {
                helicoptero.estado = false;
                jogo_encerrado = true;
                f.ativo = false;
            }
        }
    }
    foguetes.erase(remove_if(foguetes.begin(), foguetes.end(), [](const Foguete& r) { return !r.ativo; }), foguetes.end());
}

// =================== THREAD DAS BATERIAS ===================
void atravessar_ponte(int id_bateria, bool indo_ao_deposito) {
    // ==== THREAD auxiliar: movimenta a bateria pela ponte até o depósito e depois volta
    unique_lock<mutex> lock(mutex_ponte); // garante exclusão mútua na ponte
    baterias[id_bateria].atravessando_ponte = true;
    this_thread::sleep_for(chrono::milliseconds(200));

    if (indo_ao_deposito) {
        while (baterias[id_bateria].x > 2) {
            this_thread::sleep_for(chrono::milliseconds(50));
            lock_guard<mutex> lock(mutex_jogo);
            baterias[id_bateria].x--; // move para a esquerda
        }
    } else {
        int destino = id_bateria == 0 ? 20 : 40;
        while (baterias[id_bateria].x < destino) {
            this_thread::sleep_for(chrono::milliseconds(50));
            lock_guard<mutex> lock(mutex_jogo);
            baterias[id_bateria].x++; // volta para a posição original
        }
    }

    baterias[id_bateria].atravessando_ponte = false;
    cv_ponte.notify_one(); // notifica que a ponte foi liberada
}

void recarregar(int id_bateria) {
    random_device rd;
    mt19937 gen(rd());
    auto& intervalo = TEMPO_RECARGA[dificuldade - 1];
    uniform_int_distribution<> dist(intervalo.first, intervalo.second);

    // Marca como recarregando (com proteção de mutex)
    {
        unique_lock<mutex> lock(mutex_deposito);
        baterias[id_bateria].recarregando = true;
    }

    // Dorme fora do mutex (não trava o jogo)
    this_thread::sleep_for(chrono::milliseconds(dist(gen)));

    // Atualiza a bateria recarregada (com mutex novamente)
    {
        unique_lock<mutex> lock(mutex_deposito);
        baterias[id_bateria].foguetes = baterias[id_bateria].max_foguetes;
        baterias[id_bateria].recarregando = false;
    }

    // Notifica que terminou a recarga
    cv_deposito.notify_one();
}


void thread_bateria(int id_bateria) {
    // ==== THREAD principal de cada bateria (uma para cada B0 e B1)
    // Função passada para a thread que controla comportamento da bateria

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> tempo(500, 2000); // tempo entre disparos
    uniform_int_distribution<> direcao(0, 2);    // direção do disparo

    while (!jogo_encerrado) {
        this_thread::sleep_for(chrono::milliseconds(tempo(gen))); // espera aleatória

        {
            lock_guard<mutex> lock(mutex_jogo);
            if (baterias[id_bateria].foguetes > 0) {
                // Dispara foguete
                int x = baterias[id_bateria].x;
                int y = baterias[id_bateria].y - 1;

                switch (direcao(gen)) {
                    case 0: x--; y--; break;
                    case 1: break;
                    case 2: x++; y--; break;
                }

                if (x > 0 && x < LARGURA_TELA - 1 && y > 0) {
                    foguetes.push_back({x, y, true});
                    baterias[id_bateria].foguetes--;
                }
            }

            // Se sem foguetes, inicia processo de recarga
            if (baterias[id_bateria].foguetes == 0 && !baterias[id_bateria].recarregando) {
                // ==== THREAD: movimenta até o depósito
                thread(atravessar_ponte, id_bateria, true).detach();
                
                // ==== THREAD: recarrega no depósito
                thread(recarregar, id_bateria).detach();

                // ==== ESPERA (sincronização): espera recarga terminar
                unique_lock<mutex> lock(mutex_deposito);
                cv_deposito.wait(lock, [id_bateria]() {
                    return !baterias[id_bateria].recarregando;
                });

                // ==== THREAD: volta para posição original
                thread(atravessar_ponte, id_bateria, false).detach();
            }
        }
    }
}

// =================== LOOP DO JOGO ===================
void loop_jogo() {
    while (!jogo_encerrado) {
        processar_entrada();
        mover_foguetes();
        desenhar_jogo();
        this_thread::sleep_for(chrono::milliseconds(50));
    }

    desenhar_jogo();
    while (true) {
        if (tecla_pressionada()) {
            getchar();
            break;
        }
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}

void mostrar_menu() {
    limpar_tela();
    cout << "\n\n        HELICOPTERO DE RESGATE\n\n";
    cout << "        1 - Facil\n";
    cout << "        2 - Medio\n";
    cout << "        3 - Dificil\n\n";
    cout << "        Selecione a dificuldade: ";
    cout.flush();

    while (true) {
        char ch = getchar();
        if (ch >= '1' && ch <= '3') {
            dificuldade = ch - '0';
            break;
        }
    }
}

// =================== MAIN ===================
int main() {
    desabilitar_buffer_entrada();
    mostrar_menu();
    iniciar_jogo();

    // ==== CRIAÇÃO DE THREADS ====
    thread(thread_bateria, 0).detach(); // Bateria 0 (posição 20)
    thread(thread_bateria, 1).detach(); // Bateria 1 (posição 40)

    // Roda o loop principal do jogo (entrada, movimentação, renderização)
    loop_jogo();

    restaurar_buffer_entrada();
    return 0;
}
