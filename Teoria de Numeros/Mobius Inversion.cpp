// Función de Möbius:
// mu[n] = 0  -> n tiene un primo repetido
// mu[n] = 1  -> cantidad par de primos distintos
// mu[n] = -1 -> cantidad impar de primos distintos
//
// Inversión:
// Si f(n) cuenta todos los casos cuyo valor divide a n,
// entonces g(n) recupera los casos cuyo valor es exactamente n.
//
// f(n) = sum g(d), d|n
// g(n) = sum mu(n/d) * f(d), d|n
// g(n) puede representar, por ejemplo, casos con GCD o LCM
// exactamente n, o cualquier cantidad relacionada con divisibilidad.
const int MAX = 1e6 + 5;
int mu[MAX], p[MAX], pc;
bool comp[MAX];

void mobius() {
    mu[1] = 1;
    for (int i = 2; i < MAX; i++) {
        if (!comp[i])
            mu[i] = -1, p[pc++] = i;
        for (int j = 0; j < pc && i * p[j] < MAX; j++) {
            int x = i * p[j];
            comp[x] = 1;
            if (i % p[j] == 0) {
                mu[x] = 0;
                break;
            }
            mu[x] = -mu[i];
        }
    }
}

// d[i] = divisores de n
// f[i] = f(d[i])
// devuelve g(n) = sum mu(n/d) * f(d)
ll inv(vector<int>& d, vector<int>& f, int n) {
    ll ans = 0;
    for (int i = 0; i < d.size(); i++)
        ans += mu[n / d[i]] * f[i];
    return ans;
}