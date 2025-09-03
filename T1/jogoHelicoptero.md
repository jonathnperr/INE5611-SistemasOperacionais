# Jogo do Helicóptero (Visão geral)

Um jogo em C++ para terminal, onde o jogador controla um helicóptero com a missão de resgatar soldados sob ataque de baterias inimigas. O objetivo do jogo é resgatar **10 soldados** localizados no lado esquerdo da tela, transportando-os até a **plataforma de pouso** à direita, enquanto desvia de foguetes lançados por **baterias automáticas**.

---

## Controles

| Tecla | Função                   |
|-------|--------------------------|
| W     | Mover para cima          |
| S     | Mover para baixo         |
| A     | Mover para a esquerda    |
| D     | Mover para a direita     |
| Q     | Encerrar o jogo          |

---

## Como executar

### Linux/macOS:

```bash
g++ -std=c++11 jogoHelicoptero.cpp -o helicoptero -pthread
./helicoptero
```

> Obs.: É necessário rodar o jogo no terminal (console) que suporte códigos de escape ANSI.

## Requisitos

- Compilador C++ (mínimo C++11)
- Terminal com suporte a ANSI (como terminal padrão do Linux/macOS, ou Git Bash no Windows)
- Sistema compatível com bibliotecas POSIX (`unistd.h`, `termios.h`)

---

## Threads do jogo

O jogo utiliza **programação concorrente com threads** para simular ações simultâneas. Abaixo estão as principais threads envolvidas:

### Threads principais

| Thread                         | Função                                                                 |
|--------------------------------|------------------------------------------------------------------------|
| `main`                         | Exibe menu, inicia o jogo e executa o loop principal (`loop_jogo`)     |
| `thread_bateria(0)`            | Controla a bateria 0 (lança foguetes e recarrega quando necessário)    |
| `thread_bateria(1)`            | Controla a bateria 1 (lança foguetes e recarrega quando necessário)    |

### Threads auxiliares (temporárias)

Criadas dinamicamente pelas threads de bateria, com `detach()`:

- `atravessar_ponte(id_bateria, indo_ao_deposito)`  
  - Simula o movimento da bateria até o depósito e de volta pela ponte compartilhada.
- `recarregar(id_bateria)`  
  - Simula o tempo de recarga da bateria (bloqueando o depósito via mutex e condition variable).

As threads usam **mutexes** e **condition variables** para:
- Garantir acesso exclusivo à ponte e ao depósito.
- Sincronizar recargas e movimentações.

### Justificativa da escolha das threads do jogo

O uso de threads tem como objetivo simular ações paralelas e independentes, melhorando o realismo e a jogabilidade sem travar a interface principal. No codigo foi decidido utilizar para além da thread principal, mais duas threads **(thread_bateria(0)** e **thread_bateria(1))** para uma melhor separação das responsabilides, onde cada thread de bateria é responsavel por lançar foguetes, monitorar sua munição e decidir por conta própria quando iniciar a recarga. Isso torna o comportamento mais realista, sem depender do loop principal. Outro critério principal que influenciou a escolha das threads foi a necessidade de gerenciar os recursos compartilhados **ponte e depósito** usados pelas baterias, sendo mais intuitivo o uso de threads onde é possível simular a concorrência real dos recursos com o auxilio de mutexes.

Além das threads principais ainda são usadas threads de auxilio (atravessar_ponte() e recarregar()) criadas sob demanda (de forma temporária) para representar ações específicas que levam tempo, como mover a bateria até o depósito ou aguardar a recarga.

### Ausência de Thread para Helicóptero/Soldados

Nesse contexto foi decidio por não criar uma thread separada para helicóptero pois além de controlado por input do usuário (reage instantaneamente), uma thread adicional seria desperdicio de recurso e um aumento na complexidade do código. No caso dos soldados o caso é mais simples ainda pois são entidades passivas e suas movimentacoes são triviais e simples de sincronizar com a thread principal. Sendo assim, a separação desses elementos em threads especificas para eles não geraria nenhum benefício justificável.

---

## Modo de jogo

Ao iniciar, o jogador escolhe uma **dificuldade**:
- Fácil: menos foguetes e recargas mais lentas
- Médio: balanceado
- Difícil: mais foguetes e recargas rápidas

---

## Estrutura do código

| Componente    | Descrição                                             |
|---------------|--------------------------------------------------------|
| `Helicoptero` | Estrutura com posição e status do helicóptero         |
| `Bateria`     | Estrutura que define cada bateria inimiga             |
| `Foguete`     | Coordenadas e status de foguetes disparados           |
| `mutex_*`     | Controle de exclusão mútua e sincronização            |
| `loop_jogo`   | Loop principal que gerencia entrada, render e lógica  |

---

## Autores

**Arthur da Cunha Lemes Maciel** 23200489
**Jonathan Moraes Pereira** 23205205

**Sistemas Operacionais INE5611 2025.1**