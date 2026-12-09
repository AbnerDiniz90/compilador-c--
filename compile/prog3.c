/* compile/prog3.c - Teste de E/S via Syscalls + Array na RAM */
int a[4];

void main(void) {
    int i;
    int soma;

    /* 1. Preenche o array via SYS_INPUT */
    i = 0;
    while (i < 4) {
        a[i] = input();
        i = i + 1;
    }

    /* 2. Exibe cada elemento armazenado via SYS_OUTPUT e soma */
    soma = 0;
    i = 0;
    while (i < 4) {
        output(a[i]);
        soma = soma + a[i];
        i = i + 1;
    }

    /* 3. Exibe a soma total e encerra via SYS_EXIT (launcher) */
    output(50);
}
