/* ===== CSCE 2303 bare-metal runtime: leave this block unchanged =====
 * No headers, standard library, libgcc, heap, or operating system.
 * ARM AAPCS passes arguments/results in r0-r3, matching the course SVC ABI.
 * Naked wrappers contain only basic assembly; the SVC preserves other registers.
 */
#define ISS_CALL __attribute__((naked, noinline, unused)) static
ISS_CALL void iss_putchar(int byte)                     { __asm volatile("svc #0x10\n bx lr"); }
ISS_CALL void iss_puts(const char *text)                 { __asm volatile("svc #0x11\n bx lr"); }
ISS_CALL void iss_putint(int value)                     { __asm volatile("svc #0x12\n bx lr"); }
ISS_CALL void iss_puthex(unsigned value)                { __asm volatile("svc #0x13\n bx lr"); }
ISS_CALL int iss_getchar(void)                          { __asm volatile("svc #0x14\n bx lr"); }
ISS_CALL int iss_getint(void)                           { __asm volatile("svc #0x15\n bx lr"); }
ISS_CALL int iss_read(int fd, void *buf, unsigned n)     { __asm volatile("svc #0x22\n bx lr"); }
ISS_CALL int iss_write(int fd, const void *buf, unsigned n) { __asm volatile("svc #0x23\n bx lr"); }
__attribute__((naked, noreturn)) static void iss_exit(int status) {
    __asm volatile("svc #0x00\n1: b 1b");
}
#undef ISS_CALL
extern unsigned char __bss_start__[], __bss_end__[];
int main(void);
__attribute__((noreturn)) void _start(void) {
    /* The dump loader places .data at its RAM address; clear .bss here. */
    for (unsigned char *p = __bss_start__; p < __bss_end__; ++p) *p = 0;
    iss_exit(main());
}
__attribute__((section(".vectors"), used))
static void *const vectors[2] = { (void *)0x20040000, (void *)_start };
/* ===== end of runtime block: write your program below ===== */

void newline(void)
{
    iss_putchar('\n');
}

void print_num(const char *s, int v)
{
    iss_puts(s);
    iss_puts(": ");
    iss_putint(v);
    newline();
}

void print_str(const char *s, const char *t)
{
    iss_puts(s);
    iss_puts(": ");
    iss_puts(t);
    newline();
}

unsigned udivide(unsigned a, unsigned b, unsigned *r)
{
    unsigned q = 0, m = 0;
    for (int i = 31; i >= 0; i--) {
        m = (m << 1) | ((a >> i) & 1);
        if (m >= b) {
            m -= b;
            q |= 1u << i;
        }
    }
    if (r) *r = m;
    return q;
}

int divide(int a, int b)
{
    int neg = (a < 0) != (b < 0);
    unsigned x = a < 0 ? -a : a;
    unsigned y = b < 0 ? -b : b;
    int q = udivide(x, y, 0);
    return neg ? -q : q;
}

int mod(int a, int b)
{
    return a - divide(a, b) * b;
}

int str_len(const char *s)
{
    int n = 0;
    while (s[n]) n++;
    return n;
}

void str_copy(char *d, const char *s)
{
    int i = 0;
    while (s[i]) {
        d[i] = s[i];
        i++;
    }
    d[i] = 0;
}

int str_compare(const char *a, const char *b)
{
    int i = 0;
    while (a[i] && a[i] == b[i]) i++;
    return a[i] - b[i];
}

void str_concat(char *d, const char *s)
{
    int n = str_len(d);
    str_copy(d + n, s);
}

void str_reverse(char *s)
{
    int i = 0, j = str_len(s) - 1;
    while (i < j) {
        char t = s[i];
        s[i] = s[j];
        s[j] = t;
        i++;
        j--;
    }
}

void to_upper(char *s)
{
    for (int i = 0; s[i]; i++)
        if (s[i] >= 'a' && s[i] <= 'z') s[i] -= 32;
}

int count_vowels(const char *s)
{
    int c = 0;
    for (int i = 0; s[i]; i++) {
        char ch = s[i] | 32;
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') c++;
    }
    return c;
}

int is_palindrome(const char *s)
{
    int i = 0, j = str_len(s) - 1;
    while (i < j) {
        if (s[i] != s[j]) return 0;
        i++;
        j--;
    }
    return 1;
}

void caesar_shift(char *s, int k)
{
    for (int i = 0; s[i]; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') s[i] = 'a' + mod(s[i] - 'a' + k + 26, 26);
        else if (s[i] >= 'A' && s[i] <= 'Z') s[i] = 'A' + mod(s[i] - 'A' + k + 26, 26);
    }
}

void int_to_str(int v, char *s)
{
    int i = 0, neg = v < 0;
    unsigned u = neg ? -v : v;
    unsigned r;
    do {
        u = udivide(u, 10, &r);
        s[i++] = '0' + r;
    } while (u);
    if (neg) s[i++] = '-';
    s[i] = 0;
    str_reverse(s);
}

