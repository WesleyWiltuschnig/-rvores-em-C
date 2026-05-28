# Tutoria 7 — Árvores em C

## Aluno
Wesley Wiltuchnig

## Descrição
Implementação de Árvores Binárias de Busca (BST) em linguagem C, abordando inserção,
busca, remoção, contagem de nós, altura e comparação com busca sequencial.

## Exercícios concluídos
- [x] Exercício 1 — Cadastro de alunos com BST
- [x] Exercício 2 — Contando elementos da árvore
- [x] Exercício 3 — Menor e maior valor
- [x] Exercício 4 — Remoção de nó
- [x] Exercício 5 — Comparação busca sequencial vs BST

---

## Respostas — Exercício 3 (Desafio extra)

**Por que as buscas de menor e maior não precisam percorrer a árvore inteira?**

Porque a propriedade fundamental da BST garante que valores menores sempre ficam
à esquerda e valores maiores sempre ficam à direita. Portanto:

- **Menor valor**: basta descer continuamente pelo filho esquerdo até chegar em um
  nó sem filho esquerdo. Ele é, necessariamente, o menor de todos.
- **Maior valor**: basta descer continuamente pelo filho direito até chegar em um
  nó sem filho direito.

O custo é O(h), onde h é a altura da árvore — muito menor que O(n) de uma varredura
completa.

---

## Respostas — Exercício 5

**1. Qual busca fez menos comparações?**
A busca na BST fez menos comparações (5 contra 17 na busca sequencial para o valor 75).

**2. A árvore sempre será melhor? Justifique.**
Não. A eficiência da BST depende diretamente de sua altura. Se a árvore estiver
balanceada, a busca é O(log n). Mas em casos degenerados (árvore desbalanceada), ela
pode ter desempenho igual ao da busca sequencial, O(n).

**3. O que pode acontecer se os valores forem inseridos já ordenados?**
A árvore vira uma lista encadeada (degenerada): todos os nós ficam apenas na subárvore
direita (se inseridos em ordem crescente) ou na esquerda (ordem decrescente). A altura
passa a ser n, e a busca se torna O(n).

**4. Como uma árvore balanceada ajudaria nesse caso?**
Estruturas como AVL ou Red-Black Tree rebalanceiam automaticamente após cada inserção,
garantindo altura O(log n) independente da ordem de inserção. Isso preserva a vantagem
da busca logarítmica mesmo no pior caso.

---

## Principais dificuldades encontradas

- Implementar os três casos de remoção de forma recursiva (exercício 4).
- Entender o conceito de sucessor in-order para substituição no caso de nó com dois filhos.
- Contar comparações de forma consistente na busca da BST (exercício 5).
