Sistema de Cadastro de Funcionários

Autor: Vinicius Barbosa
Disciplina: Estrutura de Dados – Prof. Rodney
Data: 24/09/2025

Objetivo

Este projeto implementa um sistema de cadastro de funcionários utilizando a linguagem C e listas duplamente encadeadas.
Ele permite:

 	-Inserir funcionários no início, final ou posição específica da lista.

 	-Remover funcionários (início, final ou posição).

 	-Alterar dados de um funcionário cadastrado.

 	-Consultar funcionário por código ou listar todos.

 	-Salvar os dados em arquivo (funcionarios.dat) e carregar ao iniciar o programa.


Estrutura do Projeto

main.c → Código-fonte principal (este arquivo).
funcionarios.dat → Arquivo binário onde ficam salvos os registros cadastrados.


Funcionalidades

Cadastro

Permite inserir funcionários:

No início da lista.
No final da lista.
Em uma posição específica.
O sistema não permite cadastrar dois funcionários com o mesmo código.


Remoção

Remove um funcionário:

Do início.
Do final.
De uma posição específica.


Alteração

Localiza um funcionário pelo código e permite alterar nome, endereço, cargo, data de admissão, telefone e salário.


Consulta

Consultar funcionário por código.
Listar todos os funcionários em formato de tabela, paginando a cada 7 registros.
Ordenar funcionários por código ou nome antes da listagem.


Persistência

Ao iniciar, o programa lê os dados de funcionarios.dat.
Ao sair, grava novamente todos os dados no mesmo arquivo.

Como Compilar:
Windows (MinGW/GCC)

Abra o terminal na pasta do projeto.
Compile com:
gcc crudFuncionarios.c -o crudFuncionarios.exe

O executável sistema.exe será gerado.


Como Executar

No terminal:
crudFuncionarios.exe


O programa abrirá um menu principal com as opções:

1 - Cadastrar
2 - Remover
3 - Alteracao do Cadastro de Funcionario
4 - Consultar Funcionario
0 - Sair do Programa


Exemplo de Arquivo funcionarios.dat

O arquivo funcionarios.dat é binário e não pode ser editado diretamente em editores de texto.
Ele é criado automaticamente pelo programa na primeira execução, assim que o usuário cadastra funcionários.


Observações:

O sistema usa funções da biblioteca windows.h (gotoxy, SetConsoleCursorPosition) para posicionar o cursor e desenhar telas. Portanto, funciona somente no Windows.
O layout do menu e das tabelas foi feito para rodar em console com 80 colunas.
