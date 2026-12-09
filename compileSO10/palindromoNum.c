int isPalindrome(int n) {
    int original; 
    int reversed; 
    int rem;
    
    original = n;
    reversed = 0;
    
    while (n > 0) {
        rem = n - (n / 10) * 10;
        reversed = reversed * 10 + rem;
        n = n / 10;
    }
    
    if (original == reversed) 
        return 1;
    else 
        return 0;
}

void main(void) {
    int x;
    x = input();
    output(isPalindrome(x));
}