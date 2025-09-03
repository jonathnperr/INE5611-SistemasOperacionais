# INE5611 - Sistemas Operacionais

## ℹ️ Sobre o Repositório
Repositório contendo os trabalhos desenvolvidos para a disciplina **INE5611 - Sistemas Operacionais** da Universidade Federal de Santa Catarina (UFSC). Contém implementações práticas de conceitos fundamentais de sistemas operacionais, incluindo sincronização de threads e gerenciamento de memória.

## 🎯 Objetivo da Disciplina
Compreender os principais conceitos envolvidos na concepção de um sistema operacional: gerência de processos, gerência de memória, gerência de arquivos e sistema de entrada/saída, tanto na perspectiva do usuário quanto do programador de sistemas.

## 📚 Conteúdo Programático

### Módulos Abordados:
- **Introdução**: Histórico, conceitos básicos, chamadas de sistema
- **Gerência de Processos e Threads**: Conceito, ciclo de vida, sincronização
- **Gerência de Processador**: Escalonamento, algoritmos, impasses
- **Gerência de Memória**: Partição, swapping, paginação, segmentação
- **Sistema de Arquivos**: Arquivos, diretórios, proteção de acesso
- **Entrada e Saída**: Dispositivos, drivers
- **Sistemas Operacionais Distribuídos**: Características, exemplos

## 📋 Trabalhos Desenvolvidos

### Trabalho 1 - Sincronização de Threads: Jogo do Helicóptero

#### 📁 Estrutura de Arquivos:
```
├── jogoHelicoptero.cpp      # Implementação completa do jogo
└── jogoHelicoptero.md       # Documentação e instruções
```

#### 🎯 Objetivo do Jogo:
Controlar um helicóptero para resgatar 10 soldados enquanto desvia de foguetes lançados por baterias inimigas autopropulsadas.

#### 🔧 Funcionalidades Implementadas:
- **Controle do Helicóptero**: Movimentação com teclas (WASD)
- **Baterias Inimigas**: Disparam foguetes automaticamente
- **Sistema de Recarga**: Baterias recarregam quando sem munição
- **Ponte Compartilhada**: Acesso exclusivo para travessia
- **Depósito**: Recursos compartilhados com sincronização
- **Múltiplos Níveis de Dificuldade**: Fácil, Médio, Difícil

#### 🧵 Estrutura de Threads:
- **Thread Principal**: Loop do jogo e renderização
- **Threads das Baterias** (2): Controle independente de cada bateria
- **Threads Auxiliares**: Movimentação na ponte e recarga
- **Sincronização**: Mutexes e condition variables para recursos compartilhados

#### 🛠️ Tecnologias Utilizadas:
- **C++11** com pthreads
- **Termios** para entrada não-bufferizada
- **ANSI Escape Codes** para renderização no terminal

#### ▶️ Como Executar:
```bash
g++ -std=c++11 jogoHelicoptero.cpp -o helicoptero -pthread
./helicoptero
```

### Trabalho 2 - Gerenciamento de Memória com Paginação

#### 📁 Estrutura de Arquivos:
```
├── main.c                   # Implementação do simulador
├── relatorio.txt            # Documentação do sistema
└── testes.txt               # Casos de teste
```

#### 🎯 Objetivo do Simulador:
Implementar um sistema de gerenciamento de memória virtual usando paginação, com alocação não contígua de processos.

#### 🔧 Funcionalidades Implementadas:
- **Configuração Dinâmica**: Tamanho de memória física, página e processo
- **Alocação por Paginação**: Divisão de processos em páginas/quadros
- **Tabela de Páginas**: Mapeamento páginas → quadros
- **Gerenciamento de Quadros**: Mapa de bits para quadros livres
- **Interface de Linha de Comando**: Menu interativo

#### 📊 Estruturas de Dados:
- **Memória Física**: Vetor de bytes
- **Memória Lógica**: Vetor de bytes por processo
- **Tabela de Páginas**: Mapeamento por processo
- **Quadros Livres**: Mapa de bits para gerenciamento

#### ▶️ Como Executar:
```bash
gcc main.c -o main
./main
```

## 📖 Referências Bibliográficas

### Básica:
1. **OLIVEIRA, Rômulo Silva de; CARISSIMI, Alexandre da Silva.; TOSCANI, Simão Sirineo**  
   *Sistemas operacionais* - 4ª edição, Bookman, 2010

2. **SILBERSCHATZ, Abraham; GAGME, Greg; GALVIN, Peter B.**  
   *Sistemas operacionais com Java* - 7ª edição, Elsevier, 2008

3. **TANENBAUM, Andrew S.**  
   *Sistemas operacionais modernos* - 3ª edição, Prentice-Hall, 2010

## 👨‍🏫 Disciplina
**INE5611 - Sistemas Operacionais**  
Universidade Federal de Santa Catarina - Centro Tecnológico  
Departamento de Informática e Estatística

### Professores
- Eduardo Camilo Inacio (eduardo.camilo@ufsc.br)
- Cristian Koliver (cristian.koliver@ufsc.br)

### Alunos
- Arthur da Cunha Lemes Maciel (23200489)
- Jonathan Moraes Pereira (23205205)

*Trabalhos acadêmicos desenvolvidos para fins educacionais - UFSC 2025*
