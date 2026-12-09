int fibonacci(int n) {
    int a;
    int b;
    
    if (n == 0) return 0;
    if (n == 1) return 1;
    
    a = fibonacci(n - 1);
    b = fibonacci(n - 2);
    
    return a + b;
}

void main(void) {
    int n;
    n = input();
    output(fibonacci(n));
}