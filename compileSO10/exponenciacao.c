int power(int base, int exp) {
    int res;
    int temp;
    res = 1;
    while (exp > 0) {
        temp = res * base;
        res = temp;
        exp = exp - 1;
    }
    return res;
}

void main(void) {
    int b; 
    int e;
    b = input();
    e = input();
    output(power(b, e));
}