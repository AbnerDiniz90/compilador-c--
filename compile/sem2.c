void main(void) {
    int x;
    int z[10];
    z[0] = 1;
    x = 3;

    if (x == 4) {
        int y;
        y = x + 1;
    }

    x = y + 2;    /* ERRO: y não existe fora do bloco */
    return;
}
