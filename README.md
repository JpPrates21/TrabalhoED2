
### 1. Dados Biométricos (Reconhecimento Facial)
* **Estrutura Criada:** Array Estático.
* **Justificativa:** O requisito define um tamanho fixo, exato e imutável de 70 pontos, onde cada ponto possui 1 byte. O Array é a estrutura de dados mais leve e de acesso mais rápido para esse cenário. Ele aloca os 70 bytes de forma contígua na memória RAM, sem gerar desperdício de espaço ou o peso adicional (*overhead*) exigido por ponteiros em listas encadeadas.
* **Definição dos Dados:** Um vetor de 70 posições contendo inteiros sem sinal de 1 byte (ex: `array<uint8_t, 70>`).

---

### 2. Cadastro e Busca de Usuários
* **Estrutura Criada:** Árvore (Árvore Binária de Busca).
* **Justificativa:** Durante a revista, é necessário encontrar rapidamente os dados do usuário a partir do seu CPF. Usar uma Lista ou Array comum exigiria percorrer usuário por usuário (busca linear), o que seria muito lento em um evento grande. A Árvore Binária (usando o CPF como chave de ordenação) divide o caminho da busca a cada passo, garantindo alta eficiência (complexidade $O(\log n)$) para encontrar os dados em memória.
* **Definição dos Dados:** Um Nó (*Node*) contendo: CPF (*String*), Nome (*String*), Número do Ingresso (Inteiro), Pontos da Face (*Array*), Parentes (Lista), Status de Ocorrência (Booleano). O Nó também contém ponteiros para o Filho Esquerdo e Filho Direito.

---

### 3. Relação de Parentesco
* **Estrutura Criada:** Lista (Lista Encadeada).
* **Justificativa:** A quantidade de parentes que um usuário possui é variável e imprevisível. Pode ser zero, um ou vários. Um Array não é ideal aqui porque exigiria definir um limite máximo, desperdiçando memória para usuários sem parentes ou limitando famílias grandes. A Lista Encadeada cresce dinamicamente sob demanda, ocupando apenas o espaço estritamente necessário.
* **Definição dos Dados:** Uma lista dinâmica de *Strings* alocada dentro do nó do usuário, armazenando apenas os CPFs dos parentes associados.

---

### 4. Controle de Eventos (Revista, Polícia Federal e Ocorrências)
* **Estrutura Criada:** Fila
* **Justificativa:** Todos os processos de triagem e geração de arquivos seguem um fluxo cronológico obrigatório. Para a revista, a Fila organiza quem será chamado. Para a Polícia Federal e Ocorrências, as Filas atuam como *buffers* (áreas de armazenamento temporário), enfileirando os dados em memória para que o sistema não trave a fila física enquanto grava os arquivos no disco na ordem em que os eventos aconteceram.
* **Definição dos Dados:** **Fila de Revista:** Estrutura contendo Número do Ingresso (Inteiro) e CPF (*String*). **Fila da Polícia Federal:** Estrutura contendo CPF (*String*) e Pontos da Face (*Array* de 70 bytes). **Fila de Ocorrências:** Estrutura contendo Número do Ingresso (Inteiro), CPF Envolvido (*String*) e Motivo da Ocorrência (*String*).