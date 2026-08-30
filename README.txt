# Compilador Customizado (C- para Arquitetura Proprietária)

Este projeto implementa um compilador completo para uma variação da linguagem C- voltado para uma arquitetura de processador customizada. O pipeline de compilação abrange desde a análise léxica até a geração de código de máquina binário, integrado diretamente com a ROM do processador desenvolvido em Verilog no Intel Quartus.

## 🏛️ Arquitetura do Projeto

O projeto está estruturado em três pilares principais:

1. **Análise Léxica (Flex)**: O arquivo `Flex.l` processa o código-fonte, ignorando comentários e espaços em branco, e converte os caracteres válidos em tokens (como `T_IF`, `T_NUM`, `T_ID`).
2. **Análise Sintática, Semântica e Geração Intermediária (Bison)**: O arquivo `Parser.y` recebe os tokens, constrói a Árvore Sintática Abstrata (AST) e realiza checagens semânticas (verificação de tipos, escopo, etc.). Se o código for válido, gera um conjunto de quádruplas representando o Código Intermediário, otimizado via *peephole*.
3. **Conversão e Montagem (Python)**: O script `Conversor.py` atua como Assembler. Ele converte as instruções intermediárias para um formato Assembly legível e traduz tudo para instruções binárias baseadas no *Instruction Set Architecture* (ISA) proprietário.

## ⚙️ Configuração do Ambiente Local (.env)

Para integrar a saída do compilador diretamente ao seu projeto sem vazar caminhos locais no repositório, o projeto utiliza variáveis de ambiente.

1. Crie um arquivo chamado `.env` na raiz do projeto.
2. Adicione seus caminhos de destino separados por vírgula (sem aspas):
   ```env
   DESTINOS_QUARTUS=C:\caminho\para\ROM\code_instructions.txt,C:\caminho\para\Integracao\code_instructions.txt
   ```

## 🚀 Como Executar o Conversor

O processo de execução envolve compilar um código-fonte `.c` escrito na linguagem suportada, gerando os artefatos de compilação e o binário final.

No seu terminal, execute o script Python passando o arquivo fonte como argumento:

```bash
python Conversor.py caminho\seu_codigo.c
```

Caso queira visualizar logs detalhados e o rastreamento da árvore (modo verboso), utilize a flag `--debug`:

```bash
python Conversor.py seu_codigo.c --debug
```

## 📁 Artefatos Gerados (`resultsConversor/`)

Para manter o repositório limpo e organizado, todos os arquivos gerados durante a compilação são exportados automaticamente para a pasta `resultsConversor/`. Ao final da execução, você encontrará os seguintes arquivos:

* `arvore.dot` e `arvore.txt`: Representação visual e textual da Árvore Sintática.
* `TabelaSimbolos.txt`: Rastreamento de variáveis, escopos e alocação de memória e registradores.
* `CodigoIntermediario.txt`: Instruções intermediárias em formato de quádruplas.
* `Saida_Assembly.txt`: Código de máquina legível em formato mnemônico.
* `Saida_Binario.txt`: Código binário pronto para gravação na ROM.