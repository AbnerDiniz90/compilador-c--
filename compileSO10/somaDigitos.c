int sumDigits(int n) {
    int sum;
    int rem;
    sum = 0;
    while (n > 0) {
        rem = n - (n / 10) * 10;
        sum = sum + rem;
        n = n / 10;
    }
    return sum;
}

void main(void) {
    int n;
    n = input();
    output(sumDigits(n));
}