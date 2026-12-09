void main(void) {
    int n;
    int fat;
    n = input();
    fat = 1;
    while (n > 1) {
        fat = fat * n;
        n = n - 1;
    }
    output(fat);
}