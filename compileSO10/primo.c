int isPrime(int n) {
    int i;
    if (n < 2) return 0;
    i = 2;
    while (i < n) {
        if (n - (n / i) * i == 0) {
            return 0;
        }
        i = i + 1;
    }
    return 1;
}

void main(void) {
    int num;
    num = input();
    output(isPrime(num));
}