int gcd(int a, int b)
{
    while (b) {
        int t = mod(a, b);
        a = b;
        b = t;
    }
    return a;
}

int lcm(int a, int b)
{
    return divide(a, gcd(a, b)) * b;
}

int power(int b, int e)
{
    int r = 1;
    while (e > 0) {
        if (e & 1) r *= b;
        b *= b;
        e >>= 1;
    }
    return r;
}

int factorial(int n)
{
    int r = 1;
    for (int i = 2; i <= n; i++) r *= i;
    return r;
}

int fibonacci(int n)
{
    int a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        int t = a + b;
        a = b;
        b = t;
    }
    return a;
}

int is_prime(int n)
{
    if (n < 2) return 0;
    for (int i = 2; i * i <= n; i++)
        if (mod(n, i) == 0) return 0;
    return 1;
}

int int_sqrt(int n)
{
    int r = 0;
    while ((r + 1) * (r + 1) <= n) r++;
    return r;
}

int array_sum(int *a, int n)
{
    int s = 0;
    for (int i = 0; i < n; i++) s += a[i];
    return s;
}

int array_max(int *a, int n)
{
    int m = a[0];
    for (int i = 1; i < n; i++)
        if (a[i] > m) m = a[i];
    return m;
}

void array_copy(int *d, int *s, int n)
{
    for (int i = 0; i < n; i++) d[i] = s[i];
}

void print_array(int *a, int n)
{
    for (int i = 0; i < n; i++) {
        iss_putint(a[i]);
        iss_putchar(i < n - 1 ? ' ' : '\n');
    }
}

void bubble_sort(int *a, int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j] > a[j + 1]) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
}

void insertion_sort(int *a, int n)
{
    for (int i = 1; i < n; i++) {
        int k = a[i], j = i - 1;
        while (j >= 0 && a[j] > k) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = k;
    }
}

int binary_search(int *a, int n, int x)
{
    int l = 0, h = n - 1;
    while (l <= h) {
        int m = (l + h) >> 1;
        if (a[m] == x) return m;
        if (a[m] < x) l = m + 1;
        else h = m - 1;
    }
    return -1;
}

int st[16], sp;

void stack_push(int v)
{
    st[sp++] = v;
}

int stack_pop(void)
{
    return st[--sp];
}

int eval_rpn(const char *s)
{
    sp = 0;
    for (int i = 0; s[i]; i++) {
        char c = s[i];
        if (c >= '0' && c <= '9') stack_push(c - '0');
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            int b = stack_pop(), a = stack_pop();
            if (c == '+') stack_push(a + b);
            else if (c == '-') stack_push(a - b);
            else if (c == '*') stack_push(a * b);
            else stack_push(divide(a, b));
        }
    }
    return stack_pop();
}

int arr[10] = {42, -7, 15, 0, 99, -23, 8, 61, 4, 30};
int tmp[10];
char buf[64];

int main(void)
{
    iss_puts("strings\n");
    str_copy(buf, "Cortex M0");
    print_num("len", str_len(buf));
    str_concat(buf, " simulator");
    print_str("cat", buf);
    to_upper(buf);
    print_str("upper", buf);
    str_reverse(buf);
    print_str("rev", buf);
    str_reverse(buf);
    print_num("vowels", count_vowels(buf));
    print_num("pal racecar", is_palindrome("racecar"));
    print_num("pal thumb", is_palindrome("thumb"));
    print_num("cmp", str_compare("ldr", "ldm") > 0);
    str_copy(buf, "Hello Cairo");
    caesar_shift(buf, 3);
    print_str("caesar", buf);
    caesar_shift(buf, -3);
    print_str("back", buf);
    int_to_str(-90210, buf);
    print_str("itoa", buf);

    iss_puts("numbers\n");
    print_num("dv", divide(-100, 7));
    print_num("md", mod(-100, 7));
    print_num("gcd", gcd(84, 120));
    print_num("lcm", lcm(21, 6));
    print_num("pw", power(3, 10));
    print_num("fact", factorial(10));
    print_num("fib", fibonacci(25));
    int np = 0;
    for (int i = 0; i < 100; i++) np += is_prime(i);
    print_num("primes<100", np);
    print_num("isqrt", int_sqrt(2303));

    iss_puts("arrays\n");
    print_array(arr, 10);
    print_num("sum", array_sum(arr, 10));
    print_num("max", array_max(arr, 10));
    array_copy(tmp, arr, 10);
    bubble_sort(tmp, 10);
    print_array(tmp, 10);
    print_num("bsearch 61", binary_search(tmp, 10, 61));
    print_num("bsearch 5", binary_search(tmp, 10, 5));
    array_copy(tmp, arr, 10);
    insertion_sort(tmp, 10);
    print_array(tmp, 10);

    iss_puts("stack\n");
    print_num("rpn", eval_rpn("34+2*93-/"));
    return 0;
}
