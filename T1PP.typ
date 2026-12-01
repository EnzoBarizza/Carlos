#align(center)[ 
  #text(size: 24pt)[*Trabalho 1 de Programação Procedimental*]

  #text(size:16pt)[Enzo Barizza Leal]
]

#set heading(numbering: "1.")

= Justificativas das decisões tomadas
== _define_ do tipo booleano
Decidi adicionar diretivas _define_ definindo o tipo booleano devido a minha familiaridade com C++, para tornar menos confuso e mais natural as operações booleanas
```c
#define boolean int
#define TRUE    1
#define FALSE   0
```

== _define_ dos tipos de carro
Decidi adicionar os seguintes define
```C
#define VType int
#define VMot  1
#define VCar  2
#define VSuv  3
```
para permitir maior contexto ao invés de trabalhaer puramente com inteiros sem significado aparente

== _define_ das opações do menu
Decidi adicionar os seguintes defines
```c
#define V_ADD    1
#define V_REMOVE 2
#define V_LIST   3
#define V_REPORT 4
#define V_QUIT   5
```
para melhorar a contextualização dentro do switch dos menus

== Preços dinâmicos
Adicionei as seguintes variaveis para adicionar os preços dinâmicos durante a inicialização do programa
```C
float mot_price, car_price, suv_price;
```

== Conversão de tipo de carro numérico para string
Adicionei a função ```c void tipoToString(char *buffer, VType type)``` para converter entre a entrada do usuário e o nome em string dos veiculos

== Função bara buscar vaga livres
Utilizei um `for` loop para buscar a primeira vaga livre ou retornar `-1` em caso de não encontrar nenhuma vaga livre

== Calcular valor devedor do veiculo
Utilizei um ponteiro para armazenar o valor dinâmico das variaveis globais utilizando um `switch`

== Calculo de maior frequência
Comparei primeiro se a frequência de todos eram iguais, se sim retorno `-1`, se não faço uma comparação dois a dois para retornar o mais frequente

== Registro de saída de veiculo
Utilizei a busca por placa para retirar o veiculo, utilizando `strcmp` 

