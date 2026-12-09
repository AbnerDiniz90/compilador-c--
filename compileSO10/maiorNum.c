int max(int a, int b, int c) {
    if (a > b) {
        if (a > c) return a;
        else return c;
    } else {
        if (b > c) return b;
        else return c;
    }
}

void main(void) {
    int x; 
    int y; 
    int z;
    x = input(); 
    y = input(); 
    z = input();
    output(max(x, y, z));
}